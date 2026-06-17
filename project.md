# mylvgl — 对标 LVGL 的独立 GUI 库

## 项目定位

**核心目标**：实现一个高性能、高效率的 GUI 源码库，对标 LVGL 的架构和设计哲学。

- 2048 只是验证平台，不是最终目标
- 实现策略：优先参考 LVGL 源码，对标其设计思路
- 教学约定：L 自己动手实现，Coda 讲原理不代写

## 路径

| 用途 | 路径 |
|------|------|
| 主项目 | `/mnt/hgfs/peixun/2048/` |
| mylvgl 源码 | `/mnt/hgfs/peixun/2048/mylvgl/` |
| 项目速查 | `/mnt/hgfs/peixun/2048/CLAUDE.md` |
| LVGL 参考源 | `/mnt/hgfs/peixun/lvgl/lv_port_linux_frame_buffer/` |

## 硬件平台

- 芯片: S5P6818，8 核 Cortex-A53
- 屏幕: 800×480×32bpp，RGB offset: R=16 G=8 B=0 A=24
- LCD 刷新率: ~86Hz（VSYNC ~11.6ms 周期）
- 物理 RAM: 807MB（空闲约 783MB），32-bit ARM Linux
- 编译器: arm-linux-gcc 交叉编译
- 编译: `make`（Makefile 在 mylvgl/，`BUF ?= 2` 控制缓冲模式）
- 部署: `update_test.sh` 通过 tftp 推送

## Framebuffer 关键参数

- yres_virtual = yres × LL_BUF_MODE（编译时决定）
- FBIOPAN_DISPLAY 的 yoffset 只支持 yres 整数倍
- VSYNC 阻塞：有效 yoffset 时 ioctl 等待 ~11.6ms

---

## 架构总览（2026-06-10 最新）

### 核心模块

| 模块 | 文件 | 职责 |
|------|------|------|
| 显示 | `ll_disp.h/c` | fb 设备管理、mmap、PAN 翻页、脏区 flush、`ll_disp_present` |
| 绘图缓冲 | `ll_draw_buf.h` | RAM draw buffer（malloc），渲染目标 |
| 样式系统 | `ll_style.h/c` | 独立样式对象、属性存储（三模式）、has_group 快速过滤 |
| 对象系统 | `ll_obj.h/c` | 基对象、父子链表、坐标、状态机、事件系统、样式数组、invalidate |
| 渲染 | `ll_render.h/c` | DFS 遍历 + 脏区裁剪渲染 |
| 绘制 | `ll_draw_rect.c`, `ll_draw_label.c` | 填充矩形、位图文字（均带 clip） |
| Widget | `ll_label.h/c`, `ll_btn.h/c` | Label、Button |
| 支撑 | `ll_area.h`, `ll_color.h`, `ll_mem.h`, `ll_ll.h` | 区域、颜色、内存、链表 |
| 定时/动画 | `ll_timer.h/c`, `ll_anim.h/c` | 定时器、属性动画 |
| 输入 HAL | `ll_hal_indev.h/c` | 触控输入底层（非阻塞读 evdev） |
| 输入分发 | `ll_indev.h/c` | hit-test + 状态机 + 事件自动分发 + state 管理 |

### 渲染流水线

```
RAM draw buffer（持久）   ← 对象渲染目标
fb draw buffer（翻页）    ← flush 目标

主循环：
  ll_inv_join(disp)           // 合并重叠脏区
  ll_render_obj(root, disp)   // DFS 渲染到 RAM draw_buf，按脏区 clip
  ll_disp_present(disp)       // 脏区 flush + swap + 同步（条件编译处理 1/2/3 缓冲）
  ll_disp_clear_inv(disp)     // 清空脏区
```

初始化：渲染写满所有 fb buffer：
```c
ll_render_obj(root, &disp);
for(int i = 0; i < LL_BUF_MODE; i++) {
    ll_disp_flush_full(&disp, disp.draw_buf);
    ll_disp_swap(&disp);
}
ll_disp_clear_inv(&disp);
```

`ll_disp_present` 内部逻辑（条件编译）：
- BUF=1：flush（swap 空操作）
- BUF=2：flush → swap(1次VSYNC) → flush 同步
- BUF=3：flush → swap(1次VSYNC) → flush 同步

### 缓冲模式

`LL_BUF_MODE` 编译时宏（Makefile `BUF ?= 2`）：
- **1**: 单缓冲，swap 直接 return
- **2**: 双缓冲，front/draw 互换
- **3**: 三缓冲，轮转

### draw_cb 签名

```c
typedef void (*ll_draw_cb_t)(ll_obj_t *obj, uint8_t *fb, int line_bytes, const ll_area_t *clip);
```

每个 draw_cb 必须尊重 clip 参数，只在 clip 范围内绘制。

### 脏区系统

```
ll_inv_area:    包含→跳过，否则追加，满→全屏 fallback
ll_inv_join:    渲染前 pass，is_overlap→join + joined 标记
ll_render_obj:  遍历未合并脏区，计算对象与脏区交集作为 clip
ll_disp_flush_inv: 遍历未合并脏区，memcpy RAM→fb
```

### 事件系统

```
ll_event_code_t:  PRESSED/PRESSING/RELEASED/CLICKED/LONG_PRESSED/VALUE_CHANGED/
                  FOCUSED/DEFOCUSED/DELETE/SIZE_CHANGED/DRAW_MAIN

ll_event_t:       original_target / current_target / code / user_data / param /
                  stop_bubbling / deleted

ll_obj_add_event_cb(obj, cb, filter, user_data)  — 按事件码注册回调
ll_event_send(obj, code, param)                   — 触发事件 + 冒泡到 parent
```

### 输入自动分发

```
ll_indev_process(indev, root):
  1. ll_hal_indev_read() — 非阻塞读触控
  2. hit_test(root, x, y) — DFS 先子后父，找最深层 CLICKABLE + 坐标命中
  3. 状态机：
     新按下 → PRESSED
     持续   → PRESSING
     松开   → RELEASED + CLICKED
```

### 对象状态机

```c
ll_state_t (uint16_t 位掩码):
  DEFAULT=0x0000  PRESSED=0x0001  FOCUSED=0x0002
  CHECKED=0x0004  DISABLED=0x0008 USER_1=0x0010

ll_obj_add_state / ll_obj_clear_state / ll_obj_has_state / ll_obj_get_state
状态变化时自动 invalidate
```

### 样式系统

```
ll_style_t: 独立属性包，三种存储模式
  prop_cnt=0: 空
  prop_cnt=1: 内联（prop1 + value1，零 malloc）
  prop_cnt>1: 堆分配（values + prop_ids 紧挨存放）

属性分组：has_group 8-bit 位掩码
  group = prop >> 4（每组 16 个属性）
  set_prop 时设置对应位，get_prop 时快速跳过无关样式

ll_obj_style_t: 对象关联的样式条目
  style 指针 + selector（state|part）

ll_obj_get_style_prop(obj, part, prop): 样式解析
  遍历 styles[] → has_group 过滤 → part 匹配 → state 匹配 → 权重比较
  state 匹配：style_state & ~obj_state == 0
  权重：state 位数越多越精确，优先级越高
  找不到 → 返回默认值

属性枚举（按组排列）：
  group 0: RADIUS, PAD_TOP/BOTTOM/LEFT/RIGHT/ALL/GAP
  group 1: BG_COLOR, BG_OPA
  group 2: BORDER_COLOR, BORDER_WIDTH, BORDER_SIDE
  group 3: TEXT_COLOR, TEXT_FONT, TEXT_OPA
  group 4: OPA
```

---

## 关键 bug 修复历史

| # | Bug | 根因 | 修复 |
|---|-----|------|------|
| 1 | draw_cb 不裁剪 | root 全屏蓝背景在每个脏区 pass 都全屏画，覆盖 btn | `ll_render_obj_clip` 计算交集传 clip，draw_rect/draw_label 加 clip 参数 |
| 2 | ll_area_is_overlap 边界 | 严格不等号 | 改为 `>=`/`<=`，与 is_disjoint 互补 |
| 3 | set_pos/set_size 脏区顺序 | 旧区域未 invalidate | 先记旧坐标，再改，再 invalidate 新，再 invalidate 旧 |
| 4 | 三缓冲 + 脏区不兼容 | 每个 buffer 独立，未脏化对象在新 buffer 中消失 | RAM draw buffer 持久化 + flush 脏区到 fb |
| 5 | inv_p 未初始化（segfault） | `ll_disp_init` 没初始化 `inv_p`，栈垃圾值导致越界 | 函数开头 `inv_p=0` + memset 清零 |
| 6 | 嵌套函数定义 | `ll_render.c` 中 `ll_render_obj_clip` 被错误嵌套定义 | 删除重复定义，改为平级 static 函数 |
| 7 | root 动画抖动 | 动画绑在 root 上导致整个对象树移动 | 动画改绑单个 widget |
| 8 | 有符号/无符号比较 | `int weight=-1` vs `uint32_t state_act=0`，-1 转为 0xFFFFFFFF | `weight` 改 `int32_t`，比较加强转 |
| 9 | label 拦截点击 | label 设了 CLICKABLE，hit_test 先子后父返回 label | 删除 label 的 CLICKABLE 标志 |
| 10 | 双缓冲黑屏 | swap 后新 draw buffer 未同步，只有脏区有内容 | `ll_disp_present` 内做 flush 同步 |
| 11 | 双缓冲两按钮都变色 | 两个 fb buffer 内容不同步 | flush 同步保持一致 |
| 12 | ll_obj_del use-after-free | 先 free(obj) 再 free(obj->styles) | 调换释放顺序 |

---

## Phase 进度

### Phase 1-6：基础框架（已完成）

| Phase | 内容 | 关键文件 |
|-------|------|----------|
| 1 | 数据类型 | `ll_area.h`（13 API）, `ll_color.h` |
| 2 | 对象系统 | `ll_obj.h/c`（create/del/set_pos/set_size/invalidate） |
| 3 | 绘制层 | `ll_font.h`, `ll_font_8x16_data.c`, `ll_draw_rect.c`, `ll_draw_label.c` |
| 4 | Widget | `ll_label.h/c`, `ll_btn.h/c`, `ll_render.h/c`（DFS 渲染） |
| 5 | HAL 对接 | `ll_hal_fb.h/c`（fb 管理）, `ll_hal_indev.h/c`（触控输入） |
| 6 | 支撑库 | `ll_style.h`, `ll_mem.h`, `ll_ll.h`, `ll_timer.h/c`, `ll_anim.h/c` |

### Phase 7：主循环验证（已完成 2026-05-26）

事件驱动主循环跑通：timer → anim → indev → render → swap。

实测 ~28-33fps（全屏渲染 ~20-30ms + VSYNC ~11.6ms）。

### Phase 8：脏区刷新（已完成 2026-06-06）

**变更**：
- `ll_disp_t` 替代 `ll_hal_fb_t`，集成脏区管理（`inv_areas[]` + `inv_area_joined[]` + `inv_p`）
- RAM draw buffer 持久化，`ll_draw_buf.h` 管理 malloc 的渲染目标
- `ll_render_obj` 改为脏区裁剪渲染：遍历未合并脏区，计算交集作 clip
- `ll_draw_rect_fill`/`ll_draw_label` 加 clip 参数，像素级裁剪
- `LL_BUF_MODE` 编译时宏控制 1/2/3 缓冲
- `ll_obj_set_pos`/`ll_obj_set_size` 自动 invalidate 旧+新区域

**性能**：空闲帧零开销，局部变化只重绘脏区。

### Phase 9：事件系统 & 输入自动分发（已完成 2026-06-08）

**ll_obj.h/c — 对象状态机 & 事件系统**：
- `ll_state_t`（uint16_t）位掩码：DEFAULT/PRESSED/FOCUSED/CHECKED/DISABLED/USER_1
- `ll_event_code_t` 枚举：11 种事件码
- `ll_event_t` 结构体：original_target/current_target/code/user_data/param/stop_bubbling/deleted
- `ll_event_dsc_t`：cb+user_data+filter，最多 16 个 handler
- 状态 API：add_state/clear_state/has_state/get_state，变化时自动 invalidate
- 事件 API：ll_obj_add_event_cb（按 filter 注册），ll_event_send（deleted 保护 + 冒泡）

**ll_btn.h/c — 迁移**：
- 删除旧 `ll_btn_cb_t`、`cb` 字段、`ll_btn_set_click_cb`、`ll_btn_is_pressed`
- `ll_btn_create` 设 `LL_OBJ_FLAG_CLICKABLE`，回调通过 `ll_obj_add_event_cb` 注册

**ll_indev.h/c — 输入自动分发（新模块）**：
- `ll_indev_t`：包装 `ll_hal_indev_t` + `press_obj`
- `hit_test`：DFS 先子后父，找最深层 CLICKABLE + 坐标命中对象
- `process` 状态机：新按下→PRESSED，持续→PRESSING，松开→RELEASED+CLICKED
- 主循环从手动 btn 检测替换为 `ll_indev_process(&indev, root)`

**test_mylvgl.c — 适配**：
- 回调签名改为 `(ll_obj_t *obj, ll_event_t *e)`
- 注册改用 `ll_obj_add_event_cb`

**测试通过**：按钮点击回调正常触发，事件冒泡正常，触控输入自动分发。

---

## 差距分析

### 已完成（框架基础）

| # | 功能 | Phase | 状态 |
|---|------|-------|------|
| 1 | 数据类型 & 对象系统 | 1-4 | ✓ |
| 2 | HAL 对接（fb + indev） | 5 | ✓ |
| 3 | 支撑库（mem/list/timer/anim） | 6 | ✓ |
| 4 | 主循环验证 | 7 | ✓ |
| 5 | 脏区刷新 | 8 | ✓ |
| 6 | 事件系统 & 输入自动分发 | 9 | ✓ |
| 7 | 样式分离 + 状态样式 | 10 | ✓ |

### 当前能力 vs lv_demo_widgets 需求

| 能力 | mylvgl | Demo 需要 | 差距 |
|------|--------|----------|------|
| Widget 种类 | btn, label (2) | 14 种 | 12 种缺失 |
| 布局 | 手动 set_pos | Flex + Grid | 全部缺失 |
| 样式属性 | 17 个（独立对象+状态切换） | ~30 个 | 扩展属性即可 |
| 绘制能力 | 实色矩形 + 等宽文字 | 圆角/半透明/边框/阴影/图片 | 5 项缺失 |
| 字体 | 8x16 等宽 | 多尺寸 + 符号 + 自动换行 | 全部缺失 |
| 屏幕管理 | 单 root | scr_act + layer_top + 弹窗 | 全部缺失 |
| 主题 | 无 | 自动样式分发 | 全部缺失 |

---

## 路线图：对标 lv_demo_widgets

```
                已完成（Phase 1-10）
                        │
         ┌──────────────┼──────────────┐
         ▼              ▼              ▼
   Phase 11        Phase 12       Phase 13
   绘制增强         Flex 布局      图片 Widget
   (视觉基础)       (排列基础)     (图片显示)
         │              │              │
         └──────┬───────┘              │
                ▼                      │
          Phase 14-15                  │
          Widget 第一批                 │
          slider/switch                 │
          checkbox/dropdown             │
                │                      │
                └──────────┬───────────┘
                           ▼
                     Phase 16-17
                     Widget 第二批
                     textarea/keyboard
                     tabview/chart/meter
                           │
                           ▼
                     Phase 18-19
                     完善层
                     主题/多字体/滚动
                     屏幕管理/阴影
```

### Phase 10：样式分离 + 状态样式（已完成 2026-06-10）

**目标**：样式从对象中独立出来，支持按 state 自动切换。

**ll_style.h/c — 独立样式对象**：
- `ll_style_prop_t` 枚举按组排列（group 0-4，共 17 个属性）
- `ll_style_value_t` union：int32_t num / const void *ptr / ll_color_t color
- `ll_style_t` 三种存储模式：0 属性=空，1 属性=内联，>1 属性=堆分配（values + prop_ids）
- `has_group` 8-bit 位掩码，`group = prop >> 4`，快速跳过无关样式
- API：`ll_style_init` / `ll_style_set_prop` / `ll_style_get_prop` / `ll_style_remove_prop`

**ll_obj.h/c — 对象样式绑定 & 解析**：
- `ll_style_t style` → `ll_obj_style_t *styles` + `uint8_t style_cnt`
- `ll_obj_add_style(obj, style, selector)` — realloc 扩展数组
- `ll_obj_get_style_prop(obj, part, prop)` — 遍历 styles[]，has_group 过滤 + part 匹配 + state 匹配（`state_act & ~obj->state == 0`）+ 权重比较（`int32_t` 避免有符号/无符号陷阱）
- draw_cb 改用 `ll_obj_get_style_prop` 取色
- `ll_obj_del` 先 free styles 再 free obj

**ll_indev.c — state 管理**：
- 按下时 `ll_obj_add_state(hit, LL_STATE_PRESSED)`
- 松开时 `ll_obj_clear_state(press_obj, LL_STATE_PRESSED)`

**ll_label.c — 修复**：
- 删除 `LL_OBJ_FLAG_CLICKABLE`（label 不应拦截父部件的点击事件）

**ll_disp.h/c — 缓冲同步**：
- 新增 `ll_disp_present(disp)`：条件编译处理 1/2/3 缓冲
  - BUF=1：flush（swap 空操作）
  - BUF=2：flush → swap(1次VSYNC) → flush 同步
  - BUF=3：flush → swap(1次VSYNC) → flush 同步
- 初始渲染写满所有 fb buffer（循环 LL_BUF_MODE 次 flush_full + swap）

**test_mylvgl.c**：
- 定义独立样式对象（style_root/style_btn_default/style_btn_pressed/style_label）
- `ll_obj_add_style` 绑定到对象
- FPS 计数器（clock_gettime，每秒打印）

**实测数据**：
- 单缓冲：129 FPS（无 VSYNC 等待）
- 双缓冲：29 FPS（1 次 VSYNC/帧 ~11.6ms）
- 三缓冲：~29 FPS（同上）

**测试通过**：按钮按下变红、松开恢复灰色，点击文字区域也能响应，无抖动无黑屏。

### Phase 11：绘制增强 — 圆角 + 边框 + 透明度

**目标**：`ll_draw_rect` 支持圆角矩形、边框绘制、半透明混合。

**变更**：
- `ll_draw_rect.c` 扩展：
  - 圆角：`radius` 参数，像素级判断 `(x-xc)²+(y-yc)² > r²` 则跳过（或用 Bresenham 圆弧查表）
  - 边框：`border_width` + `border_side`（LEFT/RIGHT/TOP/BOTTOM 组合），先画背景再画边框
  - 透明度：`bg_opa` 参数，`alpha_blend(fg, bg, opa)` = `fg * opa + bg * (255-opa)` >> 8
- `ll_draw_label.c` 扩展：
  - 文字颜色支持（当前只有背景色）
  - 文字透明度
- 新增 `ll_draw_border.c`（或合并在 rect 里）

**关键设计**：
- 圆角判断：对每个像素计算到四个角圆心的距离，超出半径的跳过（或用查表加速）
- Alpha 混合：逐像素 `dst = src_rgb * alpha + dst_rgb * (255 - alpha)`，需要读取目标 buffer 当前值
- 边框绘制：内缩 `border_width` 像素后的矩形区域画边框，`border_side` 控制哪些边画

**测试**：圆角按钮、半透明背景叠加、边框可见。

### Phase 12：Flex 布局

**目标**：对象自动排列，不再手动 set_pos。

**变更**：
- `ll_obj.h` 新增布局相关字段：`layout_type`, `flex_flow`, `flex_grow`, `flex_align_main/cross/track`
- `ll_obj_set_flex_flow(obj, flow)` — 设为 Flex 容器，flow = ROW/COLUMN/ROW_WRAP/COLUMN_WRAP
- `ll_obj_set_flex_grow(obj, grow)` — 子对象弹性比例
- `ll_obj_set_flex_align(obj, main, cross, track)` — 对齐方式
- `ll_obj_set_layout(obj, LL_LAYOUT_FLEX)` — 激活布局
- `ll_obj_update_layout(obj)` — 递归计算并应用布局（在渲染前调用）
- 新增 `ll_layout_flex.c`：Flex 布局算法实现

**关键设计**：
- Flex 算法：
  1. 遍历子对象，按 `flex_flow` 确定主轴方向
  2. 计算每个子对象的"自然尺寸"（固定尺寸或 `LV_SIZE_CONTENT`）
  3. 剩余空间按 `flex_grow` 比例分配
  4. 交叉轴按 `flex_align` 对齐
- 布局变更触发 `ll_obj_update_layout`，自动 set_pos/set_size 子对象
- `LV_SIZE_CONTENT`：高度/宽度由子对象决定（需递归计算）

**测试**：多个 btn 自动水平/垂直排列，`flex_grow` 等分空间。

### Phase 13：图片 Widget + 图片解码

**目标**：显示 BMP/原始像素图片。

**变更**：
- `ll_img.h/c` — 新 Widget：`lv_img_t`（嵌入 ll_obj_t + img_src + img_w/h）
  - `ll_img_create(parent, src)` — 创建图片对象
  - `ll_img_set_src(obj, src)` — 设置图片源
  - draw_cb：逐像素从图片数据拷贝到 fb，支持 clip 裁剪
- 图片格式支持：
  - Phase 13a：原始 ARGB8888 像素数组（最简单，直接拷贝）
  - Phase 13b：BMP 解码（复用 2048 项目的 `picture.c` 经验）
- `ll_img_decoder.h` — 解码器接口（预留 PNG/JPEG 扩展）

**测试**：显示一张 BMP 图片，与 btn 共存。

### Phase 14：Slider + Switch + Checkbox

**目标**：三个交互式 Widget，验证样式状态切换的实用性。

**变更**：
- `ll_slider.h/c`：
  - 结构：`ll_obj_t obj` + `int32_t value/min/max` + `int32_t knob_size`
  - 绘制：背景条 + 已填充条 + 圆形 knob
  - 输入：拖拽 knob 改 value，触发 `LL_EVENT_VALUE_CHANGED`
  - 样式：PART_MAIN（背景条）、PART_INDICATOR（填充条）、PART_KNOB（旋钮）

- `ll_switch.h/c`：
  - 结构：`ll_obj_t obj` + `bool checked`
  - 绘制：圆角背景 + 圆形滑块，动画切换
  - 点击切换 CHECKED 状态

- `ll_checkbox.h/c`：
  - 结构：`ll_obj_t obj` + `char *text` + `bool checked`
  - 绘制：小方框（可勾选）+ 文字标签
  - 点击切换 CHECKED 状态

**测试**：三个 Widget 可交互，CHECKED/PRESSED 状态样式自动切换。

### Phase 15：Dropdown

**目标**：下拉选择器。

**变更**：
- `ll_dropdown.h/c`：
  - 结构：`ll_obj_t obj` + `char *options` + `uint16_t selected` + `uint16_t option_cnt`
  - 绘制：显示当前选中项 + 右侧箭头
  - 点击弹出选项列表（新创建的临时容器，显示在最顶层）
  - 选项点击更新 selected 并关闭列表
- 依赖：`ll_layer_top()` 或类似的弹出层机制

**测试**：点击展开选项列表，选择后关闭并更新显示。

### Phase 16：Textarea + Keyboard

**目标**：文本输入 + 虚拟键盘，最复杂的 Widget 对。

**变更**：
- `ll_textarea.h/c`：
  - 结构：`ll_obj_t obj` + `char *text` + `uint32_t cursor_pos` + `bool one_line` + `bool password_mode`
  - 绘制：文字 + 光标闪烁 + placeholder
  - 输入：键盘事件插入/删除字符
  - 事件：`LL_EVENT_FOCUSED` / `LL_EVENT_DEFOCUSED`

- `ll_keyboard.h/c`：
  - 结构：`ll_obj_t obj` + `ll_textarea_t *ta` + 按键布局
  - 绘制：QWERTY 键盘网格
  - 点击按键 → 向 textarea 注入字符

**测试**：点击 textarea 弹出键盘，输入文字，密码模式显示 `*`。

### Phase 17：Tabview + Chart + Meter

**目标**：高级 Widget，接近 Demo 完成。

**变更**：
- `ll_tabview.h/c`：
  - 标签页切换容器，顶部/底部标签按钮
  - 点击标签切换显示内容
  - 支持滑动切换（可选）

- `ll_chart.h/c`：
  - 折线图 + 柱状图
  - 数据系列、轴刻度、网格线
  - 自定义绘制回调（`DRAW_PART_BEGIN/END`）

- `ll_meter.h/c`：
  - 仪表盘：刻度盘 + 弧线指示器 + 指针
  - 动画驱动指针转动

**测试**：Tab 页切换，图表显示数据，仪表盘动画。

### Phase 18：主题系统 + 多字体 + 符号

**目标**：自动化样式分发，视觉一致性。

**变更**：
- `ll_theme.h/c`：
  - `ll_theme_init(primary_color, secondary_color, font)` — 初始化主题
  - 为每种 Widget 的每种 state 预定义样式
  - Widget create 时自动绑定主题样式
  - `ll_palette_main(color)` — 预定义调色板

- 多字体支持：
  - `ll_font_t` 扩展：可变宽字体描述符（per-glyph width/offset）
  - 字号 12/14/16/18/20/24
  - 字体生成工具链（Python 脚本从 TTF 生成 C 数组）

- 符号字体：
  - LV_SYMBOL_* 图标（如 ✉ ☎ ✓）
  - 作为字体的一部分渲染

- `ll_label_long_mode`：
  - `LV_LABEL_LONG_WRAP` — 自动换行
  - `LV_LABEL_LONG_DOT` — 超长显示 `...`

**测试**：theme_init 后所有 Widget 自动有统一样式，切换主题颜色全局生效。

### Phase 19：滚动 + 屏幕管理 + 阴影

**目标**：完成 Demo 所需的最后一批功能。

**变更**：
- 滚动容器：
  - `LL_OBJ_FLAG_SCROLLABLE` — 对象可滚动
  - 滚动条绘制（PART_SCROLLBAR）
  - 惯性滚动 + 弹性回弹
  - `lv_obj_scroll_to_view(obj)` — 滚动到指定子对象可见

- 屏幕管理：
  - `ll_scr_act()` — 获取当前活动屏幕
  - `ll_layer_top()` — 顶层覆盖层（弹窗/遮罩用）
  - 多屏幕支持（可选）

- 阴影绘制：
  - `ll_draw_shadow()` — 四边渐变阴影
  - `shadow_width` + `shadow_spread` + `shadow_color`
  - 圆角阴影需要圆角裁剪

- Grid 布局（可选，Demo 大量使用）：
  - `ll_obj_set_grid_dsc_array()` — 网格定义
  - `ll_obj_set_grid_cell()` — 子对象放置
  - `LV_GRID_FR(1)` + `LV_GRID_CONTENT` + 固定尺寸

**测试**：长列表可滚动，弹窗覆盖层正常，阴影可见。

---

## 里程碑

| 里程碑 | Phase | 达成能力 |
|--------|-------|----------|
| **M1：视觉基础** | 10-11 | ✓ 样式按状态切换 + 圆角/边框/透明度 |
| **M2：布局 + 图片** | 12-13 | Flex 自动排列 + 图片显示 |
| **M3：交互 Widget** | 14-15 | Slider/Switch/Checkbox/Dropdown |
| **M4：输入 + 高级 Widget** | 16-17 | Textarea/Keyboard/Tabview/Chart/Meter |
| **M5：完善** | 18-19 | 主题/多字体/滚动/阴影/Grid |

**预计 M1-M3 完成后可移植 Demo 的 Profile 页，M4 完成后可移植全部三个 Tab 页。**

---

## 当前文件清单

```
mylvgl/
├── Makefile               # BUF ?= 2, arm-linux-gcc -O0 -g3
├── test_mylvgl.c          # 测试程序：样式绑定 + FPS 计数
│
├── ll_disp.h / .c         # 显示抽象（fb 管理 + 脏区 + ll_disp_present）
├── ll_draw_buf.h          # RAM draw buffer（malloc 渲染目标）
├── ll_area.h              # 区域操作 + intersect + is_contain
├── ll_color.h             # 颜色类型
├── ll_style.h / .c        # 样式系统（独立属性包 + has_group + 三模式存储）
├── ll_mem.h               # 内存封装（ll_alloc/ll_free）
├── ll_ll.h                # 侵入式单链表
├── ll_font.h              # 字体描述符
├── ll_font_8x16_data.c    # 8×16 位图数据
│
├── ll_obj.h / .c          # 基对象（状态机 + 事件 + 样式数组 + 样式解析）
├── ll_draw_rect.c         # 矩形填充（含 clip）
├── ll_draw_label.c        # 文字绘制（含 clip）
├── ll_label.h / .c        # Label widget
├── ll_btn.h / .c          # Button widget（事件驱动）
├── ll_render.h / .c       # 脏区裁剪渲染
│
├── ll_hal_indev.h / .c    # 触控输入底层 HAL（非阻塞 evdev）
├── ll_indev.h / .c        # 触控输入事件分发（hit-test + 状态机 + state 管理）
├── ll_timer.h / .c        # 定时器
├── ll_anim.h / .c         # 属性动画
│
└── build/                 # .o 文件输出目录
```

## 约束

- **不修改 2048 现有代码**: mylvgl 在子目录独立构建
- **L 自己动手实现**: 教学约定，只讲原理不代写

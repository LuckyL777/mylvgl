#include "ll_dropdown.h"
#include "ll_disp.h"
#include "ll_mem.h"
#include "ll_style.h"
#include <string.h>
#include <stdio.h>

extern void ll_draw_fill_radius(uint8_t *db, int line_bytes, const ll_area_t *area,
                                 ll_color_t color, uint8_t opa, uint32_t radius, const ll_area_t *clip);
extern void ll_draw_rect_fill(uint8_t *fb, int line_bytes, const ll_area_t *area,
                               ll_color_t color, uint8_t opa, const ll_area_t *clip);
extern void ll_draw_label(uint8_t *fb, int line_bytes, const ll_font_t *font,
                           const char *text, int16_t x, int16_t y, ll_color_t color, const ll_area_t *clip);

#define DD_PAD 8
#define DD_ARROW_SIZE 6
#define DD_LINE_H 32

/* ===== 弹出列表结构 ===== */

typedef struct ll_dropdown_list {
    ll_obj_t obj;
    ll_dropdown_t *dropdown;   // 反向指针
} ll_dropdown_list_t;

/* ===== 选项解析辅助 ===== */

static uint16_t dd_count_options(const char *options)
{
    if(options == NULL || options[0] == '\0') return 0;
    uint16_t cnt = 1;
    for(const char *p = options; *p; p++) {
        if(*p == '\n') cnt++;
    }
    return cnt;
}

static void dd_get_option(const char *options, uint16_t index,
                           char *buf, uint16_t buflen)
{
    uint16_t cnt = 0;
    const char *start = options;
    for(const char *p = options; ; p++) {
        if(*p == '\n' || *p == '\0') {
            if(cnt == index) {
                uint16_t len = p - start;
                if(len >= buflen) len = buflen - 1;
                memcpy(buf, start, len);
                buf[len] = '\0';
                return;
            }
            cnt++;
            start = p + 1;
            if(*p == '\0') break;
        }
    }
    buf[0] = '\0';
}

/* ===== 重建列表选项（options 变化时调用） ===== */

static void dd_option_click_cb(ll_obj_t *obj, ll_event_t *e);

static void dd_rebuild_list(ll_dropdown_t *dd)
{
    ll_dropdown_list_t *list = (ll_dropdown_list_t *)dd->list;

    // 删除旧的选项子对象
    ll_obj_t *child = list->obj.first_child;
    while(child) {
        ll_obj_t *next = child->next_sibling;
        ll_obj_del(child);
        child = next;
    }

    // 创建每个选项（位置由 dd_open_list 设置）
    for(uint16_t i = 0; i < dd->option_cnt; i++) {
        ll_obj_t *opt = ll_obj_create(&ll_obj_class, &list->obj);
        opt->flags |= LL_OBJ_FLAG_CLICKABLE;
        opt->draw_cb = NULL;  // 不绘制自身，由列表统一绘制
        ll_obj_add_event_cb(opt, dd_option_click_cb, LL_EVENT_CLICKED, (void *)(uintptr_t)i);
    }
}

/* ===== 关闭列表（统一入口） ===== */

static void dd_close_list(ll_dropdown_t *dd)
{
    dd->list->flags |= LL_OBJ_FLAG_HIDDEN;
    ll_obj_invalidate(dd->list);
}

/* ===== 选项点击回调 ===== */

static void dd_option_click_cb(ll_obj_t *obj, ll_event_t *e)
{
    ll_dropdown_list_t *list = (ll_dropdown_list_t *)obj->parent;
    ll_dropdown_t *dd = list->dropdown;
    if(dd == NULL) return;

    uint16_t index = (uint16_t)(uintptr_t)e->user_data;
    if(index != dd->selected) {
        dd->selected = index;
        ll_obj_invalidate(&dd->obj);
        ll_event_send(&dd->obj, LL_EVENT_VALUE_CHANGED, NULL);
    }
    // 关闭列表
    dd_close_list(dd);
}

/* ===== list 背景点击关闭（点到选项以外的区域） ===== */

static void dd_list_bg_click_cb(ll_obj_t *obj, ll_event_t *e)
{
    ll_dropdown_list_t *list = (ll_dropdown_list_t *)obj;
    ll_dropdown_t *dd = list->dropdown;
    if(dd == NULL) return;
    dd_close_list(dd);
} 

/* ===== 打开列表 ===== */

static void dd_open_list(ll_dropdown_t *dd)
{
    ll_disp_t *disp = ll_disp_get_global();

    // list 始终全屏，确保点击任何外部区域都能关闭
    dd->list->coords.start_x = 0;
    dd->list->coords.start_y = 0;
    dd->list->coords.end_x = disp->xres - 1;
    dd->list->coords.end_y = disp->yres - 1;

    // 更新选项位置（相对于 dropdown 下方）
    ll_area_t dd_area;
    ll_obj_get_screen_coords(&dd->obj, &dd_area);
    uint16_t dd_w = dd_area.end_x - dd_area.start_x + 1;
    ll_obj_t *opt = dd->list->first_child;
    for(uint16_t i = 0; i < dd->option_cnt && opt; i++) {
        ll_obj_set_pos(opt, dd_area.start_x, dd_area.end_y + 1 + i * DD_LINE_H);
        opt->coords.end_x = dd_area.start_x + dd_w - 1;
        opt->coords.end_y = dd_area.end_y + 1 + (i + 1) * DD_LINE_H - 1;
        opt = opt->next_sibling;
    }

    dd->list->flags &= ~LL_OBJ_FLAG_HIDDEN;
    ll_obj_invalidate(dd->list);
}

/* ===== Dropdown 点击回调 ===== */

static void dd_click_cb(ll_obj_t *obj, ll_event_t *e)
{
    ll_dropdown_t *dd = (ll_dropdown_t *)obj;
    if(dd->list->flags & LL_OBJ_FLAG_HIDDEN)
        dd_open_list(dd);
    else
        dd_close_list(dd);
}

/* ===== 绘制 ===== */

static void ll_dropdown_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t *clip)
{
    if(obj == NULL) return;
    ll_dropdown_t *dd = (ll_dropdown_t *)obj;
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);

    ll_style_value_t bg = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_COLOR);
    ll_style_value_t opa = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_OPA);
    ll_style_value_t r = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_RADIUS);

    // 背景
    if(r.num > 0)
        ll_draw_fill_radius(db, line_bytes, &area, bg.color, opa.num, r.num, clip);
    else
        ll_draw_rect_fill(db, line_bytes, &area, bg.color, opa.num, clip);

    ll_style_value_t tc = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_TEXT_COLOR);

    // 选中文本
    if(dd->font && dd->options) {
        char sel_buf[64];
        dd_get_option(dd->options, dd->selected, sel_buf, sizeof(sel_buf));
        ll_draw_label(db, line_bytes, dd->font, sel_buf,
                      area.start_x + DD_PAD, area.start_y + DD_PAD, tc.color, clip);
    }

    // 右侧箭头（简单倒三角）
    int16_t cx = area.end_x - DD_PAD - DD_ARROW_SIZE / 2;
    int16_t cy = area.start_y + (area.end_y - area.start_y + 1) / 2;
    for(int i = 0; i < DD_ARROW_SIZE / 2; i++) {
        int16_t y = cy + i;
        if(y < clip->start_y || y > clip->end_y) continue;
        for(int j = -i; j <= i; j++) {
            int16_t x = cx + j;
            if(x < clip->start_x || x > clip->end_x) continue;
            uint32_t *p = (uint32_t *)(db + y * line_bytes) + x;
            *p = ll_color_mix(tc.color, *p, opa.num);
        }
    }
}

/* ===== 列表绘制（选中高亮） ===== */

static void ll_dropdown_list_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t *clip)
{
    ll_dropdown_list_t *list = (ll_dropdown_list_t *)obj;
    ll_dropdown_t *dd = list->dropdown;
    if(dd == NULL || dd->font == NULL) return;

    // 选项实际位置：从 dropdown 下方开始
    ll_area_t dd_area;
    ll_obj_get_screen_coords(&dd->obj, &dd_area);
    int16_t base_x = dd_area.start_x;
    int16_t base_y = dd_area.end_y + 1;
    uint16_t dd_w = dd_area.end_x - dd_area.start_x + 1;

    // 列表背景（只画选项区域）
    ll_area_t list_area = { base_x, base_y, base_x + dd_w - 1, base_y + dd->option_cnt * DD_LINE_H - 1 };
    ll_area_t list_clip;
    if(!ll_area_intersect_safe(&list_clip, &list_area, clip)) return;
    ll_draw_rect_fill(db, line_bytes, &list_clip, LL_COLOR_WHITE, 255, &list_clip);

    // 选中项高亮
    ll_area_t sel = { base_x, base_y + dd->selected * DD_LINE_H,
                      base_x + dd_w - 1, base_y + (dd->selected + 1) * DD_LINE_H - 1 };
    ll_draw_rect_fill(db, line_bytes, &sel, LL_COLOR_GREEN, 80, clip);

    // 绘制选项文字
    for(uint16_t i = 0; i < dd->option_cnt; i++) {
        char opt_buf[64];
        dd_get_option(dd->options, i, opt_buf, sizeof(opt_buf));
        int16_t ty = base_y + i * DD_LINE_H + DD_PAD;
        ll_draw_label(db, line_bytes, dd->font, opt_buf,
                      base_x + DD_PAD, ty, LL_COLOR_BLACK, clip);
    }
}

/* ===== 类定义 ===== */

static void ll_dropdown_constructor(const ll_obj_class_t *class_p, ll_obj_t *obj)
{
    (void)class_p;
    ll_dropdown_t *dd = (ll_dropdown_t *)obj;
    obj->flags |= LL_OBJ_FLAG_CLICKABLE;
    ll_obj_add_event_cb(obj, dd_click_cb, LL_EVENT_CLICKED, NULL);

    ll_disp_t *disp = ll_disp_get_global();

    // list 全屏覆盖 + CLICKABLE：选项命中选项，空白命中 list 自身（关闭）
    ll_dropdown_list_t *list = (ll_dropdown_list_t *)ll_obj_create(&ll_dropdown_list_class, disp->layer_top);
    list->dropdown = dd;
    list->obj.flags |= (LL_OBJ_FLAG_HIDDEN | LL_OBJ_FLAG_CLICKABLE);
    list->obj.coords.end_x = disp->xres - 1;
    list->obj.coords.end_y = disp->yres - 1;
    list->obj.draw_cb = ll_dropdown_list_draw;
    ll_obj_add_event_cb(&list->obj, dd_list_bg_click_cb, LL_EVENT_CLICKED, NULL);
    dd->list = &list->obj;
}

static void ll_dropdown_destructor(const ll_obj_class_t *class_p, ll_obj_t *obj)
{
    (void)class_p;
    ll_dropdown_t *dd = (ll_dropdown_t *)obj;
    if(dd->list) {
        ll_obj_del(dd->list);
        dd->list = NULL;
    }
    ll_free(dd->options);
}

const ll_obj_class_t ll_dropdown_class = {
    .base_class = &ll_obj_class,
    .constructor = ll_dropdown_constructor,
    .destructor = ll_dropdown_destructor,
    .event_cb = NULL,
    .draw_cb = ll_dropdown_draw,
    .instance_size = sizeof(ll_dropdown_t),
    .name = "dropdown",
};

/* ===== 列表类定义 ===== */

static void ll_dropdown_list_constructor(const ll_obj_class_t *class_p, ll_obj_t *obj)
{
    (void)class_p;
    (void)obj;
}

const ll_obj_class_t ll_dropdown_list_class = {
    .base_class = &ll_obj_class,
    .constructor = ll_dropdown_list_constructor,
    .destructor = NULL,
    .event_cb = NULL,
    .draw_cb = NULL,       // draw_cb 在 constructor 中动态设置
    .instance_size = sizeof(ll_dropdown_list_t),
    .name = "dropdown_list",
};

/* ===== API ===== */

ll_dropdown_t *ll_dropdown_create(ll_obj_t *parent)
{
    ll_dropdown_t *dd = (ll_dropdown_t *)ll_obj_create(&ll_dropdown_class, parent);
    if(dd == NULL) return NULL;

    dd->obj.coords.end_x = 149;
    dd->obj.coords.end_y = 31;
    dd->options = NULL;
    dd->font = NULL;
    dd->selected = 0;
    dd->option_cnt = 0;
    return dd;
}

void ll_dropdown_set_options(ll_dropdown_t *dd, const char *options)
{
    if(dd == NULL) return;
    // 先隐藏列表
    dd->list->flags |= LL_OBJ_FLAG_HIDDEN;
    ll_free(dd->options);
    dd->options = strdup(options);
    dd->option_cnt = dd_count_options(options);
    if(dd->selected >= dd->option_cnt) dd->selected = 0;
    dd_rebuild_list(dd);
    ll_obj_invalidate(&dd->obj);
}

void ll_dropdown_set_font(ll_dropdown_t *dd, const ll_font_t *font)
{
    if(dd == NULL) return;
    dd->font = font;
    ll_obj_invalidate(&dd->obj);
    if(dd->list) ll_obj_invalidate(dd->list);
}

uint16_t ll_dropdown_get_selected(ll_dropdown_t *dd)
{
    if(dd == NULL) return 0;
    return dd->selected;
}

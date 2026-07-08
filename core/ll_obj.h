#ifndef LL_OBJ_H
#define LL_OBJ_H

#include "ll_area.h"
#include "ll_style.h"

#include <stdint.h>
#include <stdbool.h>

#define DAMPING_FACTOR  16

typedef uint16_t ll_state_t;

struct ll_event;
typedef void (*ll_event_cb_t)(struct ll_obj *obj, struct ll_event *event);
//typedef void (*ll_event_cb_t)(struct ll_event *event);
typedef void (*ll_draw_cb_t)(struct ll_obj *obj, uint8_t *fb, int line_bytes, const ll_area_t *clip);

#define LL_STATE_DEFAULT   0x0000
#define LL_STATE_PRESSED   0x0001
#define LL_STATE_FOCUSED   0x0002
#define LL_STATE_CHECKED   0x0004
#define LL_STATE_DISABLED  0x0008
#define LL_STATE_USER_1    0x0010

#define LL_OBJ_FLAG_CLICKABLE    0x01  // 可接收输入事件
#define LL_OBJ_FLAG_EVENT_BUBBLE 0x02  // 事件冒泡到 parent
#define LL_OBJ_FLAG_HIDDEN       0x04  // 不可见，跳过渲染
#define LL_OBJ_FLAG_CHECKABLE    0x08  // 可切换 CHECKED 状态
#define LL_OBJ_FLAG_SCROLLABLE   0x10  // 可滚动


#define SB_WIDTH  4
#define SB_HEIGHT 10
#define SB_COLOR  0x80FFFFFF
#define SB_OPA    128


typedef enum ll_event_code{
LL_EVENT_PRESSED = 0,       // 按下事件         手指触碰屏幕的瞬间 
LL_EVENT_PRESSING,          // 按下中事件       手指在屏幕上的移动
LL_EVENT_RELEASED,          // 松开事件         手指离开屏幕的瞬间
LL_EVENT_CLICKED,           // 完整点击事件     手指在屏幕上的移动，最后松开屏幕的瞬间触发
LL_EVENT_LONG_PRESSED,      // 长按事件         手指在屏幕上的移动，最后松开屏幕的瞬间触发
LL_EVENT_VALUE_CHANGED,     // 值改变事件       手指在屏幕上的移动，最后松开屏幕的瞬间触发
LL_EVENT_FOCUSED,           // 获得焦点事件     手指触碰屏幕上的瞬间触发
LL_EVENT_DEFOCUSED,         // 失去焦点事件     手指离开屏幕上的瞬间触发
LL_EVENT_DELETE,            // 删除事件         手指离开屏幕上的瞬间触发，用于删除对象或释放资源
LL_EVENT_SIZE_CHANGED,      // 夺寸改变事件     手指在屏幕上的移动，最后松开屏幕的瞬间触发
LL_EVENT_DRAW_MAIN,       // 绘制事件，draw_cb 通过此事件调用，用于绘制对象
}ll_event_code_t;


typedef struct ll_event{
      struct ll_obj *original_target;          // 最初被点击的对象
      struct ll_obj *current_target;  // 当前被点击的对象
      ll_event_code_t code;           // 事件码
      void *user_data;                // 注册回调时绑定的用户数据
      void *param;                    // 事件参数（如输入设备指针）
      uint8_t stop_bubbling : 1;     // 置 1 则停止冒泡
      uint8_t deleted : 1;           // 置 1 则删除对象
}ll_event_t;


typedef struct ll_event_dsc {
    ll_event_cb_t cb;        // 回调函数
    void *user_data;         // 绑定数据
    ll_event_code_t filter;  // 只接收匹配此事件码的事件
} ll_event_dsc_t;
  
typedef struct {
    int16_t x;
    int16_t y;
} ll_scroll_t;



/* ===== 基对象 ===== */
typedef struct ll_obj{
    ll_area_t coords;
    struct ll_obj *parent;
    struct ll_obj *first_child;
    struct ll_obj *next_sibling;
    ll_obj_style_t *styles;
    ll_event_dsc_t *event_dsc;
    ll_draw_cb_t draw_cb;
    ll_scroll_t scroll;
    ll_state_t state;
    uint8_t style_cnt;
    uint8_t event_dsc_cnt;
    uint8_t flags;
}ll_obj_t;


typedef struct _ll_obj_class_t{
    const struct _ll_obj_class_t *base_class;
    void(*constructor)(const struct _ll_obj_class_t *class_p,ll_obj_t *obj);
    void(*destructor)(const struct _ll_obj_class_t *class_p,ll_obj_t *obj);
    void(*event_cb)(const struct _ll_obj_class_t *class_p,ll_obj_t *obj,ll_event_t *event);
    void (*draw_cb)(ll_obj_t *obj, uint8_t *fb, int line_bytes, const ll_area_t *clip);
    uint32_t instance_size;
    const char *name;
}ll_obj_class_t;

extern const ll_obj_class_t ll_obj_class;

/* ===== API 声明 ===== */

ll_obj_t *ll_obj_create(const ll_obj_class_t *class_p, ll_obj_t *parent);

void ll_obj_del(ll_obj_t *obj);

void ll_obj_set_pos(ll_obj_t *obj,int16_t x,int16_t y);

void ll_obj_set_size(ll_obj_t *obj,uint16_t w,uint16_t h); 

void ll_obj_invalidate(ll_obj_t *obj);

void ll_obj_get_screen_coords(ll_obj_t *obj,ll_area_t *screen_coords);

int16_t ll_obj_get_content_height(ll_obj_t *obj);
int16_t ll_obj_get_content_width(ll_obj_t *obj);

//滚动处理
void ll_obj_scroll_by(ll_obj_t *obj, int16_t dx, int16_t dy);



//事件处理
void ll_obj_add_state(ll_obj_t *obj, ll_state_t state);
void ll_obj_clear_state(ll_obj_t *obj, ll_state_t state);
bool ll_obj_has_state(const ll_obj_t *obj, ll_state_t state);
ll_state_t ll_obj_get_state(const ll_obj_t *obj);
  
  // 事件 API
void ll_obj_add_event_cb(ll_obj_t *obj, ll_event_cb_t cb,
                           ll_event_code_t filter, void *user_data);
void ll_event_send(ll_obj_t *obj, ll_event_code_t code, void *param);


#endif

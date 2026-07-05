#ifndef LL_STYLE_H
#define LL_STYLE_H

#include "ll_color.h"
#include <stdbool.h>

 typedef enum {
      // group 0: 尺寸/位置/内边距 (0-15)
      LL_STYLE_PROP_RADIUS = 0,
      LL_STYLE_PROP_PAD_TOP,
      LL_STYLE_PROP_PAD_BOTTOM,
      LL_STYLE_PROP_PAD_LEFT,
      LL_STYLE_PROP_PAD_RIGHT,
      LL_STYLE_PROP_PAD_ALL,
      LL_STYLE_PROP_PAD_GAP,

      // group 1: 背景 (16-31)
      LL_STYLE_PROP_BG_COLOR = 16,
      LL_STYLE_PROP_BG_OPA,

      // group 2: 边框 (32-47)
      LL_STYLE_PROP_BORDER_COLOR = 32,
      LL_STYLE_PROP_BORDER_WIDTH,
      LL_STYLE_PROP_BORDER_SIDE,

      // group 3: 文字 (48-63)
      LL_STYLE_PROP_TEXT_COLOR = 48,
      LL_STYLE_PROP_TEXT_FONT,
      LL_STYLE_PROP_TEXT_OPA,

      // group 4: 整体透明度 (64-79)
      LL_STYLE_PROP_OPA = 64,
      
        LL_STYLE_PROP_LAYOUT = 80,        // NONE / FLEX                            
        LL_STYLE_PROP_FLEX_FLOW,          // ROW / COLUMN                           
        LL_STYLE_PROP_FLEX_MAIN_PLACE,    // START / CENTER / END / SPACE_BETWEEN   
        LL_STYLE_PROP_FLEX_CROSS_PLACE,   // START / CENTER / END / STRETCH         
        LL_STYLE_PROP_FLEX_GAP,           // 子对象间距（像素）
      
      // 后续扩展：SHADOW_* → group 5, OUTLINE_* → group 6, ...
      LL_STYLE_PROP_COUNT
  } ll_style_prop_t;


typedef union{
    int32_t num;
    const void *ptr;
    ll_color_t color;
}ll_style_value_t;

typedef struct{
    uint16_t prop1;
    uint8_t prop_cnt;
    uint8_t has_group;
    union {
        ll_style_value_t value1;
        uint8_t *values_and_props;
    }v_p;
}ll_style_t;


typedef struct {
    ll_style_t *style;        // 指向独立样式
    uint32_t selector : 24;   // state | part
} ll_obj_style_t;

typedef enum {
    LL_STYLE_RES_NOT_FOUND,
    LL_STYLE_RES_FOUND
} ll_style_res_t;



typedef enum {
    LL_LAYOUT_NONE = 0,
    LL_LAYOUT_FLEX
} ll_layout_t;

typedef enum {
    LL_FLEX_FLOW_ROW = 0,
    LL_FLEX_FLOW_COLUMN
} ll_flex_flow_t;

typedef enum {
    LL_FLEX_PLACE_START = 0,
    LL_FLEX_PLACE_CENTER,
    LL_FLEX_PLACE_END,
    LL_FLEX_PLACE_SPACE_BETWEEN,
    LL_FLEX_PLACE_STRETCH
} ll_flex_place_t;








typedef uint32_t ll_part_t;

// selector = state | (part << 16)
// state: 低 16 位，位掩码（可组合）
// part:  高 8 位，互斥值
#define LL_PART_MAIN      0x000000
#define LL_PART_SCROLLBAR 0x010000  // 后续用
#define LL_PART_INDICATOR 0x020000  // slider 填充条
#define LL_PART_KNOB      0x030000  // slider 旋钮
#define LL_SELECTOR(state, part)  ((state) | (part))

//边框
#define LL_BORDER_SIDE_NONE     0x00
#define LL_BORDER_SIDE_TOP      0x01
#define LL_BORDER_SIDE_BOTTOM   0x02
#define LL_BORDER_SIDE_LEFT     0x04
#define LL_BORDER_SIDE_RIGHT    0x08
#define LL_BORDER_SIDE_FULL     0x0F


struct ll_obj ;

// 样式操作
void ll_style_init(ll_style_t *style);
void ll_style_set_prop(ll_style_t *style, ll_style_prop_t prop, 
ll_style_value_t value);
ll_style_res_t ll_style_get_prop(const ll_style_t *style, ll_style_prop_t prop, ll_style_value_t *value);
bool ll_style_remove_prop(ll_style_t *style, ll_style_prop_t prop);
// 对象绑定/解绑
void ll_obj_add_style(struct ll_obj *obj, ll_style_t *style, uint32_t selector);
void ll_obj_remove_style(struct ll_obj *obj, ll_style_t *style, uint32_t selector);
// 样式解析（渲染时用）
ll_style_value_t ll_obj_get_style_prop(struct ll_obj *obj, ll_part_t part, 
ll_style_prop_t prop);

#endif

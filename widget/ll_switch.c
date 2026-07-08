#include "ll_switch.h"
#include "ll_mem.h"
#include "ll_obj.h"
#include "ll_style.h"

extern void ll_draw_rect_fill(uint8_t *fb, int line_bytes,const ll_area_t *area, ll_color_t color, uint8_t opa, const ll_area_t *clip);
extern void ll_draw_fill_radius(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, const ll_area_t *clip);
extern void ll_draw_rect_border_full(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, uint8_t width, const ll_area_t *clip);
extern void ll_draw_rect_border(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint8_t width, uint8_t side, const ll_area_t *clip);

static void ll_switch_constructor(const ll_obj_class_t *class_p, ll_obj_t *obj)
{
    (void)class_p;
    obj->flags |= LL_OBJ_FLAG_CLICKABLE | LL_OBJ_FLAG_CHECKABLE;
}

static void ll_switch_event_cb(ll_obj_t *obj, ll_event_t *e)
{
    if(obj == NULL){
        return;
    }
    ll_switch_t *cb = (ll_switch_t *)obj;
    cb->checked = !cb->checked;
    if(cb->checked){
        ll_obj_add_state(obj, LL_STATE_CHECKED);
        ll_event_send(obj, LL_EVENT_VALUE_CHANGED,NULL);
    }else{
        ll_obj_clear_state(obj, LL_STATE_CHECKED);
        ll_event_send(obj, LL_EVENT_VALUE_CHANGED,NULL);
    }
}

static void ll_switch_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t *clip)
{
    if(obj == NULL) return;
    ll_switch_t *switch_obj = (ll_switch_t *)obj;
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);
    int16_t h = area.end_y - area.start_y + 1;
    int16_t radius = (h -4) / 2;
    int16_t cy = area.start_y + h / 2;
    int16_t cx;
    if(switch_obj->checked){
        cx = area.end_x - 2 - radius;
    }else{
        cx = area.start_x + 2 + radius;
    }
    ll_area_t knob;
    knob.start_x = cx - radius;
    knob.start_y = cy - radius;
    knob.end_x = cx + radius;
    knob.end_y = cy + radius;

    ll_style_value_t bg_color = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_COLOR);
    ll_style_value_t bg_opa = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_OPA);
    ll_style_value_t knob_color = ll_obj_get_style_prop(obj, LL_PART_KNOB, LL_STYLE_PROP_BG_COLOR);
    ll_style_value_t knob_opa = ll_obj_get_style_prop(obj, LL_PART_KNOB, LL_STYLE_PROP_BG_OPA);

    ll_draw_fill_radius(db, line_bytes, &area, bg_color.color, bg_opa.num, h/2, clip);
    ll_draw_fill_radius(db, line_bytes, &knob, knob_color.color, knob_opa.num, radius, clip);
}

const ll_obj_class_t ll_switch_class = {
    .base_class = &ll_obj_class,
    .constructor = ll_switch_constructor,
    .destructor = NULL,
    .event_cb = NULL,
    .draw_cb = ll_switch_draw,
    .instance_size = sizeof(ll_switch_t),
    .name = "switch",
};

ll_switch_t *ll_switch_create(ll_obj_t *parent)
{
    ll_switch_t *switch_obj = (ll_switch_t *)ll_obj_create(&ll_switch_class, parent);
    if (switch_obj == NULL) return NULL;
    switch_obj->checked = false;
    switch_obj->obj.coords.end_x = 49;
    switch_obj->obj.coords.end_y = 24;
    ll_obj_add_event_cb(&switch_obj->obj, ll_switch_event_cb, LL_EVENT_CLICKED, NULL);
    return switch_obj;
}



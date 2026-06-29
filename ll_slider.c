#include "ll_slider.h"
#include "ll_obj.h"
#include "ll_mem.h"
#include "ll_style.h"
#include "ll_indev.h"

#include <stdint.h>

extern void ll_draw_rect_fill(uint8_t *fb, int line_bytes,const ll_area_t *area, ll_color_t color, uint8_t opa, const ll_area_t *clip);
extern void ll_draw_fill_radius(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, const ll_area_t *clip);
extern void ll_draw_rect_border_full(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, uint8_t width, const ll_area_t *clip);
extern void ll_draw_rect_border(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint8_t width, uint8_t side, const ll_area_t *clip);

static void ll_slider_event(ll_obj_t *obj, ll_event_t *e)
{
    ll_slider_t *slider = (ll_slider_t *)obj;
    ll_indev_t *indev = e->param;
    if(indev == NULL) return;

    int16_t x = indev->hal_indev.x;
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);
    int16_t w = area.end_x - area.start_x + 1;
    int16_t track_w = w - slider->knob_radius * 2;
    int16_t track_x = x - area.start_x - slider->knob_radius;
    int16_t new_val = slider->min_value + track_x * (slider->max_value - slider->min_value) / track_w;
    
    if(new_val < slider->min_value) {
        new_val = slider->min_value;
    }
    if(new_val > slider->max_value) {
        new_val = slider->max_value;
    }
    if(new_val != slider->value) {
        slider->value = new_val;
        ll_obj_invalidate(obj);
        ll_event_send(obj, LL_EVENT_VALUE_CHANGED, NULL);
    }
}

static void ll_slider_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t *clip)
{
    ll_slider_t *slider = (ll_slider_t *)obj;
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);

    int16_t w = area.end_x - area.start_x + 1;
    int16_t h = area.end_y - area.start_y + 1;

    ll_style_value_t track_color = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_COLOR);
    ll_style_value_t track_opa = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_OPA);
    ll_draw_fill_radius(db, line_bytes, &area, track_color.color, track_opa.num, h/2, clip);
    
    int16_t track_w = w - slider->knob_radius * 2;
    int16_t knob_x = area.start_x + slider->knob_radius + (int32_t)(slider->value - slider->min_value) * track_w / (slider->max_value - slider->min_value);
    
    ll_area_t indicator;
    indicator.start_x = area.start_x;
    indicator.start_y = area.start_y;
    indicator.end_x = knob_x;
    indicator.end_y = area.end_y;
    ll_style_value_t indi_color = ll_obj_get_style_prop(obj, LL_PART_INDICATOR, LL_STYLE_PROP_BG_COLOR);
    ll_style_value_t indi_opa = ll_obj_get_style_prop(obj, LL_PART_INDICATOR, LL_STYLE_PROP_BG_OPA);
    ll_draw_fill_radius(db, line_bytes, &indicator, indi_color.color, indi_opa.num, h/2, clip);
    ll_area_t indicator2;
    indicator2.start_x = indicator.end_x - slider->knob_radius;
    indicator2.start_y = area.start_y;
    indicator2.end_x = indicator.end_x;
    indicator2.end_y = area.end_y;
    ll_draw_rect_fill(db, line_bytes, &indicator2, indi_color.color, indi_opa.num, clip);

    int16_t  knob_y = area.start_y + h/2 ;
    int16_t knob_r = slider->knob_radius;
    ll_area_t knob;
    knob.start_x = knob_x - knob_r;
    knob.start_y = knob_y - knob_r;
    knob.end_x = knob_x + knob_r;
    knob.end_y = knob_y + knob_r;
    ll_style_value_t knob_color = ll_obj_get_style_prop(obj, LL_PART_KNOB, LL_STYLE_PROP_BG_COLOR);
    ll_style_value_t knob_opa = ll_obj_get_style_prop(obj, LL_PART_KNOB, LL_STYLE_PROP_BG_OPA);
    ll_draw_fill_radius(db, line_bytes, &knob, knob_color.color, knob_opa.num, knob_r, clip);

}

ll_slider_t *ll_slider_create(ll_obj_t *parent, int16_t min_value, int16_t max_value, int16_t value)
{
    ll_slider_t *slider = (ll_slider_t *)ll_alloc(sizeof(ll_slider_t));
    if (slider == NULL) {
        return NULL;
    }
    if(parent != NULL)
    {
        if(parent->first_child == NULL)
        {
            parent->first_child = &slider->obj;
        }else
        {
            ll_obj_t *current = parent->first_child;
            while(current->next_sibling != NULL)
                current = current->next_sibling;         
            current->next_sibling = &slider->obj;
        }
    }
    slider->obj.parent = parent;
    slider->obj.first_child = NULL;
    slider->obj.next_sibling = NULL;
    slider->obj.styles = NULL;
    slider->obj.style_cnt = 0;
    slider->obj.state = 0;
    slider->obj.flags = 0;
    slider->obj.event_dsc_count = 0;
    slider->obj.draw_cb = ll_slider_draw;
    slider->obj.flags |= LL_OBJ_FLAG_CLICKABLE;
    slider->obj.coords.start_x = 0;
    slider->obj.coords.start_y = 0;
    slider->obj.coords.end_x = 199;
    slider->obj.coords.end_y = 19;
    slider->min_value = min_value;
    slider->max_value = max_value;
    slider->value = value;
    slider->knob_radius = 10;
    ll_obj_add_event_cb(&slider->obj, ll_slider_event, LL_EVENT_PRESSED, NULL);
    ll_obj_add_event_cb(&slider->obj, ll_slider_event, LL_EVENT_PRESSING, NULL);
    return slider;
} 

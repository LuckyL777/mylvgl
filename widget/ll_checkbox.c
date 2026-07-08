#include "ll_checkbox.h"
#include "ll_font.h"
#include "ll_mem.h"
#include <string.h>

extern void ll_draw_rect_fill(uint8_t *fb, int line_bytes,const ll_area_t *area, ll_color_t color, uint8_t opa, const ll_area_t *clip);
extern void ll_draw_fill_radius(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, const ll_area_t *clip);
extern void ll_draw_rect_border_full(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, uint8_t width, const ll_area_t *clip);
extern void ll_draw_rect_border(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint8_t width, uint8_t side, const ll_area_t *clip);

static void ll_checkbox_event_cb(ll_obj_t *obj, ll_event_t *event){
    if(obj == NULL){
        return;
    }
    ll_checkbox_t *cb = (ll_checkbox_t *)obj;
    cb->checked = !cb->checked;
    if(cb->checked){
        ll_obj_add_state(obj, LL_STATE_CHECKED);
        ll_event_send(obj, LL_EVENT_VALUE_CHANGED,NULL);
    }else{
        ll_obj_clear_state(obj, LL_STATE_CHECKED);
        ll_event_send(obj, LL_EVENT_VALUE_CHANGED,NULL);
    }
}

static void ll_checkbox_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t *clip)
{
    if(obj == NULL){
        return;
    }
    ll_checkbox_t *cb = (ll_checkbox_t *)obj;
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);
    int16_t h = area.end_y - area.start_y + 1;
    ll_area_t box;
    box.start_x = area.start_x;
    box.start_y = area.start_y;
    box.end_x = area.start_x + h - 1;
    box.end_y = area.end_y;

    if(cb->checked){
        ll_style_value_t color = ll_obj_get_style_prop(obj, LL_PART_INDICATOR, LL_STYLE_PROP_BG_COLOR);
        ll_style_value_t opa = ll_obj_get_style_prop(obj, LL_PART_INDICATOR, LL_STYLE_PROP_BG_OPA);
        ll_style_value_t r = ll_obj_get_style_prop(obj, LL_PART_INDICATOR, LL_STYLE_PROP_RADIUS);
        ll_draw_fill_radius(db, line_bytes, &box, color.color, opa.num, r.num, clip);
    }else{
        ll_style_value_t border_color = ll_obj_get_style_prop(obj, LL_PART_INDICATOR, LL_STYLE_PROP_BORDER_COLOR);
        ll_style_value_t border_w = ll_obj_get_style_prop(obj, LL_PART_INDICATOR, LL_STYLE_PROP_BORDER_WIDTH);
        ll_draw_rect_border(db, line_bytes, &box, border_color.color, 255, border_w.num, LL_BORDER_SIDE_FULL, clip);
    }

}


ll_checkbox_t *ll_checkbox_create(ll_obj_t *parent, const char *text, const ll_font_t *font)
{
    ll_checkbox_t *checkbox = (ll_checkbox_t *)ll_alloc(sizeof(ll_checkbox_t));
    if (checkbox == NULL) {
        return NULL;
    }
    if(parent != NULL)
    {
        if(parent->first_child == NULL)
        {
            parent->first_child = &checkbox->obj;
        }else
        {
            ll_obj_t *current = parent->first_child;
            while(current->next_sibling != NULL)
                current = current->next_sibling;         
            current->next_sibling = &checkbox->obj;
        }
    }
    checkbox->checked = false;
    checkbox->label = ll_label_create(&checkbox->obj, text, font);
    if(checkbox->label == NULL){
        ll_free(checkbox);
        return NULL;
    }
    const ll_font_t *fnt = checkbox->label->font;
    uint16_t h = fnt->glyph_bitmap ? fnt->line_height : fnt->char_h;
    uint16_t w = h + 4 + ll_text_get_width(fnt, text);
    checkbox->obj.coords.start_x = 0;
    checkbox->obj.coords.start_y = 0;
    checkbox->obj.coords.end_x = w -1;
    checkbox->obj.coords.end_y = h -1;
    checkbox->obj.parent = parent;
    checkbox->obj.next_sibling = NULL;
    checkbox->obj.styles = NULL;
    checkbox->obj.style_cnt = 0;
    checkbox->obj.state = 0;
    checkbox->obj.flags = 0;
    checkbox->obj.event_dsc_cnt = 0;
    checkbox->obj.draw_cb = ll_checkbox_draw;
    checkbox->obj.flags |= LL_OBJ_FLAG_CLICKABLE | LL_OBJ_FLAG_CHECKABLE;
    ll_obj_set_pos(&checkbox->label->obj, h + 4, 0);
    ll_obj_add_event_cb(&checkbox->obj, ll_checkbox_event_cb, LL_EVENT_CLICKED, NULL);
    return checkbox;
}   
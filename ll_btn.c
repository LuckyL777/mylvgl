#include "ll_btn.h"
#include "ll_obj.h"
#include "ll_mem.h"
#include "ll_style.h"
#include <stdio.h>

extern void ll_draw_rect_fill(uint8_t *fb, int line_bytes,const ll_area_t *area, ll_color_t color, uint8_t opa, const ll_area_t *clip);
extern void ll_draw_fill_radius(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, const ll_area_t *clip);
extern void ll_draw_rect_border_full(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint32_t radius, uint8_t width, const ll_area_t *clip);
extern void ll_draw_rect_border(uint8_t *db, int line_bytes, const ll_area_t *area, ll_color_t color, uint8_t opa, uint8_t width, uint8_t side, const ll_area_t *clip);


static void ll_btn_draw(ll_obj_t *obj, uint8_t *db, int line_bytes, const ll_area_t *clip)
{
    if(obj == NULL){
        return;
    }
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);
    ll_style_value_t val = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_COLOR);
    ll_style_value_t r = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_RADIUS);
    ll_style_value_t opa = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BG_OPA);
    ll_style_value_t border_color = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BORDER_COLOR);
    ll_style_value_t border_width = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BORDER_WIDTH);
    ll_style_value_t border_side = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_BORDER_SIDE);

    bool draw_border_full = (border_side.num & LL_BORDER_SIDE_FULL)==LL_BORDER_SIDE_FULL;
    bool draw_corner_ul = (border_side.num & LL_BORDER_SIDE_TOP) && (border_side.num & LL_BORDER_SIDE_LEFT);
    bool draw_corner_ur = (border_side.num & LL_BORDER_SIDE_TOP) && (border_side.num & LL_BORDER_SIDE_RIGHT);
    bool draw_corner_ll = (border_side.num & LL_BORDER_SIDE_BOTTOM) && (border_side.num & LL_BORDER_SIDE_LEFT);
    bool draw_corner_lr = (border_side.num & LL_BORDER_SIDE_BOTTOM) && (border_side.num & LL_BORDER_SIDE_RIGHT);

    // /* debug: print style properties */
    // {
    //     uint32_t c = val.color;
    //     printf("[btn_draw] BG_COLOR:   A=%3d R=%3d G=%3d B=%3d (0x%08X)\n",
    //            (c>>24)&0xFF, (c>>16)&0xFF, (c>>8)&0xFF, c&0xFF, c);
    //     printf("[btn_draw] RADIUS:     %ld\n", (long)r.num);
    //     printf("[btn_draw] BG_OPA:     %ld\n", (long)opa.num);
    //     c = border_color.color;
    //     printf("[btn_draw] BORDER_CLR: A=%3d R=%3d G=%3d B=%3d (0x%08X)\n",
    //            (c>>24)&0xFF, (c>>16)&0xFF, (c>>8)&0xFF, c&0xFF, c);
    //     printf("[btn_draw] BORDER_W:   %ld\n", (long)border_width.num);
    //     printf("[btn_draw] BORDER_SIDE:0x%lX\n", (long)border_side.num);
    // }
    
    if(r.num > 0)
    {
        ll_draw_fill_radius(db, line_bytes, &area, val.color, opa.num, r.num, clip);
        if((border_side.num & LL_BORDER_SIDE_FULL) == LL_BORDER_SIDE_FULL)
        {
            ll_draw_rect_border_full(db, line_bytes, &area, border_color.color, opa.num, r.num, border_width.num, clip);
        }else{
            ll_draw_rect_border(db, line_bytes, &area, border_color.color, opa.num, border_width.num, border_side.num, clip);
        }
    }else {
        ll_draw_rect_fill(db, line_bytes, &area, val.color, opa.num, clip);
        if((border_side.num & LL_BORDER_SIDE_FULL) == LL_BORDER_SIDE_FULL)
        {
            ll_draw_rect_border_full(db, line_bytes, &area, border_color.color, opa.num, r.num, border_width.num, clip);
        }else{
            ll_draw_rect_border(db, line_bytes, &area, border_color.color, opa.num, border_width.num, border_side.num, clip);
        }
    }
}



// void ll_btn_set_click_cb(ll_btn_t *btn, ll_btn_cb_t cb)
// {
//     if(btn == NULL){
//         return;
//     }
//     btn->cb = cb;
// }

ll_btn_t *ll_btn_create(ll_obj_t *parent, const char *text, const ll_font_t *font, uint16_t w, uint16_t h)
{
    ll_btn_t *btn = (ll_btn_t *)ll_alloc(sizeof(ll_btn_t));
    if(btn == NULL){
        return NULL;
    }
    btn->obj.coords.start_x = 0;
    btn->obj.coords.start_y = 0;
    btn->obj.coords.end_x = w -1;
    btn->obj.coords.end_y = h -1;
    if(parent != NULL)
    {
        if(parent->first_child == NULL)
        {
            parent->first_child = &btn->obj;
        }else
        {
            ll_obj_t *current = parent->first_child;
            while(current->next_sibling != NULL)
                current = current->next_sibling;         
            current->next_sibling = &btn->obj;
        }
    }
    btn->obj.parent = parent;
    btn->obj.first_child = NULL;
    btn->obj.next_sibling = NULL;
    btn->obj.styles = NULL;
    btn->obj.style_cnt = 0;
    btn->obj.state = 0;
    btn->obj.flags = 0;
    btn->obj.event_dsc_count = 0;
    btn->obj.draw_cb = ll_btn_draw;
    btn->obj.flags |= LL_OBJ_FLAG_CLICKABLE;
    btn->label = ll_label_create(&btn->obj, text, font);
    if(btn->label == NULL){
        ll_free(btn);
        return NULL;
    }
    ll_obj_set_pos(&btn->label->obj, (w - btn->label->obj.coords.end_x - btn->label->obj.coords.start_x + 1)/2, 
                                         (h - btn->label->obj.coords.end_y - btn->label->obj.coords.start_y + 1)/2);
    return btn;
}



// bool ll_btn_is_pressed(ll_btn_t *btn, uint16_t x, uint16_t y)
// {
//     if(btn == NULL){
//         return false;
//     }
//     ll_area_t area;
//     ll_obj_get_screen_coords(&btn->obj, &area);
//     if(area.start_x <= x && x <= area.end_x && area.start_y <= y && y <= area.end_y){
//         return true;
//     }
//     return false;
// }




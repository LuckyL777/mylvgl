#include "ll_label.h"
#include "ll_font.h"
#include "ll_obj.h"
#include "ll_mem.h"
#include <string.h>

extern void ll_draw_label(uint8_t *fb, int line_bytes, const ll_font_t *font,
                            const char *text, int16_t x, int16_t y, ll_color_t color, const ll_area_t * clip);

                            
static void ll_label_draw(ll_obj_t *obj, uint8_t *fb, int line_bytes, const 
ll_area_t * clip)
{
    if(obj == NULL) return;
    ll_label_t *label = (ll_label_t*)obj;
    ll_area_t area;
    ll_obj_get_screen_coords(obj, &area);

//       // 先画背景
//       ll_style_value_t bg = ll_obj_get_style_prop(obj, LL_PART_MAIN,
//   LL_STYLE_PROP_BG_COLOR);
//       ll_style_value_t bg_opa = ll_obj_get_style_prop(obj, LL_PART_MAIN,
//   LL_STYLE_PROP_BG_OPA);
//       if(bg_opa.num > 0) {
//           ll_draw_rect_fill(fb, line_bytes, &area, bg.color, bg_opa.num, clip);
//       }

      // 再画文字
    ll_style_value_t val = ll_obj_get_style_prop(obj, LL_PART_MAIN, LL_STYLE_PROP_TEXT_COLOR);
    ll_draw_label(fb, line_bytes, label->font, label->text, area.start_x, area.start_y, val.color, clip);
  } 


void ll_label_set_text(ll_label_t *label, const char *text)
{
    if(label == NULL){
        return;
    }
    ll_free(label->text);
    label->text = strdup(text);
    label->obj.coords.end_x = ll_text_get_width(label->font, text) - 1;
    ll_obj_invalidate(&label->obj);
}

ll_label_t* ll_label_create(ll_obj_t *parent, const char *text, const ll_font_t *font)
{
    ll_label_t *label = (ll_label_t*)ll_alloc(sizeof(ll_label_t));
    if(label == NULL){
        return NULL;
    }
    label->obj.coords.start_x = 0;
    label->obj.coords.start_y = 0;
    label->obj.coords.end_x = ll_text_get_width(font, text) - 1;
    label->obj.coords.end_y = (font->glyph_bitmap ? font->line_height : font->char_h) - 1;
    if(parent != NULL)
    {
        if(parent->first_child == NULL)
        {
            parent->first_child = &label->obj;
        }else
        {
            ll_obj_t *current = parent->first_child;
            while(current->next_sibling != NULL)
                current = current->next_sibling;         
            current->next_sibling = &label->obj;
        }
    }
    label->obj.parent = parent;
    label->obj.first_child = NULL;
    label->obj.next_sibling = NULL;
    label->obj.styles = NULL;
    label->obj.style_cnt = 0;
    label->obj.state = 0;
    label->obj.flags = 0;
    label->obj.event_dsc_cnt = 0;
    label->obj.draw_cb = ll_label_draw;

    label->text = strdup(text);
    label->font = font;
    return label;
}





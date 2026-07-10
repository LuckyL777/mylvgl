#include "ll_label.h"
#include "ll_font.h"
#include "ll_obj.h"
#include "ll_mem.h"
#include <string.h>

extern void ll_draw_label(uint8_t *fb, int line_bytes, const ll_font_t *font,
                            const char *text, int16_t x, int16_t y, ll_color_t color, const ll_area_t * clip);

static void ll_label_constructor(const ll_obj_class_t *class_p, ll_obj_t *obj)
{
    (void)class_p;
    (void)obj;
}
                           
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
    if(label == NULL || text == NULL) return;

    // 文本没变则跳过
    if(label->text && strcmp(label->text, text) == 0) return;

    // 先标记旧区域为脏
    ll_obj_invalidate(&label->obj);

    ll_free(label->text);
    label->text = strdup(text);
    if(label->text == NULL) return;

    label->obj.coords.end_x = label->obj.coords.start_x + ll_text_get_width(label->font, text) - 1;

    // 标记新区域为脏
    ll_obj_invalidate(&label->obj);
}

const ll_obj_class_t ll_label_class = {
    .base_class = &ll_obj_class,
    .constructor = ll_label_constructor,
    .destructor = NULL,
    .event_cb = NULL,
    .draw_cb = ll_label_draw,
    .instance_size = sizeof(ll_label_t),
    .name = "label",
};

ll_label_t *ll_label_create(ll_obj_t *parent, const char *text, const ll_font_t *font) {
    ll_label_t *label = (ll_label_t *)ll_obj_create(&ll_label_class, parent);
    label->text = strdup(text);
    label->font = font;
    label->obj.coords.end_x = ll_text_get_width(font, text) -1;
    label->obj.coords.end_y = (font->glyph_bitmap ? font->line_height : font->char_h) - 1;
    return label;
}



#ifndef LL_DROPDOWN_H
#define LL_DROPDOWN_H

#include "ll_obj.h"
#include "ll_font.h"

typedef struct ll_dropdown {
    ll_obj_t obj;
    char *options;
    const ll_font_t *font;
    uint16_t selected;
    uint16_t option_cnt;
    ll_obj_t *list;
} ll_dropdown_t;

extern const ll_obj_class_t ll_dropdown_class;
extern const ll_obj_class_t ll_dropdown_list_class;

ll_dropdown_t *ll_dropdown_create(ll_obj_t *parent);
void ll_dropdown_set_options(ll_dropdown_t *dd, const char *options);
void ll_dropdown_set_font(ll_dropdown_t *dd, const ll_font_t *font);
uint16_t ll_dropdown_get_selected(ll_dropdown_t *dd);

#endif

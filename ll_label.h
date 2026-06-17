#ifndef LL_LABEL_H
#define LL_LABEL_H

#include "ll_obj.h"
#include "ll_font.h"

typedef struct ll_label{
    ll_obj_t obj;
    char *text;
    const ll_font_t *font;
}ll_label_t;

ll_label_t* ll_label_create(ll_obj_t *parent, const char *text, const ll_font_t *font);
void ll_label_set_text(ll_label_t *label, const char *text);

#endif

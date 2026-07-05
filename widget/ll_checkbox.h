#ifndef _LL_CHECKBOX_H_
#define _LL_CHECKBOX_H_  

#include"ll_obj.h" 
#include"ll_label.h"

typedef struct 
{
    ll_obj_t obj;   
    ll_label_t *label;   
    bool checked;
}ll_checkbox_t;

ll_checkbox_t *ll_checkbox_create(ll_obj_t *parent, const char *text, const ll_font_t *font);
void ll_checkbox_set_checked(ll_checkbox_t *checkbox, bool checked);
bool ll_checkbox_get_checked(ll_checkbox_t *checkbox);

#endif

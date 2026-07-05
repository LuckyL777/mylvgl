#ifndef LL_SWITCH_H
#define LL_SWITCH_H
#include "ll_obj.h"
#include "ll_font.h"

typedef struct ll_switch{
    ll_obj_t obj;
    bool checked;
}ll_switch_t;

ll_switch_t *ll_switch_create(ll_obj_t *parent);
void ll_switch_set_checked(ll_switch_t *switch_obj, bool checked);
bool ll_switch_get_checked(ll_switch_t *switch_obj);

#endif



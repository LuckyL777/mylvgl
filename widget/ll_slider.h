#ifndef _LL_SLIDER_H_
#define _LL_SLIDER_H_  

#include "ll_obj.h"

typedef struct {
    ll_obj_t obj;
    int16_t value;
    int16_t min_value;
    int16_t max_value;
    int32_t knob_radius;
}ll_slider_t;

ll_slider_t *ll_slider_create(ll_obj_t *parent, int16_t min_value, int16_t max_value, int16_t value);

#endif

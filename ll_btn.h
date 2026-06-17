#ifndef LL_BTN_H
#define LL_BTN_H

#include "ll_obj.h"
#include "ll_label.h"
#include "ll_font.h"

struct ll_btn;
//typedef void (*ll_btn_cb_t)(struct ll_btn *btn);

typedef struct ll_btn{
    ll_obj_t obj;
    ll_label_t *label;                                   
}ll_btn_t;

ll_btn_t *ll_btn_create(ll_obj_t *parent, const char *text, const ll_font_t *font, uint16_t w, uint16_t h);
//void ll_btn_set_click_cb(ll_btn_t *btn, ll_btn_cb_t cb);
//bool ll_btn_is_pressed(ll_btn_t *btn, uint16_t x, uint16_t y);


#endif
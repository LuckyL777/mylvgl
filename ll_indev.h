#ifndef LL_INDEV_H
#define LL_INDEV_H

#include "ll_obj.h"
#include "ll_hal_indev.h"
#include "ll_anim.h"



#define SWIPE_ACCURACY 5


typedef struct ll_indev{
    ll_hal_indev_t hal_indev;
    ll_obj_t *press_obj;
    uint16_t start_x;
    uint16_t start_y;
    uint8_t scrolling;
    uint8_t scroll_dir;
    ll_anim_t *bounce_anim_x;
    ll_anim_t *bounce_anim_y;

}ll_indev_t;

void ll_indev_init(ll_indev_t *indev);
void ll_indev_deinit(ll_indev_t *indev);

void ll_indev_process(ll_indev_t *indev, ll_obj_t *root);


#endif

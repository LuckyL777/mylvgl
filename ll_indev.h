#ifndef LL_INDEV_H
#define LL_INDEV_H

#include "ll_obj.h"
#include "ll_hal_indev.h"
#include "ll_anim.h"



#define SWIPE_ACCURACY 5
#define INERTIA_FACTOR 512
#define INERTIA_DURATIONS_MS 300



typedef struct ll_indev{
    ll_hal_indev_t hal_indev;
    ll_obj_t *press_obj;
    uint16_t start_x;
    uint16_t start_y;
    uint8_t scrolling;
    uint8_t scroll_dir;
    ll_anim_t *bounce_anim_x;
    ll_anim_t *bounce_anim_y;
    ll_anim_t *inertia_anim;
    int16_t mov_avg_buf[4];
    int8_t mov_avg_idx;
    ll_obj_t *inertia_scroller;
   }ll_indev_t;

void ll_indev_init(ll_indev_t *indev, uint16_t xres, uint16_t yres);
void ll_indev_deinit(ll_indev_t *indev);

void ll_indev_process(ll_indev_t *indev, ll_obj_t *root);


#endif

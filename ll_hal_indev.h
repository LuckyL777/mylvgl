#ifndef LL_HAL_INDEV_H
#define LL_HAL_INDEV_H

#include <stdint.h>
#include <stdbool.h>

typedef struct ll_hal_indev{
    int fd;
    uint16_t x;
    uint16_t y;
    uint16_t prev_x;
    uint16_t prev_y;
    bool pressed;
    uint16_t screen_w;
    uint16_t screen_h;
}ll_hal_indev_t;

void ll_hal_indev_init(ll_hal_indev_t *indev, uint16_t screen_w, uint16_t screen_h);
bool ll_hal_indev_read(ll_hal_indev_t *indev);
void ll_hal_indev_deinit(ll_hal_indev_t *indev);



#endif
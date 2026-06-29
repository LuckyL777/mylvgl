#include "ll_hal_indev.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdbool.h>
#include <linux/input.h> // 系统定义输入设备操作的API

void ll_hal_indev_init(ll_hal_indev_t *indev, uint16_t screen_w, uint16_t screen_h)
{
    indev->fd = open("/dev/input/event0", O_RDWR | O_NONBLOCK);
    if(indev->fd < 0)
    {
        printf("open /dev/input/event0 failed\n");
        return;
    }
    indev->screen_w = screen_w;
    indev->screen_h = screen_h;
}

bool ll_hal_indev_read(ll_hal_indev_t *indev)
{
    struct input_event buf;
    uint16_t raw_x, raw_y;
    raw_x = indev->x;
    raw_y = indev->y;
    bool raw_pressed = indev->pressed;
    while(1){
    int ret = read(indev->fd, &buf, sizeof(buf));
    if(ret < 0)
    {
        if(errno != EAGAIN)
        {
            printf("read /dev/input/event0 failed\n");
            return false;
        }
        return false;
    }

    if(buf.type == EV_ABS && buf.code == ABS_X)
        raw_x = buf.value*indev->screen_w/1024;
    if(buf.type == EV_ABS && buf.code == ABS_Y)
        raw_y = buf.value*indev->screen_h/596;

    if(buf.type == EV_KEY && buf.code == BTN_TOUCH && buf.value == 0)
        raw_pressed = false;
    if(buf.type == EV_KEY && buf.code == BTN_TOUCH && buf.value == 1)
        raw_pressed = true;
    if(buf.type == EV_SYN)
    {
        indev->prev_x = indev->x;
        indev->prev_y = indev->y;
        indev->x = raw_x;
        indev->y = raw_y;
        indev->pressed = raw_pressed;
        //printf("x: %d, y: %d, pressed: %d\n", indev->x, indev->y, indev->pressed);
        return true;
    }
}
}

void ll_hal_indev_deinit(ll_hal_indev_t *indev)
{
    close(indev->fd);
}

        

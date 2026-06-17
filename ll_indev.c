#include "ll_indev.h"
#include "ll_area.h"
#include "ll_obj.h"
#include <stdio.h>



static ll_obj_t *hit_test(ll_obj_t *obj, uint16_t x, uint16_t y)
{
    if(obj == NULL) return NULL;

    ll_obj_t *child = obj->first_child;
    while (child != NULL) {
        ll_obj_t *hit = hit_test(child, x, y);
        if(hit != NULL) {
            return hit;
        }
        child = child->next_sibling;
    }
    if(obj->flags & LL_OBJ_FLAG_CLICKABLE) {
        ll_area_t area;
        ll_obj_get_screen_coords (obj, &area);
        if(ll_area_is_point_in(&area, x, y)) {
            return obj;
        }
    }
    return NULL;
}

void ll_indev_init(ll_indev_t *indev)
{
    ll_hal_indev_init(&indev->hal_indev);
    indev->press_obj = NULL;
}
void ll_indev_deinit(ll_indev_t *indev)
{
    ll_hal_indev_deinit(&indev->hal_indev);
    indev->press_obj = NULL;
}
void ll_indev_process(ll_indev_t *indev, ll_obj_t *root)
{
   ll_hal_indev_read(&indev->hal_indev);
   if(indev->hal_indev.pressed) {
        if(indev->press_obj == NULL) {//新按下对象
            ll_obj_t *hit = hit_test(root, indev->hal_indev.x, indev->hal_indev.y);
            if(hit != NULL) {
                indev->press_obj = hit;
                ll_obj_add_state(hit, LL_STATE_PRESSED);
                ll_event_send(hit, LL_EVENT_PRESSED,NULL);
            }
        }else{//持续按下对象
            ll_event_send(indev->press_obj, LL_EVENT_PRESSING,NULL);
        }
   }else{//松开对象
        if(indev->press_obj != NULL) {
            ll_obj_clear_state(indev->press_obj, LL_STATE_PRESSED);
            ll_event_send(indev->press_obj, LL_EVENT_RELEASED,NULL);
            ll_event_send(indev->press_obj, LL_EVENT_CLICKED,NULL);
            indev->press_obj = NULL;
        }
   }
}




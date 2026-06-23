#include "ll_indev.h"
#include "ll_area.h"
#include "ll_obj.h"
#include <stdlib.h>



static ll_obj_t *find_clickable(ll_obj_t *obj, uint16_t x, uint16_t y)
{
    if(obj == NULL) return NULL;

    ll_obj_t *child = obj->first_child;
    while (child != NULL) {
        ll_obj_t *click = find_clickable(child, x, y);
        if(click != NULL) {
            return click;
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

static ll_obj_t *find_scrollable(ll_obj_t *obj)
{
    if(obj == NULL) return NULL;
    ll_obj_t *current = obj;
    while (current != NULL) {
        if(current->flags & LL_OBJ_FLAG_SCROLLABLE)  
            return current;
        current = current->parent;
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
            ll_obj_t *hit = find_clickable(root, indev->hal_indev.x, indev->hal_indev.y);
            if(hit != NULL) {
                indev->press_obj = hit;
                indev->start_x = indev->hal_indev.x;
                indev->start_y = indev->hal_indev.y;
                indev->scrolling = 0;
                ll_obj_add_state(hit, LL_STATE_PRESSED);
                ll_event_send(hit, LL_EVENT_PRESSED,NULL);
            }
        }else{//持续按下对象
            int16_t dx = indev->hal_indev.x - indev->start_x;
            int16_t dy = indev->hal_indev.y - indev->start_y;
            if(abs(dx) > SWIPE_ACCURACY || abs(dy) > SWIPE_ACCURACY)
            {
                indev->scrolling = 1;
                ll_obj_t *screen = find_scrollable(indev->press_obj);
                if(screen != NULL) {
                    ll_obj_scroll_by(screen, -dx, -dy);
                    indev->start_x = indev->hal_indev.x;    
                    indev->start_y = indev->hal_indev.y;
                }
            }else{
                ll_event_send(indev->press_obj, LL_EVENT_PRESSING,NULL);
            }
        }
   }else{//松开对象
        if(indev->press_obj != NULL) {
            ll_obj_clear_state(indev->press_obj, LL_STATE_PRESSED);
            ll_event_send(indev->press_obj, LL_EVENT_RELEASED,NULL);
            if(!indev->scrolling)
            {
                ll_event_send(indev->press_obj, LL_EVENT_CLICKED,NULL);
            }
            indev->press_obj = NULL;
            indev->scrolling = 0;
        }
   }
}




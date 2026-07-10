#include "ll_indev.h"
#include "ll_area.h"
#include "ll_obj.h"
#include "ll_anim.h"
#include "ll_disp.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>


static void bounce_cb_x(ll_anim_t *anim, void *user_data) {
    ll_obj_t *obj = user_data;
    obj->scroll.x = anim->current_val;
    ll_obj_invalidate(obj);
}
static void bounce_cb_y(ll_anim_t *anim, void *user_data) {
    ll_obj_t *obj = user_data;
    obj->scroll.y = anim->current_val;
    ll_obj_invalidate(obj);
} 

static void inertia_cb_y(ll_anim_t *anim, void *user_data) {
    ll_obj_t *obj = user_data;
    int16_t new_y = anim->current_val;
    int16_t max_y =ll_obj_get_content_height(obj) - (obj->coords.end_y - obj->coords.start_y + 1);
    if(max_y < 0) new_y = 0;
    int16_t dy = new_y - obj->scroll.y;
    int16_t cur_y = obj->scroll.y;
    if(cur_y < 0) {
        dy = dy / (1 + (-cur_y) / DAMPING_FACTOR);
    } else if(cur_y > max_y) {
        dy = dy / (1 + (cur_y - max_y) / DAMPING_FACTOR);
    }
    obj->scroll.y += dy;
    ll_obj_invalidate(obj);
}

static void inertia_cb_x(ll_anim_t *anim, void *user_data) {
    ll_obj_t *obj = user_data;
    int16_t new_x = anim->current_val;
    int16_t max_x =ll_obj_get_content_width(obj) - (obj->coords.end_x - obj->coords.start_x + 1);
    if(max_x < 0) new_x = 0;
    int16_t dx = new_x - obj->scroll.x;
    int16_t cur_x = obj->scroll.x;
    if(cur_x < 0) {
        dx = dx / (1 + (-cur_x) / DAMPING_FACTOR*2);
    } else if(cur_x > max_x) {
        dx = dx / (1 + (cur_x - max_x) / DAMPING_FACTOR*2);
    }
    obj->scroll.x += dx;
    ll_obj_invalidate(obj);
}


static ll_obj_t *find_clickable(ll_obj_t *obj, uint16_t x, uint16_t y)
{
    if(obj == NULL) return NULL;
    if(obj->flags & LL_OBJ_FLAG_HIDDEN) return NULL;

    if(obj->flags & LL_OBJ_FLAG_SCROLLABLE) {                  
       ll_area_t area;                                        
       ll_obj_get_screen_coords(obj, &area);                  
       if(!ll_area_is_point_in(&area, x, y)) {                
            return NULL;                                       
        }                                                      
    }  

    ll_obj_t *child = obj->first_child;
    ll_obj_t *result = NULL;
    while (child != NULL) {
        ll_obj_t *found = find_clickable(child, x, y);
        if(found != NULL) {
            result = found;
        }
        child = child->next_sibling;
    }
    if(result != NULL) return result;
    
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

static void inertia_end_cb_y(ll_anim_t *anim, void *user_data) {
    ll_indev_t *indev = user_data;
    ll_obj_t *scroller = indev->inertia_scroller;
    if(scroller == NULL) return;
    int16_t max_y = ll_obj_get_content_height(scroller) - (scroller->coords.end_y - scroller->coords.start_y + 1);
    if(max_y < 0) max_y = 0;
    if(scroller->scroll.y > max_y || scroller->scroll.y < 0)
    {
        int target = scroller->scroll.y < 0 ? 0 : max_y;
        indev->bounce_anim_y = ll_anim_create(scroller->scroll.y, target,INERTIA_DURATIONS_MS,LL_EASING_EASE_OUT,  bounce_cb_y, scroller);
    }
    indev->inertia_anim = NULL;
}

static void inertia_end_cb_x(ll_anim_t *anim, void *user_data) {
    ll_indev_t *indev = user_data;
    ll_obj_t *scroller = indev->inertia_scroller;
    if(scroller == NULL) return;
    int16_t max_x = ll_obj_get_content_width(scroller) - (scroller->coords.end_x - scroller->coords.start_x + 1);
    if(max_x < 0) max_x = 0;
    if(scroller->scroll.x > max_x || scroller->scroll.x < 0)
    {
        int target = scroller->scroll.x < 0 ? 0 : max_x;
        indev->bounce_anim_x = ll_anim_create(scroller->scroll.x, target,INERTIA_DURATIONS_MS,LL_EASING_EASE_OUT,  bounce_cb_x, scroller);
    }
    indev->inertia_anim = NULL;
}

void ll_indev_init(ll_indev_t *indev, ll_disp_t *disp)
{
    indev->disp = disp;
    ll_hal_indev_init(&indev->hal_indev, disp->xres, disp->yres);
    indev->press_obj = NULL;
    indev->inertia_anim = NULL;
    indev->bounce_anim_x = NULL;
    indev->bounce_anim_y = NULL;
    indev->inertia_scroller = NULL;
    memset(indev->mov_avg_buf, 0, sizeof(indev->mov_avg_buf));
    indev->mov_avg_idx = 0;
}

void ll_indev_deinit(ll_indev_t *indev)
{
    ll_hal_indev_deinit(&indev->hal_indev);
    indev->press_obj = NULL;
}

void ll_indev_process(ll_indev_t *indev)
{
   ll_hal_indev_read(&indev->hal_indev);
   if(indev->hal_indev.pressed) {
        if(indev->press_obj == NULL) {//新按下对象
            ll_obj_t *hit = find_clickable(indev->disp->layer_sys, indev->hal_indev.x, indev->hal_indev.y);
            if(!hit) hit = find_clickable(indev->disp->layer_top, indev->hal_indev.x, indev->hal_indev.y);
            if(!hit) hit = find_clickable(indev->disp->act_scr, indev->hal_indev.x, indev->hal_indev.y);
            if(hit != NULL) {
                indev->press_obj = hit;
                indev->start_x = indev->hal_indev.x;
                indev->start_y = indev->hal_indev.y;
                indev->scrolling = 0;
                indev->scroll_dir = 0;
                ll_obj_add_state(hit, LL_STATE_PRESSED);
                ll_event_send(hit, LL_EVENT_PRESSED,indev);
            }
        }else{//持续按下对象
            int16_t dx = indev->hal_indev.x - indev->start_x;
            int16_t dy = indev->hal_indev.y - indev->start_y;
            if(abs(dx) > SWIPE_ACCURACY || abs(dy) > SWIPE_ACCURACY)
            {
                ll_obj_t *scroller = find_scrollable(indev->press_obj);
                if(scroller != NULL && scroller == indev->press_obj) {
                    indev->scrolling = 1;
                    if(indev->scroll_dir == 0)
                    {
                        indev->scroll_dir = (abs(dy) >= abs(dx)) ? 1 : 2;
                    }
                    if(indev->scroll_dir == 1)
                    {
                        indev->mov_avg_buf[indev->mov_avg_idx] = dy;
                        indev->mov_avg_idx = (indev->mov_avg_idx + 1) & 0x03;
                        ll_obj_scroll_by(scroller, 0, -dy);
                    }else if(indev->scroll_dir == 2)
                    {
                        indev->mov_avg_buf[indev->mov_avg_idx] = dx;
                        indev->mov_avg_idx = (indev->mov_avg_idx + 1) & 0x03;
                        ll_obj_scroll_by(scroller, -dx, 0);
                    }
                }
                indev->start_x = indev->hal_indev.x;    
                indev->start_y = indev->hal_indev.y;
            }else{
                ll_event_send(indev->press_obj, LL_EVENT_PRESSING,indev);
            }
        }
   }else{//松开对象
        if(indev->press_obj != NULL) {
            ll_obj_clear_state(indev->press_obj, LL_STATE_PRESSED);
            ll_event_send(indev->press_obj, LL_EVENT_RELEASED,indev);
            if(!indev->scrolling)//点击事件
            {
                ll_event_send(indev->press_obj, LL_EVENT_CLICKED,indev);
            }else{//滚动事件
                ll_obj_t *scroller = find_scrollable(indev->press_obj);
                if(scroller != NULL) {
                    int16_t avg = 0;
                    for(int i = 0; i < 4; i++) avg += indev->mov_avg_buf[i];
                    avg = avg >> 2;
                    int16_t continer_h = scroller->coords.end_y - scroller->coords.start_y + 1;
                    int16_t continer_w = scroller->coords.end_x - scroller->coords.start_x + 1;
                    int16_t max_y = ll_obj_get_content_height(scroller) - continer_h;
                    int16_t max_x = ll_obj_get_content_width(scroller) - continer_w;
                    if(max_y < 0 ) max_y = 0;
                    if(max_x < 0 ) max_x = 0;
                    if(indev->scroll_dir == 1)
                    {
                        if(scroller->scroll.y < 0 || scroller->scroll.y > max_y)
                        {
                            int16_t target = scroller->scroll.y < 0 ? 0 : max_y;
                            indev->bounce_anim_y = ll_anim_create(scroller->scroll.y, target, REBOUND_DURATIONS_MS, LL_EASING_EASE_OUT, bounce_cb_y, scroller);
                        }else if(avg != 0){
                            int16_t target = scroller->scroll.y - avg * (INERTIA_FACTOR >> 8);
                            indev->inertia_anim = ll_anim_create(scroller->scroll.y, target, INERTIA_DURATIONS_MS, LL_EASING_EASE_OUT, inertia_cb_y, scroller);
                            indev->inertia_scroller = scroller;
                            ll_anim_set_end_cb(indev->inertia_anim, inertia_end_cb_y, indev);
                        }
                    }else if(indev->scroll_dir == 2){
                        if(scroller->scroll.x < 0 || scroller->scroll.x > max_x)
                        {
                         int16_t target = scroller->scroll.x < 0 ? 0 : max_x;
                            indev->bounce_anim_x = ll_anim_create(scroller->scroll.x, target, REBOUND_DURATIONS_MS, LL_EASING_EASE_OUT, bounce_cb_x, scroller);
                        }else if(avg != 0){
                            int16_t target = scroller->scroll.x - avg * (INERTIA_FACTOR >> 8);
                            indev->inertia_anim = ll_anim_create(scroller->scroll.x, target, INERTIA_DURATIONS_MS, LL_EASING_EASE_OUT, inertia_cb_x, scroller);
                            indev->inertia_scroller = scroller;
                            ll_anim_set_end_cb(indev->inertia_anim, inertia_end_cb_x, indev);
                        }
                    }
                }
            }
            indev->press_obj = NULL;
            indev->scrolling = 0;
        }
   }
}




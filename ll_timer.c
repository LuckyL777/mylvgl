#include "ll_timer.h"
#include "ll_ll.h"
#include "ll_mem.h"
#include <time.h>

static ll_ll_node_t *head = NULL;

ll_timer_t * ll_timer_create(uint32_t period_ms, bool repeat, ll_timer_cb_t cb, void *user_data)
{
    ll_timer_t *timer = ll_alloc(sizeof(ll_timer_t));
    if(timer == NULL){
        return NULL;
    }
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint32_t now_ms = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    timer->period_ms = period_ms;
    timer->last_tick_ms = now_ms;
    timer->repeat = repeat;
    timer->cb = cb;
    timer->user_data = user_data;
    ll_ll_insert_tail(&head,&timer->node);
    return timer;
}

void ll_timer_del(ll_timer_t *timer)
{
    if(head == NULL || timer == NULL){
        return;
    }
    ll_ll_remove(&head,&timer->node);
    ll_free(timer);
}

void ll_timer_handle()
{
    if(head == NULL){
        return;
    }  
    ll_ll_node_t *node = head;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint32_t now_ms = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    while(node != NULL)
    {
        ll_timer_t *timer = ll_ll_entry(node, ll_timer_t, node);
        ll_ll_node_t *next_node = node->next;
        if(now_ms - timer->last_tick_ms >= timer->period_ms){
            timer->last_tick_ms = now_ms;
            timer->cb(timer, timer->user_data);
            if(!timer->repeat){
                ll_timer_del(timer);
            }
        }
        node = next_node;
    }
}


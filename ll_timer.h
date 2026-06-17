#ifndef LL_TIMER_H
#define LL_TIMER_H

#include "ll_ll.h"
#include <stdint.h>
#include <stdbool.h>

struct ll_timer;
typedef void (*ll_timer_cb_t)(struct ll_timer *timer, void *user_data);

typedef struct ll_timer
{
    ll_ll_node_t node;
    uint32_t period_ms;
    uint32_t last_tick_ms;
    bool repeat;
    ll_timer_cb_t cb;
    void *user_data;

}ll_timer_t;

ll_timer_t * ll_timer_create(uint32_t period_ms, bool repeat, ll_timer_cb_t cb, void *user_data);
void ll_timer_del(ll_timer_t *timer);
void ll_timer_handle();

#endif
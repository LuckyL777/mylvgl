#ifndef LL_ANIM_H
#define LL_ANIM_H

#include "ll_ll.h"
#include <stdint.h>

struct ll_anim;
typedef void (*ll_anim_cb_t)(struct ll_anim *anim, void *user_data);

typedef struct ll_anim{
    ll_ll_node_t node;
    int32_t start_val;
    int32_t end_val;
    int32_t previous_val_x;
    int32_t current_val_x;
    uint32_t duration_ms;
    uint32_t elapsed_ms;
    ll_anim_cb_t cb;
    void *user_data;
} ll_anim_t;

ll_anim_t * ll_anim_create(int32_t start_val, int32_t end_val, uint32_t duration_ms, ll_anim_cb_t cb, void *user_data);
void ll_anim_del(ll_anim_t *anim);
void ll_anim_handle();

#endif

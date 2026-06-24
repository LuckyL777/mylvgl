#ifndef LL_ANIM_H
#define LL_ANIM_H

#include "ll_ll.h"
#include <stdint.h>

#define REBOUND_DURATIONS_MS 300


struct ll_anim;
typedef void (*ll_anim_cb_t)(struct ll_anim *anim, void *user_data);

typedef enum {
      LL_EASING_LINEAR = 0,
      LL_EASING_EASE_IN,      // 加速（t²）
      LL_EASING_EASE_OUT,     // 减速（1-(1-t)²）
      LL_EASING_EASE_IN_OUT   // 先加速后减速
  } ll_easing_t;

typedef struct ll_anim{
    ll_ll_node_t node;
    int32_t start_val;
    int32_t end_val;
    int32_t previous_val;
    int32_t current_val;
    uint32_t duration_ms;
    uint32_t elapsed_ms;
    ll_anim_cb_t cb;
    ll_easing_t easing;
    void *user_data;
    ll_anim_cb_t end_cb;
    void *end_user_data;
} ll_anim_t;
  

ll_anim_t * ll_anim_create(int32_t start_val, int32_t end_val, uint32_t duration_ms, ll_easing_t easing, ll_anim_cb_t cb, void *user_data);
void ll_anim_del(ll_anim_t *anim);
void ll_anim_handle();
void ll_anim_set_end_cb(ll_anim_t *anim, ll_anim_cb_t end_cb, void *end_user_data);

#endif

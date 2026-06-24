#include "ll_anim.h"
#include "ll_ll.h"
#include "ll_mem.h"
#include <time.h>

static ll_ll_node_t *head = NULL;


static uint32_t apply_easing(uint32_t t, ll_easing_t easing) {
    switch(easing) {
        case LL_EASING_EASE_IN:    return (t * t) / 1024;
        case LL_EASING_EASE_OUT:   return t * (2048 - t) / 1024;
        case LL_EASING_EASE_IN_OUT:
            // 修正分段跳跃问题：前半段映射到 [0, 512]，后半段对称
            if (t < 512)
                return (t * t) / 512;
            else
                return 1024 - ((1024 - t) * (1024 - t)) / 512;
        default: return t;
    }
}

ll_anim_t * ll_anim_create(int32_t start_val, int32_t end_val, uint32_t duration_ms, ll_easing_t easing, ll_anim_cb_t cb, void *user_data)
{
    ll_anim_t *anim = ll_alloc(sizeof(ll_anim_t));
    if(anim == NULL){
        return NULL;
    }
    anim->start_val = start_val;
    anim->end_val = end_val;
    anim->previous_val = start_val;
    anim->current_val = start_val;
    anim->duration_ms = duration_ms;
    anim->elapsed_ms = 0;
    anim->easing = easing;
    anim->cb = cb;
    anim->user_data = user_data;
    anim->end_cb = NULL;
    anim->end_user_data = NULL;
    ll_ll_insert_tail(&head,&anim->node);
    return anim;
}

void ll_anim_del(ll_anim_t *anim)
{
    if(head == NULL || anim == NULL){
        return;
    }
    ll_ll_remove(&head,&anim->node);
    ll_free(anim);
}

void ll_anim_set_end_cb(ll_anim_t *anim, ll_anim_cb_t end_cb, void *end_user_data)
{
    if(anim == NULL){
        return;
    }
    anim->end_cb = end_cb;
    anim->end_user_data = end_user_data;
}


void ll_anim_handle()
{
    static uint32_t last_handle_ms= 0;
    ll_ll_node_t *node = head;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint32_t now_ms = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    if(head == NULL){
        last_handle_ms = now_ms;
        return;
    }  
    if(last_handle_ms== 0){
        last_handle_ms = now_ms;
        return;
    }
    uint32_t dt = now_ms - last_handle_ms;
    last_handle_ms = now_ms;

    while(node != NULL)
    {
        ll_anim_t *anim = ll_ll_entry(node, ll_anim_t, node);
        ll_ll_node_t *next_node = node->next;
        if(anim->elapsed_ms <= anim->duration_ms){
            anim->elapsed_ms += dt;
            anim->previous_val = anim->current_val;
            uint32_t t = anim->elapsed_ms * 1024 / anim->duration_ms;
            if(t > 1024) t = 1024;           // clamp t，不 clamp elapsed_ms
            t = apply_easing(t, anim->easing);
            anim->current_val = anim->start_val + ((anim->end_val - anim->start_val) * t >> 10);
            anim->cb(anim, anim->user_data);
        }else{
            anim->current_val = anim->end_val;
            anim->cb(anim, anim->user_data);
            if(anim->end_cb != NULL) anim->end_cb(anim, anim->end_user_data);
            ll_anim_del(anim);
        }
        node = next_node;
    }
}

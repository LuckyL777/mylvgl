#include "ll_anim.h"
#include "ll_ll.h"
#include "ll_mem.h"
#include <time.h>

static ll_ll_node_t *head = NULL;

ll_anim_t * ll_anim_create(int32_t start_val, int32_t end_val, uint32_t duration_ms, ll_anim_cb_t cb, void *user_data)
{
    ll_anim_t *anim = ll_alloc(sizeof(ll_anim_t));
    if(anim == NULL){
        return NULL;
    }
    anim->start_val = start_val;
    anim->end_val = end_val;
    anim->previous_val_x = start_val;
    anim->current_val_x = start_val;
    anim->duration_ms = duration_ms;
    anim->elapsed_ms = 0;
    anim->cb = cb;
    anim->user_data = user_data;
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

void ll_anim_handle()
{
    if(head == NULL){
        return;
    }  
    static uint32_t last_handle_ms= 0;
    ll_ll_node_t *node = head;
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    uint32_t now_ms = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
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
            anim->previous_val_x = anim->current_val_x;
            anim->current_val_x = anim->start_val + (anim->end_val - anim->start_val) * anim->elapsed_ms / anim->duration_ms;
            anim->cb(anim, anim->user_data);
        }else{
            anim->current_val_x = anim->end_val;
            anim->cb(anim, anim->user_data);
            ll_anim_del(anim);
        }
        node = next_node;
    }
}

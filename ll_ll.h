#ifndef LL_LL_H
#define LL_LL_H

#include <stddef.h>

#define ll_ll_entry(ptr, type, member) ({\
    const typeof(((type *)0)->member) *__mptr = (ptr);   \
    (type *)((char *)__mptr - offsetof(type, member));   \
})

typedef struct ll_ll_node
{
    struct ll_ll_node *next;
}ll_ll_node_t;

static inline void ll_ll_init(ll_ll_node_t *node)
{
    node->next = NULL;
}

static inline void ll_ll_insert_tail(ll_ll_node_t **head, ll_ll_node_t *node)
{
    ll_ll_init(node);
    if (*head == NULL)
    {
        *head = node;
        return;
    }
    ll_ll_node_t *tail = *head; 
    while(tail->next != NULL)
        tail = tail->next;
    tail->next = node;
}

static inline void ll_ll_remove(ll_ll_node_t **head, ll_ll_node_t *node)
{
    if (*head == NULL)
        return;
    if (*head == node)
    {
        *head = node->next;
        return;
    }

    ll_ll_node_t *prev = *head;
    while(prev->next != node && prev->next != NULL)
        prev = prev->next;
    if ( prev->next == node)
        prev->next = node->next;
}

typedef void (*ll_ll_cb_t)(ll_ll_node_t *node, void *user_data);

static inline void ll_ll_foreach(ll_ll_node_t *head, ll_ll_cb_t cb, void *user_data)
{
    while(head != NULL)
    {
        cb(head, user_data);
        head = head->next;
    }
}


#endif
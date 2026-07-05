#include "ll_style.h"
#include "ll_mem.h"
#include <string.h>
#include <stdlib.h>


void ll_style_init(ll_style_t *style)
{
    memset(style, 0, sizeof(ll_style_t));
}

void ll_style_set_prop(ll_style_t *style, ll_style_prop_t prop, ll_style_value_t value)
{
    if(style == NULL || prop >= LL_STYLE_PROP_COUNT || style->prop_cnt >= LL_STYLE_PROP_COUNT) return;
    ll_style_value_t *values = NULL;
    uint16_t *props = NULL;
    if(style->prop_cnt == 0)
    {
        style->prop1 = prop;
        style->v_p.value1= value;
        style->prop_cnt++;
        style->has_group = 1 << (prop >> 4);
    }else if(style->prop_cnt == 1)
    {
        if(style->prop1 == prop){
            style->v_p.value1 = value;
        }
        else{
            ll_style_value_t old_value = style->v_p.value1;
            style->v_p.values_and_props = malloc(2 * sizeof(ll_style_value_t) + 2 * sizeof(uint16_t));
            values = (ll_style_value_t *)style->v_p.values_and_props;
            props = (uint16_t *)(values + 2);
            values[0] = old_value;
            props[0] = style->prop1;
            values[1] = value;
            props[1] = prop;
            style->prop_cnt++;
            style->has_group |= (1 << (prop >> 4));
        }
    }else if(style->prop_cnt > 1){
        values = (ll_style_value_t *)style->v_p.values_and_props;
        props = (uint16_t *)(values + style->prop_cnt);
        for(int i = 0; i < style->prop_cnt; i++){
            if(props[i] == prop){
                values[i] = value;
                style->has_group |= (1 << (prop >> 4));
                return;
            }
        }
        int new_cnt = style->prop_cnt + 1;
        if(new_cnt > LL_STYLE_PROP_COUNT) return;
        // 先用旧布局读出所有旧 props
        uint16_t old_props[LL_STYLE_PROP_COUNT];
        for(int i = 0; i < style->prop_cnt; i++) old_props[i] = props[i];
        style->v_p.values_and_props = realloc(style->v_p.values_and_props, new_cnt * sizeof(ll_style_value_t) + new_cnt * sizeof(uint16_t));
        values = (ll_style_value_t *)style->v_p.values_and_props;
        props = (uint16_t *)(values + new_cnt);
        // 搬回旧 props 到新位置
        for(int i = 0; i < style->prop_cnt; i++) props[i] = old_props[i];
        values[style->prop_cnt] = value;
        props[style->prop_cnt] = prop;
        style->prop_cnt++;
        style->has_group |= (1 << (prop >> 4));
        return;

    }
}

ll_style_res_t ll_style_get_prop(const ll_style_t *style, ll_style_prop_t prop, ll_style_value_t *value)
{
    if(style == NULL || prop >= LL_STYLE_PROP_COUNT || style->prop_cnt == 0) return LL_STYLE_RES_NOT_FOUND;
    
    if(style->prop_cnt == 1){
        if(style->prop1 == prop){
            *value = style->v_p.value1;
            return LL_STYLE_RES_FOUND;
        }
        return LL_STYLE_RES_NOT_FOUND;
    }

    ll_style_value_t *values = NULL;
    uint16_t *props = NULL;
    values = (ll_style_value_t *)style->v_p.values_and_props;
    props = (uint16_t *)(values + style->prop_cnt); 
    for(int i = 0; i < style->prop_cnt; i++)
    {
        if(props[i] == prop){
            *value = values[i];
            return LL_STYLE_RES_FOUND;
        }
    }
    return LL_STYLE_RES_NOT_FOUND;
}

bool ll_style_remove_prop(ll_style_t *style, ll_style_prop_t prop)
{
    if(style == NULL || prop >= LL_STYLE_PROP_COUNT || style->prop_cnt == 0) return false;
    
    if(style->prop_cnt == 1){
        if(style->prop1 == prop){
            style->prop_cnt = 0;
            style->has_group = 0;
            return true;
        }
        return false;
    }

    ll_style_value_t *values = NULL;
    uint16_t *props = NULL;
    values = (ll_style_value_t *)style->v_p.values_and_props;
    props = (uint16_t *)(values + style->prop_cnt);
    for(int i = 0; i < style->prop_cnt; i++)
    {
        if(props[i] == prop){
            int last = style->prop_cnt - 1;
            if(i != last){
                values[i] = values[last];
                props[i] = props[last];
            }
            style->prop_cnt--;

            if(style->prop_cnt == 1)
            {
                style->prop1 = props[0];
                style->v_p.value1 = values[0];
                style->prop_cnt = 1;
                ll_free(style->v_p.values_and_props);
                return true;
            }

            style->has_group = 0;
            if(style->prop_cnt == 1){
                style->has_group = 1 << (style->prop1 >> 4);
            }
            else{
                for(int j = 0; j < style->prop_cnt; j++){
                    style->has_group |= (1 << (props[j] >> 4));
                }
            }
            return true;
        }
    }
    return false;
}











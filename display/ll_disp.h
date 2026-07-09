#ifndef LL_DISP_H                                                        
#define LL_DISP_H                                                        

#include "ll_area.h"  
#include "ll_obj.h"
#include <linux/fb.h>                                                    
#include <stdint.h>                                                                                                         
#include <sys/ioctl.h>    
#include <string.h>    

                                                                                
#ifndef LL_BUF_MODE                                                      
#define LL_BUF_MODE 2    // 默认双缓冲                                   
#endif   

#define LL_INV_BUF_SIZE 8
#define LL_BPP_BYTES 4

typedef struct ll_disp{
    uint8_t *fb_base;
    uint8_t *draw_buf;
    int fb_fd;
    uint32_t line_bytes;
    uint32_t front_buf;
    uint32_t draw_buf_idx;

    struct fb_var_screeninfo vinfo;
    uint16_t xres;
    uint16_t yres;

    ll_area_t inv_areas[LL_INV_BUF_SIZE];
    uint8_t inv_area_joined[LL_INV_BUF_SIZE];
    uint16_t inv_p;

    ll_obj_t *act_scr;
    ll_obj_t *layer_top;
    ll_obj_t *layer_sys;
} ll_disp_t;

// 初始化: 打开 fb0，mmap，设 yres_virtual                               
int ll_disp_init(ll_disp_t *disp);                                       
                                                                             
// PAN 翻页（内部用）                                                    
void ll_disp_swap(ll_disp_t *disp);                                      
                                                                         
// flush: 把 RAM draw buffer 的脏区像素搬到 fb draw buffer               
// area: 脏区矩形                                                        
// src:  RAM draw buffer 的起始地址                                      
void ll_disp_flush_area(ll_disp_t *disp,                                 
                         const ll_area_t *area,                          
                         const uint8_t *src);                               
                                                                         
// 全屏 flush（初始化后首次刷新用）                                      
void ll_disp_flush_full(ll_disp_t *disp,const uint8_t *src);     

static inline uint8_t *ll_disp_get_draw_buf(ll_disp_t *disp)
{
    return disp->fb_base + disp->line_bytes * disp->yres * disp->draw_buf_idx;
}

static inline void ll_disp_flush_inv(ll_disp_t *disp)
{
    for(uint16_t i = 0; i < disp->inv_p; i++)
    {
        if(disp->inv_area_joined[i]) continue;
        ll_disp_flush_area(disp, &disp->inv_areas[i], disp->draw_buf);
    }
}

void ll_disp_inv_area(ll_disp_t *disp,const ll_area_t *area);
void ll_disp_inv_join(ll_disp_t *disp);
ll_disp_t *ll_disp_get_global(void);
static inline void ll_disp_clear_inv(ll_disp_t *disp)
{
    disp->inv_p = 0;
    memset(disp->inv_areas,0,sizeof(disp->inv_areas));

}

// 脏区呈现：flush 脏区 + swap + 同步其他 buffer
void ll_disp_present(ll_disp_t *disp);

#endif
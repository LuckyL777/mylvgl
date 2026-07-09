#include "ll_disp.h"
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <linux/fb.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

static ll_disp_t *g_disp = NULL;

int ll_disp_init(ll_disp_t *disp)
{
    memset(disp, 0, sizeof(ll_disp_t));

    disp->fb_fd = open("/dev/fb0", O_RDWR | O_EXCL);                     
    if(disp->fb_fd < 0) { perror("open fb0"); return -1; }
               
    if(ioctl(disp->fb_fd, FBIOGET_VSCREENINFO, &disp->vinfo) < 0) {
        perror("FBIOGET_VSCREENINFO");
        return -1;
    }
    disp->xres = disp->vinfo.xres;
    disp->yres = disp->vinfo.yres;    

    disp->vinfo.yres_virtual = disp->yres * LL_BUF_MODE;
    if(ioctl(disp->fb_fd, FBIOPUT_VSCREENINFO, &disp->vinfo) < 0) {
        perror("FBIOPUT_VSCREENINFO");
    }
    ioctl(disp->fb_fd, FBIOGET_VSCREENINFO, &disp->vinfo);
                                                                               
    int frame_bytes = disp->xres * disp->yres * LL_BPP_BYTES;                  
    int total = LL_BUF_MODE * frame_bytes;
    
    disp->fb_base = mmap(NULL, total, PROT_READ|PROT_WRITE,
                                 MAP_SHARED, disp->fb_fd, 0);                   
    if(disp->fb_base == MAP_FAILED) { 
        perror("mmap"); 
        disp->fb_base = NULL;
        return -1; 
    }
    bzero(disp->fb_base, total);  

    disp->line_bytes = disp->xres * LL_BPP_BYTES;

    ll_obj_t *act_scr = ll_obj_create(&ll_obj_class, NULL);
    disp->act_scr = act_scr;
    disp->layer_top = ll_obj_create(&ll_obj_class, NULL);
    disp->layer_top->flags &= ~LL_OBJ_FLAG_CLICKABLE; 
    disp->layer_top->coords.end_x = disp->xres -1;
    disp->layer_top->coords.end_y = disp->yres -1;
    disp->layer_top->draw_cb = NULL;
    disp->layer_sys = ll_obj_create(&ll_obj_class, NULL);
    disp->layer_sys->flags &= ~LL_OBJ_FLAG_CLICKABLE; 
    disp->layer_sys->coords.end_x = disp->xres -1;  
    disp->layer_sys->coords.end_y = disp->yres -1;
    disp->layer_sys->draw_cb = NULL;

    #if LL_BUF_MODE == 1
    disp->draw_buf_idx = 0;
    #else
    disp->draw_buf_idx = 1;
    #endif

    g_disp = disp;
    return 0;
}

void ll_disp_flush_area(ll_disp_t *disp, const ll_area_t *area, const uint8_t *src)
{
    if(disp == NULL || area == NULL || src == NULL) return;
    int copy_w = (area->end_x - area->start_x + 1) * LL_BPP_BYTES;
    int offset_x = area->start_x * LL_BPP_BYTES;
    int offset_buf = disp->draw_buf_idx * disp->line_bytes * disp->yres;
    for(int y = area->start_y; y <= area->end_y; y++){
        int offset_y = y * disp->line_bytes;
        memcpy(disp->fb_base + offset_buf + offset_y + offset_x, src + offset_y + offset_x, copy_w);
    }
}


void ll_disp_flush_full(ll_disp_t *disp,const uint8_t *src)
{
    if(disp == NULL || src == NULL) return;

    int copy_bytes = disp->line_bytes * disp->yres;
    int offset_buf = disp->draw_buf_idx * disp->line_bytes * disp->yres;
    memcpy(disp->fb_base + offset_buf, src, copy_bytes);

}

void ll_disp_swap(ll_disp_t *disp)
{
    if(disp == NULL) return;
    #if LL_BUF_MODE == 1
    return;
    #elif LL_BUF_MODE == 2
    disp->vinfo.yoffset = disp->yres * disp->draw_buf_idx;
    ioctl(disp->fb_fd, FBIOPAN_DISPLAY, &disp->vinfo);
    int temp = disp->front_buf;
    disp->front_buf = disp->draw_buf_idx;
    disp->draw_buf_idx = temp;
    #elif LL_BUF_MODE == 3
    disp->vinfo.yoffset = disp->yres * disp->draw_buf_idx;
    ioctl(disp->fb_fd, FBIOPAN_DISPLAY, &disp->vinfo);
    int temp = disp->front_buf;
    disp->front_buf = disp->draw_buf_idx;
    disp->draw_buf_idx = (disp->draw_buf_idx + 1) % 3;
    #endif
}



void ll_disp_inv_join(ll_disp_t *disp)
{
    if(disp == NULL)return;
    for(int i = 0; i < disp->inv_p; i++)
    {
        disp->inv_area_joined[i] = 0;
    }
    for(int i = 0; i < disp->inv_p; i++)
    {
        if(disp->inv_area_joined[i]) continue;
        for(int j = i + 1; j < disp->inv_p; j++)
        {
            if(disp->inv_area_joined[j]) continue;
            if(ll_area_is_overlap(&disp->inv_areas[i], &disp->inv_areas[j]))
            {
                ll_area_join(&disp->inv_areas[i], &disp->inv_areas[i], &disp->inv_areas[j]);
                disp->inv_area_joined[j] = 1;
            }
        }
    }
    int write = 0;
    for (int i = 0; i < disp->inv_p; i++) {
       if (!disp->inv_area_joined[i]) {
           if (write != i) disp->inv_areas[write] = disp->inv_areas[i];
            write++;
        }
    }
    disp->inv_p = write;

}


ll_disp_t *ll_disp_get_global(void)
{
    return g_disp;
}

void ll_disp_inv_area(ll_disp_t *disp, const ll_area_t *area)
{
    if(disp == NULL || area == NULL){
        return;
    }
    ll_area_t front_area;
    ll_area_set(&front_area, 0, 0, disp->xres - 1, disp->yres - 1);
    if(ll_area_is_disjoint(&front_area, area))
    {
        return;
    }
    ll_area_intersect(&front_area, area, &front_area);
    for(uint16_t i = 0; i<disp->inv_p; i++)
    {
        if(ll_area_is_contain(&disp->inv_areas[i], &front_area))
        {
            return;
        }
    }
    
    if(disp->inv_p >= LL_INV_BUF_SIZE)
    {
        disp->inv_p = 1;
        ll_area_set(&disp->inv_areas[0], 0, 0, disp->xres - 1, disp->yres - 1);
        return;
    }
    ll_area_copy(&disp->inv_areas[disp->inv_p], &front_area);
    disp->inv_p++;
}

void ll_disp_present(ll_disp_t *disp)
{
    if(disp == NULL) return;

#if LL_BUF_MODE == 1
    // 单缓冲：直接写显示 buffer，不需要 swap
    ll_disp_flush_inv(disp);

#elif LL_BUF_MODE == 2
    // 双缓冲：flush → swap(1次VSYNC) → flush同步
    ll_disp_flush_inv(disp);
    ll_disp_swap(disp);
    ll_disp_flush_inv(disp);

#elif LL_BUF_MODE == 3
    // 三缓冲：flush → swap(1次VSYNC) → flush同步（第三个buffer下一帧自然追上）
    ll_disp_flush_inv(disp);
    ll_disp_swap(disp);
    ll_disp_flush_inv(disp);
    ll_disp_swap(disp);
    ll_disp_flush_inv(disp);
#endif
}

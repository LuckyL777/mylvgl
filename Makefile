CC = arm-linux-gcc
BUF ?= 2
CFLAGS = -O2 -g3 -DLL_BUF_MODE=$(BUF) \
         -Icore -Idraw -Idisplay -Iwidget -Iinput -Imisc
LDFLAGS = -static -lpthread -lrt

TARGET = test_mylvgl

SRCS = test/test_mylvgl.c \
       test/test_icon.c \
       test/test_qq.c \
       core/ll_obj.c \
       core/ll_style.c \
       draw/ll_draw_rect.c \
       draw/ll_draw_label.c \
       draw/ll_draw_img.c \
       draw/ll_mask_circle.c \
       display/ll_disp.c \
       display/ll_render.c \
       widget/ll_btn.c \
       widget/ll_label.c \
       widget/ll_img.c \
       widget/ll_checkbox.c \
       widget/ll_slider.c \
       widget/ll_switch.c \
       widget/ll_dropdown.c \
       input/ll_indev.c \
       input/ll_hal_indev.c \
       misc/ll_timer.c \
       misc/ll_anim.c \
       misc/ll_font.c \
       misc/ll_font_8x16_data.c \
       misc/ll_font_simsun_16.c \
       misc/ll_perf.c

OBJS = $(SRCS:%.c=build/%.o)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

build/%.o: %.c | build_dir
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

build_dir:
	@mkdir -p build

clean:
	rm -rf build $(TARGET)

.PHONY: clean build_dir

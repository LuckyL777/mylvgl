CC = arm-linux-gcc
BUF ?= 2
CFLAGS = -O0 -g3 -DLL_BUF_MODE=$(BUF)
LDFLAGS = -lpthread -lrt

TARGET = test_mylvgl

SRCS = test_mylvgl.c \
       ll_obj.c \
       ll_label.c \
       ll_btn.c \
       ll_render.c \
       ll_draw_rect.c \
       ll_draw_label.c \
       ll_font_8x16_data.c \
       ll_disp.c \
       ll_hal_indev.c \
       ll_indev.c \
       ll_timer.c \
       ll_style.c \
       ll_anim.c \
       ll_mask_circle.c \
       ll_draw_img.c \
       ll_img.c \
       test_icon.c \
       ll_checkbox.c \
       ll_switch.c \
       ll_slider.c


OBJS = $(SRCS:%.c=build/%.o)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

build/%.o: %.c | build_dir
	$(CC) $(CFLAGS) -c -o $@ $<

build_dir:
	@mkdir -p build

clean:
	rm -rf build $(TARGET)

.PHONY: clean build_dir

# 项目1: 触摸屏图片浏览器
# 用 make CC=gcc 在 x86 环境做语法检查
# 用 make 默认使用 ARM 交叉编译

CC      ?= arm-linux-gnueabihf-gcc
CFLAGS   = -Wall -Wextra -O2
TARGET   = demo
OBJS     = main.o bmp.o imglist.o display.o touch.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

bmp.o:     bmp.c bmp.h
imglist.o: imglist.c imglist.h
display.o: display.c display.h
touch.o:   touch.c touch.h
main.o:    main.c bmp.h imglist.h display.h touch.h

clean:
	rm -f $(OBJS) $(TARGET)

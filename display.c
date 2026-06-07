#include "display.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

struct display {
    int           fb_fd;          // 帧缓冲文件描述符
    unsigned int *fb_mem;         // 帧缓冲映射地址
    unsigned int *back_buffer;    // 后台缓冲区
    int           screen_pixels;  // 总像素数
    long          screen_bytes;   // 总字节数
};

display_t* display_open(const char *dev_path)
{
    display_t *dpy = (display_t *)malloc(sizeof(display_t));
    if (!dpy) {
        perror("malloc display");
        return NULL;
    }
    memset(dpy, 0, sizeof(*dpy));

    dpy->screen_pixels = LCD_WIDTH * LCD_HEIGHT;
    dpy->screen_bytes  = (long)dpy->screen_pixels * PIXEL_SIZE;

    // 打开帧缓冲设备
    dpy->fb_fd = open(dev_path, O_RDWR);
    if (dpy->fb_fd < 0) {
        perror("open framebuffer");
        free(dpy);
        return NULL;
    }

    // 映射显存
    dpy->fb_mem = (unsigned int *)mmap(NULL, dpy->screen_bytes,
                                        PROT_READ | PROT_WRITE,
                                        MAP_SHARED, dpy->fb_fd, 0);
    if (dpy->fb_mem == MAP_FAILED) {
        perror("mmap framebuffer");
        close(dpy->fb_fd);
        free(dpy);
        return NULL;
    }

    // 分配后台缓冲区
    dpy->back_buffer = (unsigned int *)malloc(dpy->screen_bytes);
    if (!dpy->back_buffer) {
        perror("malloc back_buffer");
        munmap(dpy->fb_mem, dpy->screen_bytes);
        close(dpy->fb_fd);
        free(dpy);
        return NULL;
    }

    // 初始化黑屏
    memset(dpy->back_buffer, 0, dpy->screen_bytes);
    memcpy(dpy->fb_mem, dpy->back_buffer, dpy->screen_bytes);

    printf("Display initialized. %dx%d, %ld bytes.\n",
           LCD_WIDTH, LCD_HEIGHT, dpy->screen_bytes);
    return dpy;
}

void display_close(display_t *dpy)
{
    if (!dpy) return;

    if (dpy->back_buffer) free(dpy->back_buffer);
    if (dpy->fb_mem)     munmap(dpy->fb_mem, dpy->screen_bytes);
    if (dpy->fb_fd >= 0) close(dpy->fb_fd);

    free(dpy);
}

void display_clear(display_t *dpy)
{
    if (dpy && dpy->back_buffer) {
        memset(dpy->back_buffer, 0, dpy->screen_bytes);
    }
}

void display_flip(display_t *dpy)
{
    if (dpy && dpy->fb_mem && dpy->back_buffer) {
        memcpy(dpy->fb_mem, dpy->back_buffer, dpy->screen_bytes);
    }
}

unsigned int* display_get_back_buffer(display_t *dpy)
{
    return dpy ? dpy->back_buffer : NULL;
}

int display_get_pixel_count(display_t *dpy)
{
    return dpy ? dpy->screen_pixels : 0;
}

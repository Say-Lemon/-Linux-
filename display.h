#ifndef DISPLAY_H
#define DISPLAY_H

#define LCD_WIDTH   800
#define LCD_HEIGHT  480
#define PIXEL_SIZE  4   // ARGB8888

typedef struct display display_t;

/**
 * @brief 打开帧缓冲设备，映射显存，分配双缓冲
 * @param dev_path 帧缓冲设备路径 (如 "/dev/fb0")
 * @return display 句柄，失败返回 NULL
 */
display_t* display_open(const char *dev_path);

/**
 * @brief 关闭帧缓冲，释放所有资源
 * @param dpy display 句柄
 */
void display_close(display_t *dpy);

/**
 * @brief 将后台缓冲区清零 (黑色)
 * @param dpy display 句柄
 */
void display_clear(display_t *dpy);

/**
 * @brief 将后台缓冲区刷新到屏幕 (Flip)
 * @param dpy display 句柄
 */
void display_flip(display_t *dpy);

/**
 * @brief 获取后台缓冲区指针 (用于渲染)
 * @param dpy display 句柄
 * @return 后台缓冲区首地址
 */
unsigned int* display_get_back_buffer(display_t *dpy);

/**
 * @brief 获取屏幕总像素数
 * @param dpy display 句柄
 * @return 像素数 (width * height)
 */
int display_get_pixel_count(display_t *dpy);

#endif

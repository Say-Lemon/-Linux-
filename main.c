/**
 * 项目1：基于触摸屏的图片浏览器（支持手势滑动切换与双缓冲动画）
 *
 * 模块化重构版本：
 *   bmp.c     - BMP 文件解析与渲染
 *   imglist.c - 图片链表管理
 *   display.c - 帧缓冲与双缓冲管理
 *   touch.c   - 触摸事件读取与手势识别
 *   main.c    - 主入口（初始化、事件循环、清理）
 */

#include <stdio.h>
#include <unistd.h>

#include "bmp.h"
#include "imglist.h"
#include "display.h"
#include "touch.h"

static void show_image_by_index(display_t *dpy, const img_node_t *head,
                                 int index, int total)
{
    if (total <= 0 || !head) return;

    const char *path = imglist_get_path(head, index);
    const char *name = imglist_get_name(head, index);
    if (!path) return;

    printf("Rendering [%d/%d]: %s\n", index + 1, total, name);

    unsigned int *back_buf = display_get_back_buffer(dpy);
    if (bmp_render_to_buffer(path, back_buf,
                              LCD_WIDTH, LCD_HEIGHT, PIXEL_SIZE) != 0) {
        fprintf(stderr, "Render failed: %s\n", path);
        return;
    }

    display_flip(dpy);
}

int main(void)
{
    // 1. 初始化显示
    display_t *dpy = display_open("/dev/fb0");
    if (!dpy) {
        fprintf(stderr, "Failed to initialize display\n");
        return -1;
    }

    // 2. 扫描图片
    img_node_t *img_list = NULL;
    int img_count = scan_bmp_dir(&img_list, "./images");
    if (img_count <= 0) {
        fprintf(stderr, "No BMP files found\n");
    }

    // 3. 显示第一张图片
    int current_index = 0;
    if (img_count > 0) {
        show_image_by_index(dpy, img_list, current_index, img_count);
    }

    // 4. 打开触摸设备
    int ts_fd = touch_open("/dev/input/event0");
    if (ts_fd < 0) {
        fprintf(stderr, "Touch device not available, exiting\n");
        display_close(dpy);
        imglist_free(img_list);
        return -1;
    }

    printf("Touch Control Started.\n");
    printf("Swipe Left/Right or Tap Left/Right to switch.\n");

    // 5. 主事件循环
    while (1) {
        touch_action_t action = touch_read_action(ts_fd, LCD_WIDTH);

        if (action == TOUCH_NONE || img_count <= 0) continue;

        int next_index = current_index;

        switch (action) {
        case TOUCH_TAP_LEFT:
        case TOUCH_SWIPE_RIGHT:
            printf("Action: Prev\n");
            next_index--;
            if (next_index < 0) next_index = img_count - 1;
            break;

        case TOUCH_TAP_RIGHT:
        case TOUCH_SWIPE_LEFT:
            printf("Action: Next\n");
            next_index++;
            if (next_index >= img_count) next_index = 0;
            break;

        default:
            break;
        }

        if (next_index != current_index) {
            current_index = next_index;
            show_image_by_index(dpy, img_list, current_index, img_count);
            usleep(100000);  // 防抖
        }
    }

    // 6. 清理 (理论上不会执行到，但保留完整性)
    touch_close(ts_fd);
    display_close(dpy);
    imglist_free(img_list);

    printf("Program exited cleanly.\n");
    return 0;
}

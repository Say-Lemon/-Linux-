#include "touch.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/time.h>
#include <linux/input.h>

#define ABS(x) ((x) < 0 ? -(x) : (x))

int touch_open(const char *dev_path)
{
    int fd = open(dev_path, O_RDONLY);
    if (fd < 0) {
        perror("open touch device");
    }
    return fd;
}

void touch_close(int fd)
{
    if (fd >= 0) close(fd);
}

touch_action_t touch_read_action(int fd, int screen_width)
{
    int down_x = 0;
    int current_x = 0;
    struct timeval down_time;
    bool is_pressed = false;

    while (1) {
        struct input_event ev;
        ssize_t ret = read(fd, &ev, sizeof(ev));
        if (ret != sizeof(ev)) {
            perror("read touch event");
            return TOUCH_NONE;
        }

        // 追踪当前坐标
        if (ev.type == EV_ABS && ev.code == ABS_X) {
            current_x = ev.value;
        }

        // 检测按下/抬起
        if (ev.type == EV_KEY && ev.code == BTN_TOUCH) {
            if (ev.value == 1) {
                // 按下
                is_pressed = true;
                down_x = current_x;
                down_time = ev.time;
            } else if (ev.value == 0 && is_pressed) {
                // 抬起 — 计算手势
                is_pressed = false;
                int up_x = current_x;
                struct timeval up_time = ev.time;

                long time_diff_ms = (up_time.tv_sec - down_time.tv_sec) * 1000
                                  + (up_time.tv_usec - down_time.tv_usec) / 1000;

                int delta_x = up_x - down_x;

                // 滑动判断：水平位移 > 80px 且 时长 < 500ms
                if (ABS(delta_x) > 80 && time_diff_ms < 500) {
                    if (delta_x > 0) {
                        return TOUCH_SWIPE_RIGHT;
                    } else {
                        return TOUCH_SWIPE_LEFT;
                    }
                }

                // 点击判断：以屏幕中线为界
                if (up_x < screen_width / 2) {
                    return TOUCH_TAP_LEFT;
                } else {
                    return TOUCH_TAP_RIGHT;
                }
            }
        }
    }
}

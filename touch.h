#ifndef TOUCH_H
#define TOUCH_H

typedef enum {
    TOUCH_NONE,
    TOUCH_TAP_LEFT,
    TOUCH_TAP_RIGHT,
    TOUCH_SWIPE_LEFT,
    TOUCH_SWIPE_RIGHT,
} touch_action_t;

/**
 * @brief 打开触摸设备
 * @param dev_path 设备路径 (如 "/dev/input/event0")
 * @return 文件描述符，失败返回 -1
 */
int touch_open(const char *dev_path);

/**
 * @brief 关闭触摸设备
 * @param fd 文件描述符
 */
void touch_close(int fd);

/**
 * @brief 阻塞读取一次完整的触摸手势
 * @param fd          触摸设备文件描述符
 * @param screen_width 屏幕宽度，用于判断点击左右半区
 * @return 识别到的触摸动作
 */
touch_action_t touch_read_action(int fd, int screen_width);

#endif

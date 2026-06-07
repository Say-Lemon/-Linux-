#ifndef BMP_H
#define BMP_H

/**
 * @brief 将24位 BMP 图片解析并渲染到指定的内存缓冲区
 * @param path        BMP 文件路径
 * @param target_buf  目标缓冲区指针 (每像素 pixel_bytes 字节)
 * @param buf_width   缓冲区宽度 (像素)
 * @param buf_height  缓冲区高度 (像素)
 * @param pixel_bytes 每像素字节数 (如 4 表示 ARGB8888)
 * @return 0 成功, -1 失败
 */
int bmp_render_to_buffer(const char *path, unsigned int *target_buf,
                          int buf_width, int buf_height, int pixel_bytes);

#endif

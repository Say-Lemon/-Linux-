#include "bmp.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

int bmp_render_to_buffer(const char *path, unsigned int *target_buf,
                          int buf_width, int buf_height, int pixel_bytes)
{
    if (!target_buf) return -1;

    FILE *bmp_fp = fopen(path, "rb");
    if (!bmp_fp) {
        perror("fopen bmp file");
        return -1;
    }

    unsigned char header[54];
    if (fread(header, 1, 54, bmp_fp) != 54) {
        fprintf(stderr, "Invalid BMP file\n");
        fclose(bmp_fp);
        return -1;
    }

    int width  = *(int *)&header[18];
    int height = *(int *)&header[22];
    int bit_count = *(short *)&header[28];

    if (bit_count != 24) {
        fprintf(stderr, "Only support 24-bit BMP\n");
        fclose(bmp_fp);
        return -1;
    }

    if (width > buf_width || height > buf_height) {
        fprintf(stderr, "Image too large: %dx%d (max %dx%d)\n",
                width, height, buf_width, buf_height);
        fclose(bmp_fp);
        return -1;
    }

    // 计算 BMP 行填充
    int line_bytes = width * 3;
    int padding = 0;
    if (line_bytes % 4 != 0) {
        padding = 4 - (line_bytes % 4);
    }

    unsigned char *line_buf = (unsigned char *)malloc(line_bytes + padding);
    if (!line_buf) {
        fclose(bmp_fp);
        return -1;
    }

    // 清空目标缓冲区背景为黑色
    long screen_bytes = (long)buf_width * buf_height * pixel_bytes;
    memset(target_buf, 0, screen_bytes);

    // 逐行读取并转换
    for (int y = 0; y < height; y++) {
        long offset = 54 + (long)(height - 1 - y) * (line_bytes + padding);

        fseek(bmp_fp, offset, SEEK_SET);
        if (fread(line_buf, 1, line_bytes + padding, bmp_fp) < (size_t)line_bytes) {
            break;
        }

        for (int x = 0; x < width; x++) {
            unsigned char b = line_buf[x * 3 + 0];
            unsigned char g = line_buf[x * 3 + 1];
            unsigned char r = line_buf[x * 3 + 2];

            // ARGB8888 (或任意 pixel_bytes 格式，高字节置 FF)
            unsigned int color = (0xFF << 24) | (r << 16) | (g << 8) | b;

            target_buf[y * buf_width + x] = color;
        }
    }

    free(line_buf);
    fclose(bmp_fp);
    return 0;
}

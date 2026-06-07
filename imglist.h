#ifndef IMGLIST_H
#define IMGLIST_H

#define MAX_PATH_LEN 256
#define MAX_NAME_LEN 64

typedef struct img_node {
    char path[MAX_PATH_LEN];
    char name[MAX_NAME_LEN];
    struct img_node *next;
} img_node_t;

/**
 * @brief 扫描目录下所有 BMP 文件，构建链表
 * @param head     输出参数，链表头指针的指针
 * @param dir_path 要扫描的目录路径
 * @return 找到的 BMP 文件数量，失败返回 -1
 */
int scan_bmp_dir(img_node_t **head, const char *dir_path);

/**
 * @brief 按索引获取图片路径
 * @param head  链表头指针
 * @param index 索引 (0-based)
 * @return 图片路径字符串，索引越界返回 NULL
 */
const char* imglist_get_path(const img_node_t *head, int index);

/**
 * @brief 按索引获取图片文件名
 * @param head  链表头指针
 * @param index 索引 (0-based)
 * @return 图片文件名字符串，索引越界返回 NULL
 */
const char* imglist_get_name(const img_node_t *head, int index);

/**
 * @brief 获取链表节点总数
 * @param head 链表头指针
 * @return 节点数量
 */
int imglist_count(const img_node_t *head);

/**
 * @brief 释放整条链表
 * @param head 链表头指针
 */
void imglist_free(img_node_t *head);

#endif

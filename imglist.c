#include "imglist.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>   // for strcasecmp
#include <dirent.h>

static int is_bmp_file(const char *filename)
{
    int len = strlen(filename);
    if (len < 5) return 0;
    const char *ext = filename + len - 4;
    return (strcasecmp(ext, ".bmp") == 0);
}

static void add_img_to_list(img_node_t **head, int *count,
                             const char *full_path, const char *filename)
{
    img_node_t *new_node = (img_node_t *)malloc(sizeof(img_node_t));
    if (!new_node) return;

    strncpy(new_node->path, full_path, MAX_PATH_LEN - 1);
    new_node->path[MAX_PATH_LEN - 1] = '\0';
    strncpy(new_node->name, filename, MAX_NAME_LEN - 1);
    new_node->name[MAX_NAME_LEN - 1] = '\0';
    new_node->next = NULL;

    if (*head == NULL) {
        *head = new_node;
    } else {
        img_node_t *curr = *head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = new_node;
    }
    (*count)++;
}

int scan_bmp_dir(img_node_t **head, const char *dir_path)
{
    DIR *dir = opendir(dir_path);
    if (dir == NULL) {
        perror("opendir");
        return -1;
    }

    struct dirent *entry;
    char full_path[MAX_PATH_LEN];
    int count = 0;

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        if (is_bmp_file(entry->d_name)) {
            snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
            add_img_to_list(head, &count, full_path, entry->d_name);
        }
    }
    closedir(dir);
    printf("Found %d BMP images.\n", count);
    return count;
}

const char* imglist_get_path(const img_node_t *head, int index)
{
    const img_node_t *curr = head;
    for (int i = 0; i < index && curr != NULL; i++) {
        curr = curr->next;
    }
    return curr ? curr->path : NULL;
}

const char* imglist_get_name(const img_node_t *head, int index)
{
    const img_node_t *curr = head;
    for (int i = 0; i < index && curr != NULL; i++) {
        curr = curr->next;
    }
    return curr ? curr->name : NULL;
}

int imglist_count(const img_node_t *head)
{
    int count = 0;
    const img_node_t *curr = head;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

void imglist_free(img_node_t *head)
{
    img_node_t *curr = head;
    while (curr != NULL) {
        img_node_t *next = curr->next;
        free(curr);
        curr = next;
    }
}

#ifndef __LINKED_LIST_H__
#define __LINKED_LIST_H__

#include <stdio.h>
#include <stdbool.h>

typedef enum {
    LINKED_LIST_OK = 0,
    LINKED_LIST_ERROR_NULL,
    LINKED_LIST_ERROR_MALLOC,
    LINKED_LIST_ERROR_EMPTY,
    LINKED_LIST_ITEM_NOT_FOUND,
} linked_list_status;

typedef int (*linked_list_func_compare)(const void* data, const void* key);
typedef int (*linked_list_func_predicate)(const void* data, const void* key);
typedef void (*linked_list_func_free)(void* data);
typedef void (*linked_list_func_callback)(void* data, void* ctx);

typedef struct ll* linked_list;

size_t linked_list_get_size(linked_list list);

linked_list_status linked_list_create(linked_list* list, linked_list_func_compare compare, linked_list_func_free free);
linked_list_status linked_list_push_front(linked_list list, void* data);
linked_list_status linked_list_push_back(linked_list list, void* data);
linked_list_status linked_list_pop_front(linked_list list, void** out_data);
linked_list_status linked_list_pop_back(linked_list list, void** out_data);
linked_list_status linked_list_remove(linked_list list, const void* key, void** out_data);
linked_list_status linked_list_remove_by(linked_list list, linked_list_func_predicate predicate, const void* key, void** out_data);
linked_list_status linked_list_find(linked_list list, const void* key, void** out_data);
linked_list_status linked_list_find_by(linked_list list, linked_list_func_predicate predicate, const void* key, void** out_data);
linked_list_status linked_list_foreach(linked_list list, linked_list_func_callback callback, void* ctx);
linked_list_status linked_list_free(linked_list* list);

#endif // __LINKED_LIST_H__

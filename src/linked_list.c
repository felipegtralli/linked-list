#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "linked_list.h"

struct node {
    void* data;
    struct node* prev;
    struct node* next;
};

struct ll {
    struct node* head;
    struct node* tail;
    size_t size;

    linked_list_func_compare default_compare;
    linked_list_func_free free;
};

static struct node* node_create(void* d) {
    struct node* n = (struct node*) malloc(sizeof(struct node));
    if(!n) {
        return NULL;
    }
    else {
        memset(n, 0, sizeof(struct node));
    }

    n->data = d;
    return n;
}

static struct node* node_find(struct node* n, int (*p)(const void* d, const void* k), const void* k) {
    while(n) {
        if(p(n->data, k) == 0) {
            return n;
        }

        n = n->next;
    }

    return NULL;
}

static void node_remove(struct ll* l, struct node* n) {
    if(l->size == 1) {
            l->head = NULL;
            l->tail = NULL;
        }
    else {
        if(n == l->head) {
            l->head = n->next;
            l->head->prev = NULL;
        }
        else if(n == l->tail) {
            l->tail = n->prev;
            l->tail->next = NULL;
        }
        else {
            n->next->prev = n->prev;
            n->prev->next = n->next;
        }
    }
}

size_t linked_list_get_size(linked_list list) {
    return list->size;
}

linked_list_status linked_list_create(linked_list* list, linked_list_func_compare compare, linked_list_func_free free) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !compare || !free) {
        status = LINKED_LIST_ERROR_NULL;
    }

    struct ll* l = NULL;
    if(status == LINKED_LIST_OK) {
        l = (struct ll*) malloc(sizeof(struct ll));
        if(!l) {
            status = LINKED_LIST_ERROR_MALLOC;
        }
        else {
            memset(l, 0, sizeof(struct ll));
        }
    }

    if(status == LINKED_LIST_OK) {
        l->default_compare = compare;
        l->free = free;
        *list = l;
    }

    return status;
}

linked_list_status linked_list_push_front(linked_list list, void* data) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !data) {
        status = LINKED_LIST_ERROR_NULL;
    }

    struct node* new_node = NULL;
    if(status == LINKED_LIST_OK) {
        new_node = node_create(data);
        if(!new_node) {
            status = LINKED_LIST_ERROR_MALLOC;
        }
    }
    
    if(status == LINKED_LIST_OK) {
        if(list->size == 0) {
            list->head = new_node;
            list->tail = new_node;
        }
        else {
            list->head->prev = new_node;
            new_node->next = list->head;

            list->head = new_node;
        }

        list->size++;
    }

    return status;
}

linked_list_status linked_list_push_back(linked_list list, void* data) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !data) {
        status = LINKED_LIST_ERROR_NULL;
    }

    struct node* new_node = NULL;
    if(status == LINKED_LIST_OK) {
        new_node = node_create(data);
        if(!new_node) {
            status = LINKED_LIST_ERROR_MALLOC;
        }
    }

    if(status == LINKED_LIST_OK) {
        if(list->size == 0) {
            list->head = new_node;
            list->tail = new_node;
        }
        else {
            list->tail->next = new_node;
            new_node->prev = list->tail;

            list->tail = new_node;
        }

        list->size++;
    }

    return status;
}

linked_list_status linked_list_pop_front(linked_list list, void** out_data) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !out_data) {
        status = LINKED_LIST_ERROR_NULL;
    }

    if(status == LINKED_LIST_OK) {
        if(list->size == 0) {
            status = LINKED_LIST_ERROR_EMPTY;
        }
    }

    if(status == LINKED_LIST_OK) {
        struct node* h = list->head;
        *out_data = h->data;

        if(list->size == 1) {
            list->head = NULL;
            list->tail = NULL;
        }
        else {
            list->head = h->next;
            list->head->prev = NULL;
        }
        
        list->free(h->data);
        free(h);
        list->size--;
    }

    return status;
}

linked_list_status linked_list_pop_back(linked_list list, void** out_data) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !out_data) {
        status = LINKED_LIST_ERROR_NULL;
    }

    if(status == LINKED_LIST_OK) {
        if(list->size == 0) {
            status = LINKED_LIST_ERROR_EMPTY;
        }
    }

    if(status == LINKED_LIST_OK) {
        struct node* t = list->tail;
        *out_data = t->data;

        if(list->size == 1) {
            list->head = NULL;
            list->tail = NULL;
        }
        else {
            list->tail = t->prev;
            list->tail->next = NULL;
        }
        
        list->free(t->data);
        free(t);
        list->size--;
    }

    return status;
}

linked_list_status linked_list_remove(linked_list list, const void* key, void** out_data) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !out_data) {
        status = LINKED_LIST_ERROR_NULL;
    }

    if(status == LINKED_LIST_OK) {
        if(list->size == 0) {
            status = LINKED_LIST_ERROR_EMPTY;
        }
    }

    *out_data = NULL;
    struct node* n = NULL;
    if(status == LINKED_LIST_OK) {
        n = node_find(list->head, list->default_compare, key);
        if(n) {
            *out_data = n->data;
        }
        else {
            status = LINKED_LIST_ITEM_NOT_FOUND;
        }
        
    }

    if(status == LINKED_LIST_OK) {
        node_remove(list, n);

        list->free(n->data);
        free(n);
        list->size--;
    }

    return status;
}

linked_list_status linked_list_remove_by(linked_list list, linked_list_func_predicate predicate, const void* key, void** out_data) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !out_data) {
        status = LINKED_LIST_ERROR_NULL;
    }

    if(status == LINKED_LIST_OK) {
        if(list->size == 0) {
            status = LINKED_LIST_ERROR_EMPTY;
        }
    }

    *out_data = NULL;
    struct node* n = NULL;
    if(status == LINKED_LIST_OK) {
        n = node_find(list->head, predicate, key);
        if(n) {
            *out_data = n->data;
        }
        else {
            status = LINKED_LIST_ITEM_NOT_FOUND;
        }
        
    }

    if(status == LINKED_LIST_OK) {
        node_remove(list, n);

        list->free(n->data);
        free(n);
        list->size--;
    }

    return status;
}

linked_list_status linked_list_find(linked_list list, const void* key, void** out_data) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !key || !out_data) {
        status = LINKED_LIST_ERROR_NULL;
    }

    if(status == LINKED_LIST_OK) {
        struct node* n = node_find(list->head, list->default_compare, key);

        if(n) {
            *out_data = n->data;
        }
        else {
            *out_data = NULL;
            status =  LINKED_LIST_ITEM_NOT_FOUND;
        }
    }

    return status;
}

linked_list_status linked_list_find_by(linked_list list, linked_list_func_predicate predicate, const void* key, void** out_data) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !key || !out_data) {
        status = LINKED_LIST_ERROR_NULL;
    }

    if(status == LINKED_LIST_OK) {
        struct node* n = node_find(list->head, predicate, key);

        if(n) {
            *out_data = n->data;
        }
        else {
            *out_data = NULL;
            status =  LINKED_LIST_ITEM_NOT_FOUND;
        }
    }

    return status;
}

linked_list_status linked_list_foreach(linked_list list, linked_list_func_callback callback, void* ctx) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !callback) {
        status = LINKED_LIST_ERROR_NULL;
    }

    if(status == LINKED_LIST_OK) {
        struct node* cur_node = list->head;
        while(cur_node) {
            callback(cur_node->data, ctx);

            cur_node = cur_node->next;
        }
    }

    return status;
}

linked_list_status linked_list_free(linked_list* list) {
    linked_list_status status = LINKED_LIST_OK;

    if(!list || !(*list)) {
        status = LINKED_LIST_ERROR_NULL;
    }

    if(status == LINKED_LIST_OK) {
        struct node* cur_node = (*list)->head;
        while(cur_node) {
            struct node* tmp_node = cur_node;
            
            if(cur_node->data) {
                (*list)->free(cur_node->data);
            }
            cur_node = cur_node->next;
            free(tmp_node);
        }

        free(*list);
        *list = NULL;
    }

    return status;
}

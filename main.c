#include <stdio.h>
#include <stdlib.h>
struct list_item
{
    int value;
    struct list_item* next;
};
typedef struct list_item list_item;

struct list
{
    struct list_item* head;
};
typedef struct list list;
static const int values[] = {2, 3, 4, 5, 6, 7, 8, 9, 10};
static const size_t len = sizeof(values) / sizeof(*values);
list node_new()
{
    struct list_item* item_head =
        malloc(sizeof(struct list_item));
    list l_head = {.head = item_head};
    item_head->value = values[0];
    for (size_t i = 1; i < len; i++)
    {
        struct list_item* item =
            malloc(sizeof(struct list_item));
        item->value = values[i];
        item_head->next = item;
        item_head = item_head->next;
    }
    struct list_item* item =
        malloc(sizeof(struct list_item));
    item_head->next = NULL;
    return l_head;
}
void node_debug(list* l)
{
    struct list_item* ptr = l->head;
    while (ptr)
    {
        printf("struct item {.value = %d , .next = %p }\n",
               ptr->value, ptr->next);
        ptr = ptr->next;
    }
}
// 假设存在 target节点
void node_remove(list* l, struct list_item* target)
{
    struct list_item** iter = &l->head;
    while (*iter != target)
    {
        iter = &(*iter)->next;
    }
    *iter = target->next;
    free(target);
}
// 假设value是唯一的
void node_remove_of_value(list* l, int value)
{
    struct list_item** iter = &l->head;
    while ((*iter)->value != value)
    {
        iter = &(*iter)->next;
    }
    struct list_item* tmp = *iter;
    *iter = (*iter)->next;
    free(tmp);
}
int main()
{
    list l = node_new();
    node_debug(&l);
    printf("--------------------------------------\n");
    node_remove_of_value(&l, 5);
    node_debug(&l);
    return 0;
}
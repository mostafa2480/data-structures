#ifndef LINKED_LIST_H
#define LINKED_LIST_H

typedef struct list_Node
{
	int value;
	struct list_Node *prev;
	struct list_Node *next;
} list_Node;

typedef struct
{
	list_Node *head;
	list_Node *tail;
} list_LinkedList;

list_LinkedList *list_create_list();
void list_clear_list(list_LinkedList *list);
void list_free_list(list_LinkedList **list);
int list_push_front(list_LinkedList *list, int value);
int list_push_back(list_LinkedList *list, int value);
int list_pop_front(list_LinkedList *list);
int list_pop_back(list_LinkedList *list);
int list_insert_before(list_LinkedList *list, list_Node *node, int value);
int list_insert_after(list_LinkedList *list, list_Node *node, int value);
int list_delete_node(list_LinkedList *list, list_Node *node);

#endif

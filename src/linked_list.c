#include <stdlib.h>
#include "linked_list.h"

list_LinkedList *list_create_list()
{
	list_LinkedList *list = malloc(sizeof(list_LinkedList));
	if (list == NULL) return NULL;

	list->head = NULL;
	list->tail = NULL;
	return list;
}

void list_clear_list(list_LinkedList *list)
{
	if (list == NULL) return;

	if (list->head == NULL) return;

	list_Node *temp;
	while (list->head != NULL)
	{
		temp = list->head;
		list->head = list->head->next;
		free(temp);
	}

	list->tail = NULL;
}

void list_free_list(list_LinkedList **list)
{
	if (list == NULL) return;
	list_clear_list(*list);
	free(*list);
	*list = NULL;
}

int list_push_front(list_LinkedList *list, int value)
{
	if (list == NULL) return 0;

	if (list->head == NULL)
	{
		list->head = malloc(sizeof(list_Node));
		if (list->head == NULL) return -1;

		list->tail = list->head;
		list->head->prev = NULL;
		list->head->next = NULL;
	}
	else
	{
		list->head->prev = malloc(sizeof(list_Node));
		if (list->head->prev == NULL) return -1;

		list->head->prev->prev = NULL;
		list->head->prev->next = list->head;
		list->head = list->head->prev;
	}
	list->head->value = value;

	return 1;
}

int list_push_back(list_LinkedList *list, int value)
{
	if (list == NULL) return 0;

	if (list->tail == NULL)
	{
		list->tail = malloc(sizeof(list_Node));
		if (list->tail == NULL) return -1;

		list->head = list->tail;
		list->tail->prev = NULL;
		list->tail->next = NULL;
	}
	else
	{
		list->tail->next = malloc(sizeof(list_Node));
		if (list->tail->next == NULL) return -1;

		list->tail->next->prev = list->tail;
		list->tail->next->next = NULL;
		list->tail = list->tail->next;
	}
	list->tail->value = value;

	return 1;
}

int list_pop_front(list_LinkedList *list)
{
	if (list == NULL) return -1;

	if (list->head == NULL) return 0;

	if (list->head == list->tail)
	{
		free(list->head);
		list->head = NULL;
		list->tail = NULL;
		return 1;
	}

	list->head = list->head->next;
	free(list->head->prev);
	list->head->prev = NULL;
	return 1;
}

int list_pop_back(list_LinkedList *list)
{
	if (list == NULL) return -1;

	if (list->tail == NULL) return 0;

	if (list->tail == list->head)
	{
		free(list->tail);
		list->head = NULL;
		list->tail = NULL;
		return 1;
	}

	list->tail = list->tail->prev;
	free(list->tail->next);
	list->tail->next = NULL;
	return 1;
}

int list_insert_before(list_LinkedList *list, list_Node *node, int value)
{
	if (list == NULL) return 0;

	if (list->head == NULL)
	{
		if (node != NULL) return 0;
		
		list->head = malloc(sizeof(list_Node));
		if (list->head == NULL) return -1;

		list->tail = list->head;
		list->head->prev = NULL;
		list->head->next = NULL;
		list->head->value = value;
		return 1;
	}

	if (node == NULL) return 0;

	list_Node *new_node = malloc(sizeof(list_Node));
	if (new_node == NULL) return -1;

	new_node->prev = node->prev;
	new_node->next = node;

	node->prev = new_node;
	if (new_node->prev != NULL) new_node->prev->next = new_node;
	else list->head = new_node;

	new_node->value = value;

	return 1;
}

int list_insert_after(list_LinkedList *list, list_Node *node, int value)
{
	if (list == NULL) return 0;

	if (list->head == NULL)
	{
		if (node != NULL) return 0;
		
		list->head = malloc(sizeof(list_Node));
		if (list->head == NULL) return -1;

		list->tail = list->head;
		list->head->prev = NULL;
		list->head->next = NULL;
		list->head->value = value;
		return 1;
	}

	if (node == NULL) return 0;

	list_Node *new_node = malloc(sizeof(list_Node));
	if (new_node == NULL) return -1;

	new_node->prev = node;
	new_node->next = node->next;

	node->next = new_node;
	if (new_node->next != NULL) new_node->next->prev = new_node;
	else list->tail = new_node;

	new_node->value = value;

	return 1;
}

int list_delete_node(list_LinkedList *list, list_Node *node)
{
	if (list == NULL) return -1;

	if (node == NULL) return 0;

	if (node == list->head)
	{
		if (node == list->tail)
		{
			free(list->head);
			list->head = NULL;
			list->tail = NULL;
			return 1;
		}

		list->head = list->head->next;
		free(list->head->prev);
		list->head->prev = NULL;
		return 1;
	}

	if (node == list->tail)
	{
		list->tail = list->tail->prev;
		free(list->tail->next);
		list->tail->next = NULL;
		return 1;
	}

	node->prev->next = node->next;
	node->next->prev = node->prev;
	free(node);
	return 1;
}

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "linked_list.h"

void test_list_create_list()
{
	list_LinkedList *list = list_create_list();
	assert(list != NULL);
	assert(list->head == NULL);
	assert(list->tail == NULL);
	free(list);
}

void test_list_clear_list()
{
	list_LinkedList *list = list_create_list();
	for (int i = 1; i <= 1000; i++) list_push_back(list, i);
	list_clear_list(list);
	assert(list != NULL);
	assert(list->head == NULL);
	assert(list->tail == NULL);
	free(list);
}

void test_list_free_list()
{
	list_LinkedList *list = list_create_list();
	for (int i = 1; i <= 1000; i++) list_push_back(list, i);
	list_free_list(&list);
	assert(list == NULL);
}

void test_list_push_front()
{
	list_LinkedList *list = list_create_list();
	list_push_front(list, 1);
	assert(list->head != NULL);
	assert(list->tail != NULL);
	assert(list->head == list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == NULL);
	assert(list->head->value == 1);
	list_push_front(list, 2);
	assert(list->head != NULL);
	assert(list->tail != NULL);
	assert(list->head != list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail);
	assert(list->tail->prev == list->head);
	assert(list->tail->next == NULL);
	assert(list->head->value == 2);
	assert(list->tail->value == 1);
	list_push_front(list, 3);
	assert(list->head != NULL);
	assert(list->tail != NULL);
	assert(list->head->prev == NULL);
	assert(list->head->next != NULL);
	assert(list->head->next == list->tail->prev);
	assert(list->head->next->prev == list->head);
	assert(list->head->next->next == list->tail);
	assert(list->tail->next == NULL);
	assert(list->head->value == 3);
	assert(list->head->next->value == 2);
	assert(list->tail->value == 1);
	list_clear_list(list);
	int total = 1000;
	for (int i = 1; i <= total; i++) list_push_front(list, i);
	list_Node *current = list->head;
	int expected_value = total;
	int count = 0;
	while(current != NULL)
	{
		assert(current->value == expected_value);
		if (current->next != NULL)
		{
			assert(current->next->prev == current);
			assert(current->next->value == expected_value - 1);
		}
		else assert(current == list->tail);
		if (current->prev != NULL) assert(current->prev->next == current);
		else assert(current == list->head);
		expected_value--;
		count++;
		current = current->next;
	}
	assert(count == total);
	list_free_list(&list);
}

void test_list_push_back()
{
	list_LinkedList *list = list_create_list();
	list_push_back(list, 1);
	assert(list->head != NULL);
	assert(list->tail != NULL);
	assert(list->head == list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == NULL);
	assert(list->head->value == 1);
	list_push_back(list, 2);
	assert(list->head != NULL);
	assert(list->tail != NULL);
	assert(list->head != list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail);
	assert(list->tail->prev == list->head);
	assert(list->tail->next == NULL);
	assert(list->head->value == 1);
	assert(list->tail->value == 2);
	list_push_back(list, 3);
	assert(list->head != NULL);
	assert(list->tail != NULL);
	assert(list->head->prev == NULL);
	assert(list->head->next != NULL);
	assert(list->head->next == list->tail->prev);
	assert(list->head->next->prev == list->head);
	assert(list->head->next->next == list->tail);
	assert(list->tail->next == NULL);
	assert(list->head->value == 1);
	assert(list->head->next->value == 2);
	assert(list->tail->value == 3);
	list_clear_list(list);
	int total = 1000;
	for (int i = 1; i <= total; i++) list_push_back(list, i);
	list_Node *current = list->head;
	int expected_value = 1;
	int count = 0;
	while (current != NULL)
	{
		assert(current->value == expected_value);
		if (current->next != NULL)
		{
			assert(current->next->prev == current);
			assert(current->next->value == expected_value + 1);
		}
		else assert(current == list->tail);
		if (current->prev != NULL) assert(current->prev->next == current);
		else assert(current == list->head);
		expected_value++;
		count++;
		current = current->next;
	}
	assert(count == total);
	list_free_list(&list);
}

void test_list_pop_front()
{
	list_LinkedList *list = list_create_list();
	list_push_back(list, 1);
	list_push_back(list, 2);
	list_push_back(list, 3);
	list_pop_front(list);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail);
	assert(list->tail->prev == list->head);
	assert(list->tail->next == NULL);
	assert(list->head->value == 2);
	assert(list->tail->value == 3);
	list_pop_front(list);
	assert(list->head == list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == NULL);
	assert(list->head->value == 3);
	list_pop_front(list);
	assert(list->head == NULL);
	assert(list->tail == NULL);
	int total = 1000;
	for (int i = 1; i <= total; i++) list_push_back(list, i);
	list_Node *current = list->head;
	list_Node *next = current->next;
	int expected_value = 1;
	int count = 0;
	while (current != NULL)
	{
		assert(current->value == expected_value);
		if (next != NULL) assert(next->value == expected_value + 1);
		else assert(current == list->tail);
		list_pop_front(list);
		if (list->head != NULL) assert(list->head->prev == NULL);
		if (next != NULL) assert(next->prev == NULL);
		expected_value++;
		count++;
		current = next;
		if (current != NULL) next = current->next;
	}
	assert(count == total);
	free(list);
}

void test_list_pop_back()
{
	list_LinkedList *list = list_create_list();
	list_push_back(list, 1);
	list_push_back(list, 2);
	list_push_back(list, 3);
	list_pop_back(list);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail);
	assert(list->tail->prev == list->head);
	assert(list->tail->next == NULL);
	assert(list->head->value == 1);
	assert(list->tail->value == 2);
	list_pop_back(list);
	assert(list->head == list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == NULL);
	assert(list->head->value == 1);
	list_pop_back(list);
	assert(list->head == NULL);
	assert(list->tail == NULL);
	int total = 1000;
	for (int i = 1; i <= total; i++) list_push_back(list, i);
	list_Node *current = list->tail;
	list_Node *prev = current->prev;
	int expected_value = 1000;
	int count = 0;
	while (current != NULL)
	{
		assert(current->value == expected_value);
		if (prev != NULL) assert(prev->value == expected_value - 1);
		else assert(current == list->head);
		list_pop_back(list);
		if (list->tail != NULL) assert(list->tail->next == NULL);
		if (prev != NULL) assert(prev->next == NULL);
		expected_value--;
		count++;
		current = prev;
		if (current != NULL) prev = current->prev;
	}
	assert(count == total);
	free(list);
}

void test_list_insert_before()
{
	list_LinkedList *list = list_create_list();
	list_insert_before(list, list->head, 3);
	assert(list->head == list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == NULL);
	assert(list->head->value == 3);
	list_insert_before(list, list->head, 1);
	assert(list->head != list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail);
	assert(list->tail->prev == list->head);
	assert(list->tail->next == NULL);
	assert(list->head->value == 1);
	assert(list->tail->value == 3);
	list_insert_before(list, list->tail, 2);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail->prev);
	assert(list->head->next->prev == list->head);
	assert(list->head->next->next == list->tail);
	assert(list->tail->next == NULL);
	assert(list->head->value == 1);
	assert(list->head->next->value == 2);
	assert(list->tail->value == 3);
	list_clear_list(list);
	int total = 1000;
	for (int i = 1; i <= total; i++) list_insert_before(list, list->head, i);
	list_Node *current = list->head;
	int expected_value = total;
	int count = 0;
	while(current != NULL)
	{
		assert(current->value == expected_value);
		if (current->next != NULL)
		{
			assert(current->next->prev == current);
			assert(current->next->value == expected_value - 1);
		}
		else assert(current == list->tail);
		if (current->prev != NULL) assert(current->prev->next == current);
		else assert(current == list->head);
		expected_value--;
		count++;
		current = current->next;
	}
	assert(count == total);
	list_free_list(&list);
}

void test_list_insert_after()
{
	list_LinkedList *list = list_create_list();
	list_insert_after(list, list->head, 1);
	assert(list->head == list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == NULL);
	assert(list->head->value == 1);
	list_insert_after(list, list->head, 3);
	assert(list->head != list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail);
	assert(list->tail->prev == list->head);
	assert(list->tail->next == NULL);
	assert(list->head->value == 1);
	assert(list->tail->value == 3);
	list_insert_after(list, list->head, 2);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail->prev);
	assert(list->head->next->prev == list->head);
	assert(list->head->next->next == list->tail);
	assert(list->tail->next == NULL);
	assert(list->head->value == 1);
	assert(list->head->next->value == 2);
	assert(list->tail->value == 3);
	list_clear_list(list);
	int total = 1000;
	for (int i = 1; i <= total; i++) list_insert_after(list, list->tail, i);
	list_Node *current = list->head;
	int expected_value = 1;
	int count = 0;
	while (current != NULL)
	{
		assert(current->value == expected_value);
		if (current->next != NULL)
		{
			assert(current->next->prev == current);
			assert(current->next->value == expected_value + 1);
		}
		else assert(current == list->tail);
		if (current->prev != NULL) assert(current->prev->next == current);
		else assert(current == list->head);
		expected_value++;
		count++;
		current = current->next;
	}
	assert(count == total);
	list_free_list(&list);
}

void test_list_delete_node()
{
	list_LinkedList *list = list_create_list();
	list_push_back(list, 1);
	list_push_back(list, 2);
	list_push_back(list, 3);
	list_push_back(list, 4);
	list_delete_node(list, list->head->next);
	assert(list->head != list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail->prev);
	assert(list->head->next->prev == list->head);
	assert(list->head->next->next == list->tail);
	assert(list->tail->next == NULL);
	assert(list->head->value == 1);
	assert(list->head->next->value == 3);
	assert(list->tail->value == 4);
	list_delete_node(list, list->head);
	assert(list->head != list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == list->tail);
	assert(list->tail->prev == list->head);
	assert(list->tail->next == NULL);
	assert(list->head->value == 3);
	assert(list->tail->value == 4);
	list_delete_node(list, list->tail);
	assert(list->head == list->tail);
	assert(list->head->prev == NULL);
	assert(list->head->next == NULL);
	assert(list->head->value == 3);
	list_delete_node(list, list->head);
	assert(list->head == NULL);
	assert(list->tail == NULL);
	int total = 1000;
	for (int i = 1; i <= total; i++) list_push_back(list, i);
	list_Node *current = list->tail;
	list_Node *prev = current->prev;
	int expected_value = 1000;
	int count = 0;
	while (current != NULL)
	{
		assert(current->value == expected_value);
		if (prev != NULL) assert(prev->value == expected_value - 1);
		else assert(current == list->head);
		list_delete_node(list, list->tail);
		if (list->tail != NULL) assert(list->tail->next == NULL);
		if (prev != NULL) assert(prev->next == NULL);
		expected_value--;
		count++;
		current = prev;
		if (current != NULL) prev = current->prev;
	}
	assert(count == total);
	free(list);
}

void run_linked_list_tests()
{
	printf("running linked list tests...\n");

	test_list_create_list();
	test_list_clear_list();
	test_list_free_list();
	test_list_push_front();
	test_list_push_back();
	test_list_pop_front();
	test_list_pop_back();
	test_list_insert_before();
	test_list_insert_after();
	test_list_delete_node();

	printf("linked list tests passed\n");
}

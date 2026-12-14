#include "sort.h"
#include <stdlib.h>

void insertion_sort_stack(Stack* stack) {
    if (stack->head == NULL || stack->head->next == NULL) return;

    Elem* sorted = NULL;
    Elem* curr = stack->head;

    while (curr != NULL) {
        Elem* next = curr->next;

        if (sorted == NULL || sorted->data >= curr->data) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Elem* temp = sorted;
            while (temp->next != NULL && temp->next->data < curr->data) {
                temp = temp->next;
            }
            curr->next = temp->next;
            temp->next = curr;
        }
        curr = next;
    }
    stack->head = sorted;
}

void split_list(Elem* source, Elem** frontRef, Elem** backRef) {
    Elem* fast = source->next;
    Elem* slow = source;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    *frontRef = source;
    *backRef = slow->next;
    slow->next = NULL;
}

Elem* sorted_merge(Elem* a, Elem* b) {
    Elem* res = NULL;
    if (a == NULL) return b;
    if (b == NULL) return a;

    if (a->data <= b->data) {
        res = a;
        res->next = sorted_merge(a->next, b);
    } else {
        res = b;
        res->next = sorted_merge(a, b->next);
    }
    return res;
}

void merge_sort_list(Elem** headRef) {
    Elem* head = *headRef;
    if (head == NULL || head->next == NULL) return;

    Elem* a = NULL;
    Elem* b = NULL;
    split_list(head, &a, &b);

    merge_sort_list(&a);
    merge_sort_list(&b);

    *headRef = sorted_merge(a, b);
}

void merge_sort_stack(Stack* stack) {
    merge_sort_list(&(stack->head));
}
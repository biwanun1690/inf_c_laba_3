#include "sort.h"
#include <stdlib.h>

int* stack_to_array(Stack* s, int* size) {
    *size = get_size(s);
    int* arr = malloc((*size) * sizeof(int));
    for (int i = 0; i < *size; i++) {
        arr[i] = pop(s);
    }
    return arr;
}

void array_to_stack(Stack* s, int* arr, int size) {
    for (int i = 0; i < size; i++) {
        push(s, arr[i]);
    }
}

void insertion_sort_stack(Stack* s) {
    int size;
    int* arr = stack_to_array(s, &size);
    
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    
    array_to_stack(s, arr, size);
    free(arr);
}

void merge(int *arr, int *temp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];
    for (i = left; i <= right; i++) arr[i] = temp[i];
}

void merge_sort_rec(int *arr, int *temp, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        merge_sort_rec(arr, temp, left, mid);
        merge_sort_rec(arr, temp, mid + 1, right);
        merge(arr, temp, left, mid, right);
    }
}

void merge_sort_stack(Stack* s) {
    int size;
    int* arr = stack_to_array(s, &size);
    
    if (size <= 1) {
        array_to_stack(s, arr, size);
        free(arr);
        return;
    }
    
    int *temp = malloc(size * sizeof(int));
    if (!temp) {
        array_to_stack(s, arr, size);
        free(arr);
        return;
    }
    
    merge_sort_rec(arr, temp, 0, size - 1);
    
    array_to_stack(s, arr, size);
    free(temp);
    free(arr);
}
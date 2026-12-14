#ifndef FILE_IO_H
#define FILE_IO_H

#include "stack.h"

void print_stack(Stack* stack);
void write_stack_to_file(const char *filename, Stack* stack);
int read_file_to_stack(const char *filename, Stack* stack);

#endif
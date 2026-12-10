#ifndef FILE_IO_H
#define FILE_IO_H

#include "stack.h"

void write_stack_to_file(const char *filename, Stack* s);
int read_file_to_stack(const char *filename, Stack* s);

#endif
#ifndef FILE_IO_H
#define FILE_IO_H

void write_to_file(const char *filename, int *arr, int n);
int read_from_file(const char *filename, int **arr);

#endif
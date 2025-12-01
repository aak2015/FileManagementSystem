#ifndef BITMAP_H
#define BITMAP_H

#include "filesystem.h"

int allocate_block(FileSystem *fs);

void free_block(FileSystem *fs, int index);

int is_block_free(FileSystem *fs, int index);

void print_bitmap(FileSystem *fs);

#endif

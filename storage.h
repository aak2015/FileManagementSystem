#ifndef STORAGE_H
#define STORAGE_H

#include "filesystem.h"

int read_to_buffer(FileSystem *fs, File *file, int offset, char *buffer, int size);
int write_from_buffer(FileSystem *fs, File *file, int offset, const char *buffer, int size);
int file_offset_to_block(File *file, int offset);

#endif

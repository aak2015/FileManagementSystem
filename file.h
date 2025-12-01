#ifndef FILE_H
#define FILE_H

#include "filesystem.h"

File* create_file(Directory *dir, const char *name, int type);

int delete_file(FileSystem *fs, Directory *dir, const char *name);

void get_file_info(File *file);

#endif

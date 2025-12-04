#ifndef DIRECTORY_H
#define DIRECTORY_H

#include "filesystem.h"

Directory* create_directory(Directory *parent, const char *name);

int delete_directory(Directory *parent, const char *name);

void list_files(Directory *dir);

int change_directory(FileSystem *fs, const char *path);

Directory* resolve_path(FileSystem *fs, const char *path);

void search(Directory *dir, const char *filename, const char *path);

#endif

#ifndef FD_TABLE_H
#define FD_TABLE_H

#include "filesystem.h"

int open_file(FileSystem *fs, File *file, int mode);

int close_file(FileSystem *fs, int fd);

int read_file(FileSystem *fs, int fd, char *buffer, int size);

int write_file(FileSystem *fs, int fd, const char *buffer, int size);

void get_fd_info(FileSystem *fs, int fd);

#endif

#include <stdio.h>
#include <stdlib.h>
#include "fd_table.h"
#include "filesystem.h"
#include "storage.h"


FileDescriptor fd_table[MAX_OPEN_FD];

int open_file(FileSystem *fs, File *file, int mode){
	for(int i = 0; i < MAX_OPEN_FD; i++){
		if(!fd_table[i].is_open){
			fd_table[i].file = file;
			fd_table[i].offset = 0;
			fd_table[i].mode = mode;
			fd_table[i].is_open = 1;
			return i;
		}
	}
	
	printf("Max files opened.  Cannot open more without closing.\n");
	return -1;
}

int close_file(FileSystem *fs, int fd){
	if(fd < 0 || fd >= MAX_OPEN_FD || !fd_table[fd].is_open){
		printf("Invalid file descriptor: %d", fd);
		return -1;
	}
	fd_table[fd].is_open = 0;
	return 0;
}

int read_file(FileSystem *fs, int fd, char *buffer, int size){
	if(fd < 0 || fd >= MAX_OPEN_FD || !fd_table[fd].is_open){
		printf("Invalid file descriptor %d\n", fd);
		return -1;
	}

	FileDescriptor *fd_entry = &fd_table[fd];
	if(fd_entry->mode == 1){
		printf("Cannot read from write only file.\n");
		return -1;
	}

	int bytes_read = read_to_buffer(fs, fd_entry->file, fd_entry->offset, buffer, size);
	fd_entry->offset += bytes_read;
	
	return bytes_read;
}

int write_file(FileSystem *fs, int fd, const char *buffer, int size){
	if(fd < 0 || fd >= MAX_OPEN_FD || !fd_table[fd].is_open){
		printf("Invalid file descriptor: %d\n", fd);
		return -1;
	}
	
	FileDescriptor *fd_entry = &fd_table[fd];
	if(fd_entry->mode == 0){
		printf("Cannot write to read only file.\n");
		return -1;
	}
	
	int bytes_written = write_from_buffer(fs, fd_entry->file, fd_entry->offset, buffer, size);
	fd_entry->offset += bytes_written;
	
	return bytes_written;
}

void get_fd_info(FileSystem *fs, int fd){
	if(fd < 0 || fd >= MAX_OPEN_FD || !fd_table[fd].is_open){
		printf("Invalid file descriptor.");
		return;
	}
	
	FileDescriptor *descriptor = &fd_table[fd];
	printf("FD: %d\n", fd);
	printf("File: %s\n", descriptor->file->name);
	printf("Offset: %d\n", descriptor->offset);
	printf("Mode: %d\n", descriptor->mode);

}

#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <stdint.h>
#include <stdlib.h>
#include<string.h>

//Constants for the file system
#define BLOCK_SIZE 512
#define NUM_BLOCKS 1024
#define MAX_FILES 10
#define MAX_FILES_PER_DIR 5
#define MAX_SUBDIRS 5
#define MAX_OPEN_FD 5
#define MAX_FILE_BLOCKS 32


//Struct to represent a file
typedef struct File{
	char name[32];
	int type;
	int size;
	int blocks[MAX_FILE_BLOCKS];
	int num_blocks;

} File;

//Struct to represent a directory
typedef struct Directory{
	char name[32];
	struct Directory *parent;
	struct File *files[MAX_FILES_PER_DIR];
	int num_files;
	struct Directory *subdirs[MAX_SUBDIRS];
	int num_subdirs;

} Directory;

//Struct to represent File Descriptor
typedef struct FileDescriptor{
	File *file;
	int offset;
	int mode;
	int is_open;
} FileDescriptor;

//Struct to represent the file system
typedef struct FileSystem{
	Directory *root;
	Directory *current;
	uint8_t *bitmap;
	char *storage;

} FileSystem;

//Operations

//Make and delete files
File* fs_create_file(FileSystem *fs, const char *name, int type);
int fs_delete_file(FileSystem *fs, const char *path);

//Open and close files
int fs_open(FileSystem *fs, const char *path, int mode);
int fs_close(FileSystem *fs, int fd);

//Read and write
int fs_read(FileSystem *fs, int fd, char *buffer, int size);
int fs_write(FileSystem *fs, int fd, const char *buffer, int size);

//File details
void fs_get_file_info(FileSystem *fs, const char *path);

//Directory operations
int fs_change_directory(FileSystem *fs, const char *path);
void fs_list_files(FileSystem *fs);

//Search
void fs_search(FileSystem *fs, const char *filename);

//Initialize the system on start
FileSystem* fs_init();
void fs_cleanup(FileSystem *fs);

#endif

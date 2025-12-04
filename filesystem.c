#include <stdio.h>
#include <string.h>
#include "file.h"
#include "directory.h"
#include "storage.h"
#include "bitmap.h"
#include "filesystem.h"

//Forward declaration of methods

void free_directories_recursive(Directory *dir);
Directory* resolve_path(FileSystem *fs, const char *path);
File* create_file(Directory *dir, const char *name, int type);
int delete_file(FileSystem *fs, Directory *dir, const char *name);
int open_file(FileSystem *fs, File *file, int mode);
int close_file(FileSystem *fs, int fd);
int read_file(FileSystem *fs, int fd, char *buffer, int size);
int write_file(FileSystem *fs, int fd, const char *buffer, int size);
int change_directory(FileSystem *fs, const char *path);
void list_files(Directory *dir);
void get_file_info(File *file);

//Initialize & Clean up

FileSystem* fs_init(){
	FileSystem *fs = malloc(sizeof(FileSystem));
	fs->storage = malloc(NUM_BLOCKS * BLOCK_SIZE);
	if(fs->storage == NULL){
		free(fs);
		return NULL;
	}

	fs->bitmap = malloc(NUM_BLOCKS);
	if(fs->bitmap == NULL){
		free(fs->storage);
		free(fs);
		return NULL;
	}

	memset(fs->bitmap, 0, NUM_BLOCKS);

	fs->root = malloc(sizeof(Directory));
	fs->root->parent = NULL;
	fs->root->num_files = 0;
	fs->root->num_subdirs = 0;
	strcpy(fs->root->name, "/");
	
	for(int i = 0; i < MAX_FILES_PER_DIR; i++){
		fs->root->files[i] = NULL;
	}
	
	for(int i = 0; i < MAX_SUBDIRS; i++){
		fs->root->subdirs[i] = NULL;
	}
	
	fs->current = fs->root;

	return fs;

}

void fs_cleanup(FileSystem *fs){
	if(!fs){
		return;
	}

	free_directories_recursive(fs->root);
	free(fs->bitmap);
	free(fs->storage);
	free(fs);
}

//Free the directories and files recursively
void free_directories_recursive(Directory *dir){
	if(!dir){
		return;
	}

	for(int i = 0; i < dir->num_files; i++){
		if(dir->files[i]){
			free(dir->files[i]);
		}
	}

	for(int i = 0; i < dir->num_subdirs; i++){
		free_directories_recursive(dir->subdirs[i]);
	}

	free(dir);
}

File* fs_create_file(FileSystem *fs, const char *path, int type){
	char temp[256];
	strcpy(temp, path);
	
	char *filename = strchr(temp, '/');
	Directory *dir;

	if(filename){
		*filename = '\0';
		filename++;
		dir = resolve_path(fs, temp);
		
		if(!dir){
			printf("Directory not found: %s\n", temp);
			return NULL;
		}else{
			dir = fs->current;
			filename = temp;
		}
	}
	
	File *file = create_file(dir, filename, type);
	if(!file){
		return NULL;
	}

	return 0;
}

int fs_delete_file(FileSystem *fs, const char *path){
	char temp[256];
	strcpy(temp, path);
	
	char *filename = strrchr(temp, '/');
	Directory *dir;
	
	if(filename){
		*filename = '\0';
		filename++;
		dir = resolve_path(fs, temp);
		
		if(!dir){
			printf("Directory not found: %s\n", temp);
			return -1;
		}
	}else{
		dir = fs->current;
		filename = temp;
	}
	
	return delete_file(fs,dir, filename);
}

int fs_open(FileSystem *fs, const char *path, int mode){
	char temp[256];
	strcpy(temp, path);

	char *filename = strrchr(temp, '/');
	Directory *dir;
	if(filename){
		*filename = '\0';
		filename++;
		dir = resolve_path(fs, temp);
		if(!dir){
			printf("Directory not found: %s\n", temp);
			return -1;
		}
	}else{
		dir = fs->current;
		filename = temp;
	}
	
	File *file = NULL;
	for(int i = 0; i < dir->num_files; i++){
		if(strcmp(dir->files[i]->name, filename) == 0){
			file = dir->files[i];
			break;
		}
	}

	if(!file){
		printf("File not found: %s\n", filename);
		return -1;
	}
	
	return open_file(fs, file, mode);
}


int fs_close(FileSystem *fs, int fd){
	return close_file(fs, fd);
}

int fs_read(FileSystem *fs, int fd, char *buffer, int size){
	return read_file(fs, fd, buffer, size);
}

int fs_write(FileSystem *fs, int fd, const char *buffer, int size){
	return write_file(fs, fd, buffer, size);
}

int fs_change_directory(FileSystem *fs, const char *path){
	return change_directory(fs, path);
}

void fs_list_files(FileSystem *fs){
	list_files(fs->current);
}

void fs_get_file_info(FileSystem *fs, const char *path){
	char temp[256];
	strcpy(temp, path);
	
	char *filename = strrchr(temp, '/');
	
	Directory *dir;
	if(filename){
		*filename = '\0';
		filename++;
		dir = resolve_path(fs, temp);
		if(!dir){
			printf("Directory not found: %s\n", temp);
			return;
		}
	}else{
		dir = fs->current;
		filename = temp;
	}

	File *file = NULL;

	for(int i = 0; i < dir->num_files; i++){
		if(strcmp(dir->files[i]->name, filename) == 0){
			file = dir->files[i];
			break;
		}
	}

	if(!file){
		printf("File not found: %s\n", filename);
		return;
	}
	
	get_file_info(file);

}

void fs_search(FileSystem *fs, const char *filename){
	search(fs->root, filename, "/");
}

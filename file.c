#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "file.h"
#include "bitmap.h"
#include "filesystem.h"
#include "storage.h"

File* create_file(Directory *dir, const char *name, int type){
	if(dir->num_files >= MAX_FILES_PER_DIR){
		printf("Directory full, cannot make the file: '%s'\n", name);
		return NULL;
	}
	
	for(int i = 0; i < dir->num_files; i++){
		if(strcmp(dir->files[i]->name, name) == 0){
			printf("File '%s' already exists\n", name);
			return NULL;
		}
	}
	
	File *new_file = malloc(sizeof(File));
	if(!new_file){
		printf("Error creating file - memory allocation not complete\n");
		return NULL;
	}
	
	strcpy(new_file->name, name);
	new_file->type = type;
	new_file->size = 0;
	new_file->num_blocks = 0;

	for(int i = 0; i < MAX_FILE_BLOCKS; i++){
		new_file->blocks[i] = -1;
	}

	dir->files[dir->num_files] = new_file;
	dir->num_files++;

	return new_file;

}

int delete_file(FileSystem *fs, Directory *dir, const char *name){
	int index = -1;
	
	for(int i = 0; i < dir->num_files; i++){
		if(strcmp(dir->files[i]->name, name) == 0){
			index = i;
			break;
		}
	}

	if(index == -1){
		printf("File not found: '%s'\n", name);
		return -1;
	}
	
	File *toDelete = dir->files[index];
	
	for(int i = 0; i < toDelete->num_blocks; i++){
		if(toDelete->blocks[i] >= 0){
			free_block(fs, toDelete->blocks[i]);
		}
	}

	for(int i = index; i < dir->num_files - 1; i++){
		dir->files[i] = dir->files[i+1];
	}
	dir->files[dir->num_files - 1] = NULL;
	dir->num_files--;

	free(toDelete);
	return 0;
}

void get_file_info(File *file){
	printf("File Name: %s\n", file->name);
	printf("Type: %d\n", file->type);
	printf("Size: %d bytes\n", file->size);
	printf("Blocks allocated: %d\n", file->num_blocks);
	printf("Block numbers: ");
	
	for(int i = 0; i < file->num_blocks; i++){
		printf("%d", file->blocks[i]);
	}
	
	printf("\n");
}

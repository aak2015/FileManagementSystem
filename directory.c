#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "directory.h"
#include "filesystem.h"

Directory* create_directory(Directory *parent, const char *name){
	if(parent->num_subdirs >= MAX_SUBDIRS){
		printf("Parent directory full, cannot create directory '%s'\n", name);
		return NULL;
	}

	for(int i = 0; i < parent->num_subdirs; i++){
		if(strcmp(parent->subdirs[i]->name, name) == 0){
			printf("Directory '%s' already exists\n", name);
			return NULL;
		}
	}

	Directory *new_dir = malloc(sizeof(Directory));
	if(!new_dir){
		return NULL;
	}

	strcpy(new_dir->name, name);
	new_dir->parent = parent;
	new_dir->num_files = 0;
	new_dir->num_subdirs = 0;

	for(int i = 0; i < MAX_FILES_PER_DIR; i++){
		new_dir->files[i] = NULL;
	}

	for(int i = 0; i < MAX_SUBDIRS; i++){
		new_dir->subdirs[i] = NULL;
	}

	parent->subdirs[parent->num_subdirs] = new_dir;
	parent->num_subdirs++;

	return new_dir;
}

int delete_directory(Directory *parent, const char *name){
	int index = -1;

	for(int i = 0; i < parent->num_subdirs; i++){
		if(strcmp(parent->subdirs[i]->name, name) == 0){
			index = i;
			break;
		}
	}

	if(index == -1){
		printf("No such directory: '%s'", name);
		return -1;
	}
	
	Directory *toDelete = parent->subdirs[index];
	
	if(toDelete->num_files > 0 || toDelete->num_subdirs > 0){
		printf("Directory contains files.");
		return -1;
	}

	free(toDelete);
	
	for(int i = index; i < parent->num_subdirs - 1; i++){
		parent->subdirs[i] = parent->subdirs[i+1];
	}
	
	parent->subdirs[parent->num_subdirs - 1] = NULL;
	parent->num_subdirs--;

	return 0;

}

void list_files(Directory *dir){
	printf("Directories:\n");
	for(int i = 0; i < dir->num_subdirs; i++){
		printf(" [%s]\n", dir->subdirs[i]->name);
	}

	printf("Files:\n");
	for(int i = 0; i < dir->num_files; i++){
		printf(" %s\n", dir->files[i]->name);
	}

}

int change_directory(FileSystem *fs, const char *path){
	Directory *target = resolve_path(fs, path);
	if(!target){
		printf("Directory: '%s' not found\n",path);
		return -1;
	}
	
	fs->current = target;
	return 0;

}

Directory* resolve_path(FileSystem *fs, const char *path){
	Directory *curr;
	
	if(path[0] == '/'){
		curr = fs->root;
		path++;
	}else{
		curr = fs->current;
	}
	
	char temp[256];
	strcpy(temp, path);
	
	char *token = strtok(temp, "/");
	while(token != NULL){
		if(strcmp(token, "..") == 0){
			if(curr->parent){
				curr = curr->parent;
			}
		}else if(strcmp(token, ".") == 0){
			//current dir - no operation.
		}else{
			int found = 0;
			for(int i = 0; i < curr->num_subdirs; i++){
				if(strcmp(curr->subdirs[i]->name, token) == 0){
					curr = curr->subdirs[i];
					found = 1;
					break;
				}
			}
			
			if(!found){
				return NULL;
			}
		}
		
		token = strtok(NULL, "/");
	}
	
	return curr;
}

void search(Directory *dir, const char *filename, const char *path){
	for(int i = 0; i < dir->num_files; i++){
		if(strcmp(dir->files[i]->name, filename) == 0){
			printf("%s/%s\n", path, dir->files[i]->name);
			break;
		}
	}

	for(int i = 0; i < dir->num_subdirs; i++){
		int len1 = strlen(dir->subdirs[i]->name);
		int len2 = strlen(path);
		char* curr_path = malloc(len1 + len2 + 1);
		
		if(!curr_path){
			printf("Allocation failed in search - directory.c");
			exit(1);
		}
		
		strcpy(curr_path, path);
		strcat(curr_path, dir->subdirs[i]->name);

		search(dir->subdirs[i], filename, curr_path);
	}

}

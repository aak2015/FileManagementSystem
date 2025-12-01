#include <stdio.h>
#include "bitmap.h"
#include "filesystem.h"

int allocate_block(FileSystem *fs){
	for(int i = 0; i < NUM_BLOCKS; i++){
		if(fs->bitmap[i] == 0){
			fs->bitmap[i] = 1;
			return i;	
		}
	}

	return -1;
}

void free_block(FileSystem *fs, int index){
	if(index < 0 || index >= NUM_BLOCKS){
		return;
	}

	fs->bitmap[index] = 0;
}

int is_block_free(FileSystem *fs, int index){
	if(index < 0 || index >= NUM_BLOCKS){
		return 0;
	}
	
	return fs->bitmap[index] == 0;
}

void print_bitmap(FileSystem *fs){
	for(int i = 0; i < NUM_BLOCKS; i++){
		printf("%d", fs->bitmap[i]);
		if((i+1) % 64 == 0){
			printf("\n");
		}
	}
	printf("\n");
}

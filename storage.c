#include <string.h>
#include "storage.h"
#include "bitmap.h"
#include "filesystem.h"

int file_offset_to_block(File *file, int offset){
	return offset/BLOCK_SIZE;
}

int read_to_buffer(FileSystem *fs, File *file, int offset, char *buffer, int size){
	if(offset >= file->size){
		return 0;
	}

	if(offset+size >= file->size){
		size = file->size - offset;
	}

	int numBytesRead = 0;
	
	while(numBytesRead < size){
		int block_index = file_offset_to_block(file, offset);
		if(block_index >= file->num_blocks){
			break;
		}
		
		int block_number = file->blocks[block_index];
		int block_offset = offset % BLOCK_SIZE;
		int space_remaining_block = BLOCK_SIZE - block_offset;
		int bytes_to_copy = size - numBytesRead;

		if(bytes_to_copy > space_remaining_block){
			bytes_to_copy = space_remaining_block;
		}
		
		char *src = fs->storage + (block_number * BLOCK_SIZE) + block_offset;
		memcpy(buffer + numBytesRead, src, bytes_to_copy);

		offset += bytes_to_copy;
		numBytesRead += bytes_to_copy;
	}
	
	return numBytesRead;
	
}

int write_from_buffer(FileSystem *fs, File *file, int offset, const char *buffer, int size){
	int bytes_written = 0;
	
	while(bytes_written < size){
		int block_index = file_offset_to_block(file, offset);
		
		if(block_index >= file->num_blocks){
			if(file->num_blocks >= MAX_FILE_BLOCKS){
				break;
			}
			int new_block = allocate_block(fs);
			if(new_block < 0){
				break;
			}
			file->blocks[file->num_blocks] = new_block;
			file->num_blocks++;
		}
		
		int block_num = file->blocks[block_index];
		int block_offset = offset % BLOCK_SIZE;
		int bytes_remaining = BLOCK_SIZE - block_offset;
		int bytes_to_copy = size - bytes_written;
		
		if(bytes_to_copy > bytes_remaining){
			bytes_to_copy = bytes_remaining;
		}
	
		char *dest = fs->storage + (block_num * BLOCK_SIZE) + block_offset;
		memcpy(dest, buffer + bytes_written, bytes_to_copy);
		
		offset += bytes_to_copy;
		bytes_written += bytes_to_copy;
	}

	if(offset > file->size){
		file->size = offset;
	}
	
	return bytes_written;

}

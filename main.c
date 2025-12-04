#include <stdio.h>
#include <string.h>
#include "filesystem.h"
#include "file.h"
#include "directory.h"
#include "fd_table.h"
#include "storage.h"
#include "bitmap.h"


int main(){
	//Initializing a file system
	FileSystem *fs = fs_init();
	if(!fs){
		printf("File System failed to initialize.\n");
		return 1;
	}

	printf("File System initialized.\n");

	//Testing two directories
	Directory *downloads = create_directory(fs->current, "downloads");
	Directory *documents = create_directory(fs->current, "documents");

	printf("Directories created: downloads, documents\n");
	
	//Change directory to downloads
	fs_change_directory(fs, "downloads");
	printf("Current directory: downloads\n");
	
	//Create a file
	File *file1 = create_file(fs->current, "file1.txt", 0);
	if(file1){
		printf("Created file: %s\n", file1->name);
	}

	//Open file & Write Testing
	int fd = open_file(fs, file1, 1);
	
	if(fd >= 0){
		const char *text = "Test write to file";
		int bytes = write_file(fs, fd, text, strlen(text));
		printf("Wrote %d bytes to %s\n", bytes, file1->name);
		close_file(fs, fd);
	}

	//Open the file and read the data
	fd = open_file(fs, file1, 0);
	if(fd >= 0){
		char buffer[128] = {0};
		int bytes = read_file(fs, fd, buffer, sizeof(buffer));
		printf("Read %d bytes from %s\n", bytes, file1->name);
		printf("Message: %s\n", buffer);
		close_file(fs, fd);
	}

	//List contents of directory
	printf("Current files in downloads:\n");\
	list_files(fs->current);
	
	//Return to root
	fs_change_directory(fs, "/");
	printf("Current directory: /\n");
	list_files(fs->current);
	
	//Search for file
	printf("Searching for file:\n");
	fs_search(fs, "file1.txt");
	//Delete the file
	fs_change_directory(fs, "downloads");
	fs_delete_file(fs, "file1.txt");
	printf("Deleted file1.txt\n");
	list_files(fs->current);
	
	//Cleanup the file system:
	fs_cleanup(fs);
	printf("Operations completed");

	return 0;


}

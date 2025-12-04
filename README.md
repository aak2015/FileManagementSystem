# FileManagementSystem
A simulated file management system in C.

## Project Files
All files come in pairs - a header file and a C file.  Each file represents a particular part of the File Management System.

### Bitmap Files:
These files represent the bitmap for the Operating System.  The responsibility of the bitmap is to track each block, ensuring that the system knows which blocks are allocated or free.  The bitmap in this implementation supports the allocation of a block, the deallocation (freeing a block), checking if a block is free, and printing the bitmap.  Detailed information on bitmap functions:

1. int allocate_block(FileSystem *fs) - allocate a block as used (set bit to 1).
2. void free_block(FileSystem *fs, int index) - free the block at the index provided (set bit to 0).
3. int is_block_free(FileSystem *fs, int index) - test if the block at the specified index if free.
4. void print_bitmap(FileSystem *fs) - print out the bitmap for the file system.

### Directory Files:
These files represent a directory in the file system.  The responsibility of the directory header/C files are to represent the structure of a directory, track the parent directory, child directories, and files contained within the directory.  Directory supports the following operations:
1. Directory* create_directory(Directory *parent, const char *name) - create a directory with a given name and parent directory.
2. int delete_directory(Directory *parent, const char *name) - delete the directory with the specified name and parent.
3. void list_files(Directory *dir) - act as the ls command, listing the contents of the directory.  Directories are listed first, followed by files.
4. int change_directory(FileSystem *fs, const char *path) - acts as the cd command.  Change the working directory to the specified path.
5. Directory* resolve_path(FileSystem *fs, const char *path) - given the path, find if it exists.  Return the directory being sought out if it does exist.
6. void search(Directory *dir, const char *filename, const char *path) - Recursively search for a file within the directory or its subdirectories.  Print out the file path when found.

### File Descriptor Table:
The File Descriptor table handles the lower level file open, close, read, and write operations.  It tracks the mode the file is in currently and permits changes accordingly.  The table tracks files which are currently open in the system.  The supported methods are:
1. int open_file(FileSystem *fs, File *file, int mode) - open a given file in read or write mode (as specified).
2. int clode_file(FileSystem *fs, int fd) - close the file descriptor provided.
3. int read_file(FileSystem *fs, int fd, char *buffer, int size) - read data from a file to a buffer.
4. int write_file(FileSystem *fs, int fd, const char *buffer, int size) - write data to the file from the provided buffer.
5. void get_fd_info(FileSystem *fs, int fd) - returns the information on the specified File descriptor.

### File:
The file.h and file.c files represent the file operations.  The basic operations supported are to create, delete, and get file information:
1. File* create_file(Directory *dir, const char *name, int type) - create a file in the directory provided.
2. int delete_file(FileSystem *fs, Directory *dir, const char *name) - delete a file with a specified name from the directory provided in the file system.
3. void get_file_info(File *file) - print out the details of the file, such as name.

### FileSystem:
The filesystem.h file contains the backbone of the file management system.  It defines the constants and structures which are used throughout the system.  

#### Constants:
These numbers are defined in filesystem.h and may be altered in this one location instead of individually throughout the code.
1. BLOCK_SIZE - defines the block size used throughout the system. 
2. NUM_BLOCKS - defines the number of blocks in the system.
3. MAX_FILES - the maximum number of files the system can handle.
4. MAX_FILES_PER_DIR - maximum number of files in a directory.
5. MAX_SUBDIRS - the maximum number of subdirectories in a directory.
6. MAX_OPEN_FD - the maximum number of open files in the system at any given time.
7. MAX_FILE_BLOCKS - the maximum number of blocks a file may occupy in the system.

### Structures:
Structures represent the individual components of the File Management System.  Below are the structures defined for the system implementation:
1. File - this struct represent an individual file.  It contains the following data:
   a) Name - up to 32 chars.
   b) Type - file type.
   c) Size - how large the file is.
   d) blocks - the array of blocks the file has.
   e) num_blocks - the number of occupied blocks in the file.
2. Directory - this struct represents an individual directory.  It contains the following data:
  a) Name - up to 32 characters.
  b) parent - the parent directory.
  c) files - an array of files contained within the directory.
  d) num_files - the number of files currently present in the directory.
  e) subdirs - an array of subdirectories in the directory.
  f) num_subdirs - the number of subdirectories currently present in the directory.
3. File Descriptor - represents the file descriptors in the system.  It contains the following data:
   a) File - the file the descriptor is representing.
   b) offset - the current bit offset in the file.
   c) mode - if the file is read/write (0 is read, 1 is write).
   d) is_open - if the file is currently open.
4. FileSystem - a structure which represents the file system itself.  It contains the following data:
   a) root - a directory for the root directory in the file system.
   b) current - the current directory being viewed in the system.
   c) bitmap - a representation of all bits in the file system and their current status (free or available).
   d) storage - represents a buffer which can be used to read/write from files.
### Functions:
The File System contains the following operations which can be conducted:
1. File* fs_create_file(FileSystem *fs, const char *name, int type) - create a file in the system, in the current working directory.
2. int fs_delete_file(FileSystem *fs, const char *path) - delete the file at the specified path.
3. int fs_open(FileSystem *fs, const char *path, int mode) - open the file in the specified mode (read/write).
4. int fs_close(FileSystem *fs, int fd) - close the specified file descriptor.
5. int fs_read(FileSystem *fs, int fd, char *buffer, int size) - read from the file.
6. int fs_write(FileSystem *fs, int fd, const char *buffer, int size) - write to the file if it is in write mode.
7. void fs_get_file_info(FileSystem *fs, const char *path) - print the information of the specified file.
8. int fs_change_directory(FileSystem *fs, const char *path) - cd to a new directory.
9. void fd_list_files(FileSystem *fs) - list the files in the working directory.
10. FileSystem* fs_init() - initialize the system variables.
11. void fs_cleanup(FileSystem *fs) - clean up the system, remove allocated space, etc.
12. void fs_search(FileSystem *fs, const char *filename) - User calls this to search for a file in a filesystem starting at the root.

## Storage:
Storage represents the buffer and read write operations to and from the buffer.  Storage supports the following operations:
1. int read_to_buffer(FileSystem *fs, File *file, int offset, char *buffer, int size) - read from a file to the buffer.
2. int write_from_buffer(FileSystem *fs, File *file, int offset, const char *buffer, int size) - write from the buffer to a file.
3. int file_offset_to_block(File *file, int offset) - convert the offset to the block in the file.

# Running the code:
The main.c file contains the code which needs to be executed.  A sample output of the code is:

<img width="571" height="333" alt="image" src="https://github.com/user-attachments/assets/1e22ba44-5848-48eb-981b-7c53aebdf8f0" />

Steps to run:

(1) Compile all the C code.  Use "gcc bitmap.c directory.c fd_table.c file.c filesystem.c storage.c main.c -o fstest.out"
(2) Then, you can run the code as "./fstest.out".  
(3) By default, you will get the same output as above. 

Note - the fstest.out file is available in the repository alongside the .c and .h files for this project.

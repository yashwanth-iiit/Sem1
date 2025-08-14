This repo contains two CPP files used for File reversal, Verification of the reversal operations and check Permission on related files and directories.

1. 2025201028_A1_Q1.cpp
    - This cpp file is used for reversal of Input Files.
    - Based on Flags, 3 different types of reversal is executed.
    - Flag : 0 -
        - BLOCK-SIZE REVERSAL
        - Takes arguments : ./a.out <input file> 0 <block size>
        - Reverses each block consecutively.
        - Based on Block-Size - allocates a buffer Dynamically using malloc().
        - read() system call is used to read the input file into the buffer.
        - Reversal is done throught swapping the first and last byte through a temporary variable.
        - Above operation is carried for the entire block.
        - Finally, the modified buffer is written back to the output using write() system call.
        - Based on the written output size and input size a Progress bar is shown
        - Buffer is freed at the end.
    - Flag : 1 -
        - FULL-SIZE REVERSAL
        - Takes arguments : ./a.out <input file> 1
        - To handle big file, the size of buffer is set to a maximum of 1MB
        - malloc() is used to handle buffer in heap.
        - lseek() system call is used to fetch the block starting index in reverse order.
        - read() system call is used to read the input file into the buffer.
        - Reversal is done throught swapping the first and last byte through a temporary variable.
        - Above operation is carried for the entire file.
        - Finally, the modified buffer is written back to the output using write() system call.
        - Based on the written output size and input size a Progress bar is shown
        - Buffer is freed at the end.
    - Flag : 2 -
        - PARTIAL RANGE REVERSAL
        - Takes arguments : ./a.out <input file> 2 <start index> <end index>
        - Reverses from [0, start-index)
        - Writes from [start-index, end-index]
        - Reverses from (end-index, EOF)
        - malloc() is used to allocate buffer dynamically, a MAX_BUFFER_SIZE of 1MB is used to handle big files.
        - read() system call is used to read the input file into the buffer.
        - Reversal is done throught swapping the first and last byte through a temporary variable.
        - Above operation is carried till start-index(not inclusive)
        - write() is used to write content from start-index to end-index as it is to output file.
        - The last block from end-index is reversed and written like the first block.
        - Based on the written output size and input size a Progress bar is shown
        - Buffer is freed at the end.
    
2. 2025201029_A1_Q2.cpp
    - This cpp file is used to verify if the reversal process executed as expected.
    - It also checks permissions of files - Input, Output and the Assignment1 directory.
    - Based on Flags, 3 different types of verification is used.
    - Verification is done, by using 2 buffers - one each for input and oouput file.
    - Same logic used is reversal is deployed here for checking
    - For verifying the permission of Files and Directories - 
        - stat() system call is used
        - Under this, st_mode, gives details about file type and permissions.
        - Masking operation b/w mode_t variable and user perms Flags gives information about Permissions.
    - Usage - 
        - For flag 0: ./a.out Assignment1/0 input.txt input.txt Assignment1 0 <block-size>
        - For flag 1: ./a.out Assignment1/1 input.txt input.txt Assignment1 1
        - For flag 2: ./a.out Assignment1/2 input.txt input.txt Assignment1 2 <start-index> <end-index>
    - Used Bits -
        - User 
            - S_IRUSR - Read
            - S_IWUSR - Write
            - S_IXUSR - Execute
        - Group
            - S_IRGRP - Read
            - S_IWGRP - Write
            - S_IXGRP - Execute
        - Others
            - S_IROTH - Read
            - S_IWOTH - Write
            - S_IXOTH - Execute





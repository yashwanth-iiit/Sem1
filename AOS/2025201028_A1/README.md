This repo contains two CPP files used for File reversal, Verification of the reversal operations and check Permission on related files and directories.

1. 20252010_A1_Q1.cpp
    - This cpp file is used for reversal of Input Files.
    - Based on Flags, 3 different types of reversal is executed.
    - Flag : 0 -
        - BLOCK-SIZE REVERSAL
        - Takes arguments : ./a.out <input file> 0 <block size>
        - Reverses each block consecutively.
        - Based on Block-Size - allocates a buffer Dynamically using malloc().
        - read() system call is used to read the input file into the budder.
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
        - read() system call is used to read the input file into the budder.
        - Reversal is done throught swapping the first and last byte through a temporary variable.
        - Above operation is carried for the entire block.
        - Finally, the modified buffer is written back to the output using write() system call.
        - Based on the written output size and input size a Progress bar is shown
        - Buffer is freed at the end.
    



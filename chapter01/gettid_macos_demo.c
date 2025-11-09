#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <pthread.h> // 1. Include the pthread header
#include <stdint.h>  // 2. Include for the uint64_t type

int main()
{
    // 3. Declare a 64-bit unsigned integer to hold the ID
    uint64_t tid;

    // 4. Get the thread ID. 
    //    Pass NULL for the first argument to get the ID of the calling thread.
    pthread_threadid_np(NULL, &tid);

    // 5. Use the %llu format specifier to print the 64-bit ID
    printf("I am a thread with thread-id %llu\n", tid);
    
    return 0;
}

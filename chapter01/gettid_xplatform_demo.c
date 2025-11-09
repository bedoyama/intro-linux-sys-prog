// 1. Define _GNU_SOURCE *only* for Linux, *before* any includes.
//    This enables the gettid() function.
#if defined(__linux__)
    #define _GNU_SOURCE
#endif

#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdint.h> // Include for uint64_t, which we'll use as a common type

// 2. Include the platform-specific header
#if defined(__APPLE__)
    #include <pthread.h>
#endif

int main()
{
    // 3. Use a 64-bit integer. It's big enough to hold the ID
    //    from both operating systems.
    uint64_t tid;

#if defined(__linux__)
    // 4. On Linux, call gettid() and cast its result (pid_t) to uint64_t.
    tid = (uint64_t)gettid();

#elif defined(__APPLE__)
    // 5. On macOS, call pthread_threadid_np() to get the 64-bit ID.
    pthread_threadid_np(NULL, &tid);

#else
    // 6. A fallback for other systems (like Windows or other BSDs).
    //    We can't get a simple integer ID in a portable way.
    //    (Note: pthread_self() is portable, but returns an "opaque" type
    //    that can't be reliably printed as an integer).
    tid = 0; // Indicate that we couldn't get the ID
#endif

    // 7. Use %llu to print the 64-bit unsigned integer.
    if (tid != 0) {
        printf("I am a thread with thread-id %llu\n", tid);
    } else {
        printf("Could not determine a unique integer thread ID on this OS.\n");
    }
    
    return 0;
}

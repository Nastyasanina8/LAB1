#include "mylib/Platform.h"
#include <iostream>
#if MYLIB_PLATFORM_POSIX
#include <unistd.h>
#include <pthread.h>

 
namespace mylib {
    namespace platform {

        unsigned long getCurrentThreadId() {

            return (unsigned long)pthread_self();

        }
        void sleepMs(int milliseconds) {

            usleep(milliseconds * 1000);

        }

    }

}


#else
#error "This file should only be compiled for POSIX platforms"
#endif
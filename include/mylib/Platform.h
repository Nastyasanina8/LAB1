#pragma once

// Определяем платформу

#if defined(_WIN32) || defined(_WIN64)

    #define MYLIB_PLATFORM_WINDOWS 1

    #define MYLIB_PLATFORM_POSIX 0

    #ifdef _WIN64

        #define MYLIB_ARCH_X64 1

    #else

        #define MYLIB_ARCH_X86 1

    #endif

#elif defined(__APPLE__)

    #define MYLIB_PLATFORM_MACOS 1

    #define MYLIB_PLATFORM_POSIX 1

    #define MYLIB_PLATFORM_WINDOWS 0

#elif defined(__linux__)

    #define MYLIB_PLATFORM_LINUX 1

    #define MYLIB_PLATFORM_POSIX 1

    #define MYLIB_PLATFORM_WINDOWS 0

#else

    #error "Unsupported platform"

#endif

 

// Макросы для экспорта библиотеки

#if MYLIB_PLATFORM_WINDOWS

    // Для статической библиотеки всегда пустой макрос

    #define MYLIB_API

#else

    #define MYLIB_API  // Linux/macOS: тоже пустой

#endif
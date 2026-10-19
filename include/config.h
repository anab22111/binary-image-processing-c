#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

#define FILE_NAME "picture/picture.bin"

#define HEIGHT 5
#define WIDTH 5

#if HEIGHT <= 255 && WIDTH <= 255
    typedef uint_least8_t coord_t;
#elif  HEIGHT <= 65536 && WIDTH <= 65536
    typedef uint_least16_t coord_t;
#else 
    typedef uint_least32_t coord_t;
#endif

#if HEIGHT * WIDTH <= 255
    typedef uint_least8_t len_t;
    #define PRINT_LEN PRIuLEAST8
#elif HEIGHT * WIDTH <= 65535
    typedef uint_least16_t len_t;
    #define PRINT_LEN PRIuLEAST16
#else
    typedef uint_least32_t len_t;
    #define PRINT_LEN PRIuLEAST32
#endif

#endif
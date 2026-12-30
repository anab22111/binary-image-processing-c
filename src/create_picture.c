#include <stdio.h>
#include <assert.h>
#include <inttypes.h>
#include <stdlib.h>
#include <time.h>
#include "config.h"

static void create_bin_picture(){
    FILE* file;
    file = fopen(FILE_NAME, "wb");
    if (file == NULL)
    {
        printf("Couldn't open/create file %s", FILE_NAME);
        return;
    }

    size_t bytes = 0;


    /* uint_least8_t picture[HEIGHT][WIDTH] = 
    {
        {0, 0, 1, 1, 1},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {1, 1, 1, 0, 0}
    };

    bytes = fwrite(picture, sizeof(int_least8_t), HEIGHT * WIDTH, file);
    
 */

    for (int i = 0; i < HEIGHT*WIDTH; i++)
    {   
        uint_least8_t val = rand() % 2;

        bytes += fwrite(&val, sizeof(int_least8_t), 1, file);
    } 
    
    fclose(file);

    if (bytes != HEIGHT * WIDTH)
    {
        printf("File %s is too short.\n", FILE_NAME);
        return;
    }
}


int main(){
    create_bin_picture();

    return 0;
}
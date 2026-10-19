#include <stdio.h>
#include <assert.h>
#include<inttypes.h>
#include "config.h"

void create_bin_picture(){
    uint_least8_t picture[HEIGHT][WIDTH] = {
        {0, 0, 0, 0, 1},
        {1, 0, 0, 1, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 0, 0, 0},
        {1, 1, 1, 1, 1}
    };

    FILE* file;
    file = fopen(FILE_NAME, "wb");
    if(file == NULL){
        printf("Couldn't open/create file %s", FILE_NAME);
        return;
    }

    size_t bytes = fwrite(picture, sizeof(int_least8_t), HEIGHT * WIDTH, file);
    fclose(file);

    if (bytes != HEIGHT * WIDTH){
        printf("File %s is too short.\n", FILE_NAME);
        return;
    }
}

int main(){
    create_bin_picture();
    return 0;
}
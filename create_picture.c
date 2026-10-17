#include <stdio.h>
#include <assert.h>
#include<inttypes.h>

#define HEIGHT 5
#define WIDTH 5
#define FILE_NAME "picture.bin"

void create_bin_picture(){
    int_least8_t picture[HEIGHT][WIDTH] = {
        {1, 1, 1, 1, 0},
        {0, 1, 0, 1, 0},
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
    assert(bytes == HEIGHT*WIDTH);
    fclose(file);
}

int main(){
    create_bin_picture();
    return 0;
}
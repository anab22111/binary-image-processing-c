#include "queue.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#define FILE_NAME "picture.bin"
#define HEIGHT 5
#define WIDTH 5

static int_least8_t picture[HEIGHT][WIDTH];
static int_least8_t checked[HEIGHT][WIDTH];
static int_least32_t max_len = 0;

void load_picture(){
    FILE* file;
    printf("Reading from file %s\n", FILE_NAME);

    file = fopen(FILE_NAME, "rb");
    if (file != NULL)
	{   
        size_t elements_read = fread(picture, sizeof(int_least8_t), HEIGHT*WIDTH, file);
        assert(elements_read == HEIGHT * WIDTH);
	}
}

int main(){
    load_picture();

    printf("Loaded picture: \n");

    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            printf("%d ", picture[i][j]);
        }
        printf("\n");
    }

    return 0;
}
// uint8 negde?
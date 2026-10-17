#include "queue.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

// mozda ovde extern?
#define FILE_NAME "picture.bin"
#define HEIGHT 5
#define WIDTH 5

// elements of queue
typedef struct pixel{
    int_least32_t x;
    int_least32_t y;      // x and y coordinates of pixel
}Pixel;

static int_least8_t picture[HEIGHT][WIDTH];
static int_least8_t visited[HEIGHT][WIDTH];
static int_least32_t max_len = 0;
static Queue queue;

void load_picture(){
    FILE* file;
    printf("Reading from file %s.\n", FILE_NAME);

    file = fopen(FILE_NAME, "rb");
    if (file != NULL)
	{   
        size_t elements_read = fread(picture, sizeof(int_least8_t), HEIGHT*WIDTH, file);
        assert(elements_read == HEIGHT * WIDTH);
	}

}

int_least32_t bfs(int x, int y){
    // initialize the lenght of the line
    int_least32_t line_len = 0;

    // initialize start pixel
    Pixel start_p = {x, y}; 

    // add pixel to queue
    bool res = push_queue(&queue, &start_p);

    // set pixel as visited
    visited[x][y] = 1;

    // is_empty?
    while(queue.num_of_elem != 0){
        // take first element from queue
        Pixel current_p;
        bool result = pop_queue(&queue, &current_p);
        // increase lenght
        line_len++;

        // check if neighbours are 1, not visited and inside matrix
        // if so, add to queue and mark as  visited
        for(int dx = -1; dx <= 1; dx++){
            for(int dy = -1; dy <= 1; dy++){
                if(dx == 0 && dy == 0) continue;     // skip current element

                int xx = current_p.x + dx;
                int yy = current_p.y + dy;
                
                if(xx < HEIGHT && xx >= 0 && yy < WIDTH && yy >= 0 && picture[xx][yy] == 1 && visited[xx][yy] == 0){
                    Pixel new_p = {xx, yy};
                    visited[xx][yy] = 1;
                    bool res = push_queue(&queue, &new_p);
                }
            }
        }
        
    }

    return line_len;
}

void find_longest_line(){

    // initialize checked matrix
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            visited[i][j] = 0;
        }
    }

    Pixel pixels[HEIGHT*WIDTH];
    // initialiye queue
    init_queue(&queue, pixels, sizeof(Pixel), HEIGHT*WIDTH);

    // go through all not visited pixels that are 1
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            if(visited[i][j] == 0 && picture[i][j] == 1){
                // start BFS on that pixel
                int_least32_t len = bfs(i, j);

                // when BFS finishes check if len is bigger then the ones before
                if(len > max_len){
                    max_len = len;
                }
            }
        }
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

    printf("Start picture processing...\n");

    find_longest_line();

    printf("\nLongest line is %d pixels long.\n", max_len);

    return 0;
}
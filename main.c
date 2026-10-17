#include "queue.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>

// mozda ovde extern?
#define FILE_NAME "picture.bin"
#define HEIGHT 5
#define WIDTH 5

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

void find_longest_line(){

    // initialize checked matrix
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            visited[i][j] = 0;
        }
    }

    // initialiye queue
    queue = init_queue(&queue);

    // go through all not visited pixels that are 1
    for(int i = 0; i < HEIGHT; i++){
        for(int j = 0; j < WIDTH; j++){
            if(visited[i][j] == 0 && picture[i][j] == 1){
                // start BFS on that pixel
                bfs(i, j);
            }
        }
    }
}

int bfs(int x, int y){
    // initialize the lenght of the line
    line_len = 0;

    // initialize start pixel
    Pixel start_p = {x, y}; 

    // add pixel to queue
    push_queue(&queue, start_p);
    // set pixel as visited
    visited[i][j] = 1;

    // is_empty?
    while(queue.num_of_elem != 0){
        // take first element from queue
        p1 = pop_queue(&queue);

        // check if neighbours are 1, not visited and inside matrix
        // if so, add to queue and mark as  visited

        if(picture[p1.x][p1.y + 1] == 1 && visited[p1.x][p1.y + 1] == 0){
            // assert? 
            Pixel new_p = {p.x, p.y + 1}
            push_queue(&queue, new_p);
        }

    }





    return line_len;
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

    return 0;
}
// uint8 negde?
// Rule 6.1 (required): The plain char type shall be used only for the storage
// and use of character values. da li int_least8_t spada u to??

for(){

    /* 
    1. uzmi element iz picture
    2. proveri da li je obidjen da li je checked
    3. ukoliko nije checked obradi ga
    4. proveri da li je jedan -> dodaj u red
    5. ukoliko nije jedan preksoci ga i oznaci kao posecenog
    6. ukoliko je 1, proveri njegove susede, +1, +WIDTH, +WIDTH+1
    
    
    
    */


}
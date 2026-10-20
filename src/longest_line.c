#include "line.h"
#include <assert.h>

// elements of queue
typedef struct pixel{
    coord_t x;
    coord_t y;      // x and y coordinates of pixel
}Pixel;

len_t find_longest_line(uint_least8_t picture[][WIDTH], uint_least8_t visited[][WIDTH]){
    // initialize checked matrix
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            visited[i][j] = 0;
        }
    }

    static Pixel pixels[HEIGHT*WIDTH];
    Queue queue;
    init_queue(&queue, pixels, sizeof(Pixel), HEIGHT*WIDTH);

    len_t best = 0;

    // go through all not visited pixels that are 1
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if (visited[i][j] == 0 && picture[i][j] == 1)
            {

                // start BFS on that pixel

                // initialize the lenght of the line
                len_t line_len = 0;

                // initialize start pixel
                Pixel start_p = {i, j}; 

                // add pixel to queue
                bool result = push_queue(&queue, &start_p);
                assert(result);

                // set pixel as visited
                visited[i][j] = 1;

                // is_empty?
                while (!is_empty(&queue))
                {
                    // take first element from queue
                    Pixel current_p;
                    result = pop_queue(&queue, &current_p);
                    assert(result);
                    // increase lenght
                    line_len++;

                    // check if neighbours are 1, not visited and inside matrix
                    // if so, add to queue and mark as  visited
                    for (int dx = -1; dx <= 1; dx++)
                    {
                        for (int dy = -1; dy <= 1; dy++)
                        {
                            if (dx == 0 && dy == 0) continue;     // skip current element

                            int row = current_p.x + dx;
                            int col = current_p.y + dy;
                            
                            if (row < HEIGHT && row >= 0 && col < WIDTH && col >= 0 && picture[row][col] == 1 && visited[row][col] == 0)
                            {
                                Pixel new_p = {row, col};
                                visited[row][col] = 1;
                                result = push_queue(&queue, &new_p);
                                assert(result);
                            }
                        }
                    }
                    
                }

                // when BFS finishes check if len is bigger then the ones before
                if (line_len > best) best = line_len;
            }
        }
    }

    return best;
}
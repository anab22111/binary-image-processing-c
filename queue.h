#ifndef QUEUE_H
#define QUEUE_H

#include <inttypes.h>
#include <stdbool.h>

#define MAX_QUEUE_LEN 10000

// elements of queue
typedef struct pixel{
    int_least32_t x;
    int_least32_t y;      // x and y coordinates of pixel
    int_least8_t length;   
}Pixel;

typedef struct queue{
    Pixel pixels[MAX_QUEUE_LEN];
    int_least32_t head;
    int_least32_t tail;
    int_least32_t num_of_elem;
    //int_least32_t max_len;  ????
}Queue;

Queue init_queue(Queue* q);
void push_queue(Queue* q, Pixel p);
Pixel pop_queue(Queue* q);
bool is_empty(Queue *q);

#endif

// bool norm u c23?
// pakovanje struktura??
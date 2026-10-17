#ifndef QUEUE_H
#define QUEUE_H

#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

#define MAX_QUEUE_LEN 10000

typedef struct queue{
    unsigned char* buffer;
    size_t elem_size;
    size_t head;
    size_t tail;
    size_t capacity;
    size_t num_of_elem;
}Queue;

void init_queue(Queue* q, void* buf, size_t elem_size, size_t capacity);
bool push_queue(Queue* q, const void* elem);
bool pop_queue(Queue* q, void* elem);
bool is_empty(const Queue *q);

#endif

// bool norm u c23?
// pakovanje struktura??
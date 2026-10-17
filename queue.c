// Napraviti modul koji predstavlja red. MOdul izvesti kao staticku biblioteku.

#include "queue.h"
#include <assert.h>
#include <stdio.h>

void init_queue(Queue* q){

    // at the beginning queue is empty
    q->head = 0;
    q->tail = 0;
    q->num_of_elem = 0;
}

void push_queue(Queue* q, Pixel p){
    assert(q->num_of_elem < MAX_QUEUE_LEN);

    // push element at tail postition 
    (q->pixels)[q->tail] = p;

    // increase tail and increase num of elements in queue
    q->tail = (q->tail + 1) % MAX_QUEUE_LEN;
    q->num_of_elem++;   
    printf("ubacen el (%d, %d), br el:  %d\n", p.x, p.y, q->num_of_elem); 
}

Pixel pop_queue(Queue* q){
    assert(q->num_of_elem > 0);
    // take element from head position
    Pixel p;
    p = (q->pixels)[q->head];

    // increase head and decrease num of elems in queue
    q->head = (q->head + 1) % MAX_QUEUE_LEN;
    q->num_of_elem--;

    return p;
}

// da li je potrebno??
bool is_empty(Queue *q){
    bool empty = false;
    if (q->num_of_elem == 0){
        empty = true;
    }
    return empty;
}
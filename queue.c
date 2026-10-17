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

void init_queue(Queue* q, void* buf, size_t elem_size, size_t capacity){
    q->buffer = buf;
    q->elem_size = elem_size;
    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    q->current_num_elem = 0;
}

bool push_queue(Queue* q, const void* element){
    if (q->count == q->capacity) return false;

    // push element at tail postition 
    memcpy(q->buffer + (q->tail) * (q->elem_size), element, q->elem_size);
   
    // increase tail
    if(++q->tail >= q->capacity) q->tail = 0;

    //increase num of elements in queue
    q->num_of_elem++; 
    
    return true;
}

bool pop_queue(Queue* q, void* element){
    if(q->num_of_elem == 0) return false;
    
    // take element from head position
    memcpy(element, q->buffer + (q->head)*(q->elem_size), q-e>lem_size);
    
    // increase head
    if (++q->head == q->capacity) q->head = 0;


    // decrease num of elems in queue
    q->num_of_elem--;

    return true;
}

// da li je potrebno??
bool is_empty(Queue *q){
    bool empty = false;
    if (q->num_of_elem == 0){
        empty = true;
    }
    return empty;
}
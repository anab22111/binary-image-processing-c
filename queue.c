// Napraviti modul koji predstavlja red. MOdul izvesti kao staticku biblioteku.
#include "queue.h"
#include <string.h>
#include <assert.h>

void init_queue(Queue* q, void* buf, size_t elem_size, size_t capacity){
    assert(q != NULL);
    assert(buf != NULL);
    assert(elem_size > 0);
    assert(capacity > 0);

    q->buffer = buf;
    q->elem_size = elem_size;
    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    q->num_of_elem = 0;
}

bool push_queue(Queue* q, const void* element){
    assert(q != NULL);
    assert(element != NULL);
    
    if (q->num_of_elem == q->capacity) return false;

    // push element at tail postition 
    memcpy(q->buffer + (q->tail) * (q->elem_size), element, q->elem_size);
   
    // increase tail
    if(++q->tail >= q->capacity) q->tail = 0;

    //increase num of elements in queue
    q->num_of_elem++; 
    
    return true;
}

bool pop_queue(Queue* q, void* element){
    assert(q != NULL);
    assert(element != NULL);

    if(q->num_of_elem == 0) return false;

    // take element from head position
    memcpy(element, q->buffer + (q->head)*(q->elem_size), q->elem_size);
    
    // increase head
    if (++q->head == q->capacity) q->head = 0;

    // decrease num of elems in queue
    q->num_of_elem--;

    return true;
}

bool is_empty(const Queue *q){
    return q->num_of_elem == 0;
}
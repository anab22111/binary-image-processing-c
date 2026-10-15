// napraviti modul koji predstavlja red. MOdul izvesti kao staticku biblioteku

#include "queue.h"

Queue init_queue(Queue* q){

    // at the beginning queue is empty
    q->head = 0;
    q->tail = 0;
    q->num_of_elem = 0;

    return *q;
}



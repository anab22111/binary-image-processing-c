// napraviti modul koji predstavlja red. MOdul izvesti kao staticku biblioteku

#include "queue.h"

Queue init_queue(Queue* q){

    // at the beginning queue is empty
    q->head = 0;
    q->tail = 0;
    q->num_of_elem = 0;

    return *q;
}

void push_queue(Queue* q, Pixel p){
    // provera da li je pun red?

    // push element at tail postition 
    (q->pixels)[q->tail] = p;

    // increase tail and increase num of elements in queue
    q->tail = (q->tail + 1) % MAX_QUEUE_LEN;
    q->num_of_elem++;    
}

Pixel pop_queue(Queue* q){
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

int main(){
    return 0;
}

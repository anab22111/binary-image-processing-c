#include "queue.h"
#include <stdio.h>
#define LEN 5

int main(){
    char nums[LEN];
    char cnt = 'a';
    Queue q;
    bool res;
    
    init_queue(&q, nums, sizeof(char), LEN);

    res = pop_queue(&q, &cnt);

    if (!res)
    {
        printf("Queue is empty, there are no elements in it.\n");
    }
    
    printf("Push a, b, d, d, d into queue.\n");
    res = push_queue(&q, &cnt);
    cnt = 'b';
    for (int i = 0; i < 4; i++)
    {
        res = push_queue(&q, &cnt);
        cnt = 'd';
    }

    res = pop_queue(&q, &cnt);

    cnt = 'c';

    res = push_queue(&q, &cnt);

    printf("Queue: ");
    for (int i = 0; i < q.num_of_elem; i++)
    {
        printf("%c ", q.buffer[i]);
    }

    printf("\nFirst element in queue: %c\n", q.buffer[q.head]);

    res = pop_queue(&q, &cnt);
    res = pop_queue(&q, &cnt);
    res = pop_queue(&q, &cnt);
    res = pop_queue(&q, &cnt);
    res = pop_queue(&q, &cnt);

    printf("After taking all the elements number of elements in queue is: %zu \n", q.num_of_elem);
    cnt = 'd';

    for (int i = 0; i < LEN; i++)
    {
        res = push_queue(&q, &cnt);
    }

    printf("Queue: ");
    for (int i = 0; i < q.num_of_elem; i++)
    {
        printf("%c ", q.buffer[i]);
    }

    return 0;
}
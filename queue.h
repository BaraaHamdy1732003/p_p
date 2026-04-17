#ifndef _QUEUE_H
#define _QUEUE_H

#include <stddef.h>
#include <pthread.h>

struct queue
{
    int *items;
    size_t capacity;
    size_t max_count;
    size_t count;
    size_t head;
    size_t tail;
    pthread_mutex_t mutex;
    pthread_cond_t enqueue_cond;
    pthread_cond_t dequeue_cond;
};

void queue_init(struct queue *queue, size_t capacity, size_t max_count);
void queue_enqueue(struct queue *queue, int item);
int queue_dequeue(struct queue *queue);

#endif // _QUEUE_H

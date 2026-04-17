#include "queue.h"
#include "util.h"
#include <pthread.h>

#define QUEUE_DEFAULT_CAPACITY 32
#define QUEUE_DEFAULT_MAX_COUNT (2 << 20) // 1'048'576

void queue_init(struct queue *queue, size_t capacity, size_t max_count)
{
    queue->capacity = capacity == 0
        ? QUEUE_DEFAULT_CAPACITY
        : capacity;

    queue->items = newarr(int, queue->capacity);

    queue->max_count = max_count == 0
        ? QUEUE_DEFAULT_MAX_COUNT
        : max_count;

    pthread_mutex_init(&queue->mutex, nullptr);

    pthread_cond_init(&queue->enqueue_cond, nullptr);
    pthread_cond_init(&queue->dequeue_cond, nullptr);
}

void queue_expand(struct queue *queue)
{
    const size_t new_capacity = queue->capacity * 2;
    queue->items = resize(queue->items, int, new_capacity);

    for (size_t i = 0; i < queue->tail; i++)
    {
        queue->items[i + queue->capacity] = queue->items[i];
    }

    queue->tail += queue->capacity;
    queue->capacity = new_capacity;
}

static inline void queue_move_next(struct queue *queue, size_t *index)
{
    size_t temp = *index + 1;

    if (temp == queue->capacity)
        temp = 0;

    *index = temp;
}

void queue_enqueue(struct queue *queue, int item)
{
    pthread_mutex_lock(&queue->mutex);

    while (queue->count == queue->max_count)
    {
        pthread_cond_wait(&queue->enqueue_cond, &queue->mutex);
    }

    if (queue->count == queue->capacity)
        queue_expand(queue);

    queue->items[queue->tail] = item;
    queue_move_next(queue, &queue->tail);
    queue->count++;

    pthread_cond_signal(&queue->dequeue_cond);
    pthread_mutex_unlock(&queue->mutex);
}

int queue_dequeue(struct queue *queue)
{
    pthread_mutex_lock(&queue->mutex);

    while (queue->count == 0)
    {
        pthread_cond_wait(&queue->dequeue_cond, &queue->mutex);
    }

    int removed = queue->items[queue->head];
    queue_move_next(queue, &queue->head);
    queue->count--;

    pthread_cond_signal(&queue->dequeue_cond);
    pthread_mutex_unlock(&queue->mutex);

    return removed;
}

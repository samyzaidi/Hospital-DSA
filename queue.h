#ifndef QUEUE_H
#define QUEUE_H

#include "patient.h"

typedef struct {
    Patient* front;
    Patient* rear;
} Queue;

void initQueue(Queue* q);
void enqueue(Queue* q, Patient* p);
Patient* dequeue(Queue* q);
void displayQueue(Queue* q);

#endif

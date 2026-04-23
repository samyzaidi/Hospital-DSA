#include <stdio.h>
#include "queue.h"

void printLine();

void initQueue(Queue* q) {
    q->front = q->rear = NULL;
}

void enqueue(Queue* q, Patient* p) {
    p->next = NULL;

    if (!q->rear) {
        q->front = q->rear = p;
    } else {
        q->rear->next = p;
        q->rear = p;
    }
}

Patient* dequeue(Queue* q) {
    if (!q->front) return NULL;

    Patient* temp = q->front;
    q->front = q->front->next;

    if (!q->front)
        q->rear = NULL;

    return temp;
}

void displayQueue(Queue* q) {
    Patient* temp = q->front;

    if (!temp) {
        printf("Queue is empty.\n");
        return;
    }

    printf("\n--- WAITING QUEUE ---\n");
    printLine();

    while (temp) {
        printf("Ticket: %-3d | %-10s %-10s | Age: %d\n",
               temp->ticketNumber,
               temp->firstName,
               temp->lastName,
               temp->age);
        temp = temp->next;
    }
}

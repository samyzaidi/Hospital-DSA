#include <stdio.h>
#include "observation.h"

void printLine();

void addToObservation(Patient** head, Patient* p) {
    p->next = *head;
    *head = p;
}

Patient* removeFromObservation(Patient** head, int id) {
    Patient *temp = *head, *prev = NULL;

    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) return NULL;

    if (!prev)
        *head = temp->next;
    else
        prev->next = temp->next;

    return temp;
}

void displayObservation(Patient* head) {
    if (!head) {
        printf("No patients in observation.\n");
        return;
    }

    printf("\n--- OBSERVATION ---\n");
    printLine();

    while (head) {
        printf("ID: %-3d | %-10s %-10s\n",
               head->id,
               head->firstName,
               head->lastName);
        head = head->next;
    }
}

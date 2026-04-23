#ifndef OBSERVATION_H
#define OBSERVATION_H

#include "patient.h"

void addToObservation(Patient** head, Patient* p);
Patient* removeFromObservation(Patient** head, int id);
void displayObservation(Patient* head);

#endif

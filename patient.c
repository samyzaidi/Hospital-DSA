#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "patient.h"

// functions defined in main
int getInt(const char* msg);
void getString(const char* msg, char* str);

Patient* createPatient() {
    Patient* p = (Patient*)malloc(sizeof(Patient));

    p->id = getInt("ID: ");
    getString("First Name: ", p->firstName);
    getString("Last Name: ", p->lastName);
    p->age = getInt("Age: ");

    strcpy(p->status, "waiting");
    strcpy(p->department, "none");

    p->next = NULL;

    return p;
}

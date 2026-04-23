#ifndef PATIENT_H
#define PATIENT_H

typedef struct Patient {
    int id;
    char firstName[50];
    char lastName[50];
    int age;
    int ticketNumber;

    char status[30];
    char department[50];

    struct Patient* next;
} Patient;

Patient* createPatient();

#endif

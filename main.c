#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "patient.h"
#include "queue.h"
#include "observation.h"
#include "file.h"

int ticketCounter = 1;

/* ---------- UI ---------- */
void clearScreen() {
    system("cls"); // use "clear" on Linux
}

void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

void printLine() {
    printf("========================================\n");
}

void printHeader(const char* title) {
    printLine();
    printf("   %s\n", title);
    printLine();
}

void showMenu() {
    printHeader("EMERGENCY MANAGEMENT SYSTEM");

    printf("1. Register patient\n");
    printf("2. Call next patient\n");
    printf("3. Discharge patient\n");
    printf("4. Add to observation\n");
    printf("5. Release from observation\n");
    printf("6. Refer patient\n");
    printf("7. Display queue & observation\n");
    printf("8. View history\n");
    printf("0. Exit\n");

    printLine();
}

/* ---------- INPUT ---------- */
int getInt(const char* msg) {
    int value;
    char ch;

    while (1) {
        printf("%s", msg);

        if (scanf("%d", &value) == 1)
            return value;

        printf("Invalid input. Enter a number.\n");

        while ((ch = getchar()) != '\n');
    }
}

void getString(const char* msg, char* str) {
    printf("%s", msg);
    scanf("%s", str);
}

/* ---------- MAIN ---------- */
int main() {
    Queue q;
    initQueue(&q);

    Patient* observationList = NULL;
    Patient* current = NULL;

    int choice;

    while (1) {
        clearScreen();
        showMenu();

        choice = getInt("Choice: ");

        if (choice == 0) break;

        switch (choice) {

        case 1: {
            Patient* p = createPatient();
            p->ticketNumber = ticketCounter++;
            enqueue(&q, p);
            printf("Patient added (Ticket %d)\n", p->ticketNumber);
            break;
        }

        case 2:
            current = dequeue(&q);
            if (!current) {
                printf("No patients in queue.\n");
            } else {
                strcpy(current->status, "in_consultation");
                printf("Now serving: %s %s\n",
                       current->firstName,
                       current->lastName);
            }
            break;

        case 3:
            if (!current) {
                printf("No active patient.\n");
                break;
            }
            strcpy(current->status, "discharged");
            saveToHistory(current);
            free(current);
            current = NULL;
            printf("Patient discharged.\n");
            break;

        case 4:
            if (!current) {
                printf("No active patient.\n");
                break;
            }
            strcpy(current->status, "observation");
            addToObservation(&observationList, current);
            current = NULL;
            printf("Moved to observation.\n");
            break;

        case 5: {
            int id = getInt("Enter patient ID: ");
            Patient* p = removeFromObservation(&observationList, id);

            if (!p) {
                printf("Patient not found.\n");
            } else {
                strcpy(p->status, "discharged");
                saveToHistory(p);
                free(p);
                printf("Patient released.\n");
            }
            break;
        }

        case 6:
            if (!current) {
                printf("No active patient.\n");
                break;
            }

            getString("Enter department: ", current->department);
            strcpy(current->status, "referred");

            saveToHistory(current);
            free(current);
            current = NULL;

            printf("Patient referred.\n");
            break;

        case 7:
            displayQueue(&q);
            displayObservation(observationList);
            break;

        case 8:
            displayHistory();
            break;

        default:
            printf("Invalid choice.\n");
        }

        pauseScreen();
    }

    return 0;
}

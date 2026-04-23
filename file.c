#include <stdio.h>
#include "file.h"

void printLine();

void saveToHistory(Patient* p) {
    FILE* f = fopen("history.txt", "a");
    if (!f) return;

    fprintf(f, "ID:%d | %s %s | Age:%d | Status:%s | Dept:%s\n",
            p->id,
            p->firstName,
            p->lastName,
            p->age,
            p->status,
            p->department);

    fclose(f);
}

void displayHistory() {
    FILE* f = fopen("history.txt", "r");
    char line[200];

    if (!f) {
        printf("No history found.\n");
        return;
    }

    printf("\n--- HISTORY ---\n");
    printLine();

    while (fgets(line, sizeof(line), f)) {
        printf("%s", line);
    }

    fclose(f);
}

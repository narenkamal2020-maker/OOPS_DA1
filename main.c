/*
Hospital Patient System (Final Stable WASM Version)
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <emscripten/emscripten.h>

struct Patient {
    int id;
    char name[50];
    int age;
    char phone[15];
};

struct Visit {
    int pid;
    char date[20];
    char diagnosis[100];
    char prescription[100];
};

EMSCRIPTEN_KEEPALIVE
void handleChoice(int ch, int id, char* name, int age, char* phone,
                  char* date, char* diagnosis, char* prescription) {

    FILE *f;
    struct Patient p;
    struct Visit v;
    int found = 0;

    switch(ch) {

        case 1: // Add Patient
            if(age <= 0 || age > 120) {
                printf("Error: Invalid age\n");
                return;
            }

            f = fopen("patients.txt", "a");
            if(!f) { printf("File error\n"); return; }

            fprintf(f, "%d %s %d %s\n", id, name, age, phone);
            fclose(f);

            printf("Patient Registered Successfully\n");
            break;

        case 2: // Add Visit
            f = fopen("visits.txt", "a");
            if(!f) { printf("File error\n"); return; }

            fprintf(f, "%d %s %s %s\n", id, date, diagnosis, prescription);
            fclose(f);

            printf("Visit Added Successfully\n");
            break;

        case 3: // Search Patient
            f = fopen("patients.txt", "r");
            if(!f) { printf("No records\n"); return; }

            while(fscanf(f, "%d %s %d %s", &p.id, p.name, &p.age, p.phone) != EOF) {
                if(p.id == id) {
                    printf("ID:%d Name:%s Age:%d Phone:%s\n", p.id, p.name, p.age, p.phone);
                    found = 1;
                    break;
                }
            }
            fclose(f);

            if(!found) printf("Patient not found\n");
            break;

        case 4: // Show Visits
            f = fopen("visits.txt", "r");
            if(!f) { printf("No visit records\n"); return; }

            while(fscanf(f, "%d %s %s %s", &v.pid, v.date, v.diagnosis, v.prescription) != EOF) {
                if(v.pid == id) {
                    printf("Date:%s Diagnosis:%s Prescription:%s\n",
                           v.date, v.diagnosis, v.prescription);
                    found = 1;
                }
            }
            fclose(f);

            if(!found) printf("No visits found\n");
            break;

        case 5: { // Count Visits
            int count[1000] = {0}, max = 0, maxId = -1;

            f = fopen("visits.txt", "r");
            if(!f) { printf("No data\n"); return; }

            while(fscanf(f, "%d %s %s %s", &v.pid, v.date, v.diagnosis, v.prescription) != EOF) {
                count[v.pid]++;
            }
            fclose(f);

            for(int i=0;i<1000;i++) {
                if(count[i] > 0) {
                    printf("Patient %d -> %d visits\n", i, count[i]);
                    if(count[i] > max) {
                        max = count[i];
                        maxId = i;
                    }
                }
            }

            if(maxId != -1)
                printf("Frequent Visitor: %d (%d visits)\n", maxId, max);

            break;
        }

        default:
            printf("Invalid choice\n");
    }
}
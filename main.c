#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "patient.h"
#include "doctor.h"
#include "admin.h"

int main() {
    srand((unsigned)time(NULL));
    loadDoctorsFromFile();

    int choice;
    do {
        printf("\n1. Patient Login / Register\n");
        printf("2. Doctor Login\n");
        printf("3. Admin Login\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) patientInterface();
        else if (choice == 2) doctorLogin();
        else if (choice == 3) adminLogin();
        else if (choice == 4) printf("Exiting...\n");
        else printf("Invalid choice\n");

    } while (choice != 4);

    saveDoctorsToFile();
    return 0;
}

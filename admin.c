#include <stdio.h>
#include <string.h>
#include "admin.h"
#include "patient.h"
#include "doctor.h"
#include "utils.h"

static void getAdminPassword(char *buffer) {
    FILE *fp = fopen("admin.txt", "r");
    if (!fp) {
        fp = fopen("admin.txt", "w");
        if (!fp) {
            printf("Error creating admin.txt\n");
            strcpy(buffer, "Admin@123");
            return;
        }
        fprintf(fp, "Admin@123");
        fclose(fp);
        strcpy(buffer, "Admin@123");
    } else {
        fscanf(fp, "%49s", buffer);
        fclose(fp);
    }
}

static void viewAllPatients() {
    FILE *fp = fopen("patients.txt", "r");
    if (!fp) {
        printf("\nNo patient records found.\n");
        return;
    }

    char line[1024];
    int count = 0;

    printf("\n================ ALL PATIENTS ================\n");
    while (fgets(line, sizeof(line), fp)) {
        char pid[20], password[20], name[50], dob[15], gender[10], blood[5],
             contact[15], email[50], address[100], medHistory[100], symptoms[100],
             medications[100], doctor[50], appointment[15], emergencyName[50],
             emergencyNumber[15];
        int age;

        int n = sscanf(line,
            "%19[^\t]\t%19[^\t]\t%49[^\t]\t%d\t%14[^\t]\t%9[^\t]\t%4[^\t]\t%14[^\t]\t%49[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t%49[^\t]\t%14[^\t]\t%49[^\t]\t%49[^\t]\t%14[^\n]",
            pid, password, name, &age, dob, gender, blood, contact, email,
            address, medHistory, symptoms, medications, doctor, appointment,
            emergencyName, emergencyNumber);

        if (n == 17) {
            count++;
            printf("\nPatient #%d\n", count);
            printf("ID: %s\nName: %s\nAge: %d\nGender: %s\nBlood: %s\nContact: %s\n",
                   pid, name, age, gender, blood, contact);
            printf("Doctor: %s | Appointment: %s\n", doctor, appointment);
        }
    }
    fclose(fp);

    if (count == 0)
        printf("\nNo patient records found.\n");
}

static void searchPatientByID() {
    char searchID[20];
    printf("\nEnter Patient ID to search: ");
    scanf("%19s", searchID);

    FILE *fp = fopen("patients.txt", "r");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }

    Patient p;
    int found = 0;

    while (fscanf(fp,
        "%9[^\t]\t%19[^\t]\t%49[^\t]\t%d\t%14[^\t]\t%9[^\t]\t%4[^\t]\t%14[^\t]\t%49[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t%49[^\t]\t%14[^\t]\t%49[^\t]\t%49[^\t]\t%14[^\n]\n",
        p.patientID, p.password, p.fullName, &p.age, p.dob, p.gender,
        p.bloodGroup, p.contact, p.email, p.address, p.medicalHistory,
        p.currentSymptoms, p.currentMedications, p.doctorAssigned,
        p.appointmentDate, p.emergencyContactName, p.emergencyContactNumber) == 17)
    {
        if (strcmp(p.patientID, searchID) == 0) {
            found = 1;
            printf("\n===== PATIENT FOUND =====\n");
            printf("ID: %s\nName: %s\nAge: %d\nGender: %s\nContact: %s\n",
                   p.patientID, p.fullName, p.age, p.gender, p.contact);
            printf("Doctor: %s | Appointment: %s\n",
                   p.doctorAssigned, p.appointmentDate);
            break;
        }
    }

    if (!found)
        printf("\nNo patient found with ID: %s\n", searchID);

    fclose(fp);
}

static void deletePatientRecord() {
    char deleteID[20];
    printf("\nEnter Patient ID to delete: ");
    scanf("%19s", deleteID);

    FILE *fp = fopen("patients.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!fp || !temp) {
        printf("Error opening file.\n");
        return;
    }

    Patient p;
    int found = 0;

    while (fscanf(fp,
        "%9[^\t]\t%19[^\t]\t%49[^\t]\t%d\t%14[^\t]\t%9[^\t]\t%4[^\t]\t%14[^\t]\t%49[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t%49[^\t]\t%14[^\t]\t%49[^\t]\t%49[^\t]\t%14[^\n]\n",
        p.patientID, p.password, p.fullName, &p.age, p.dob, p.gender,
        p.bloodGroup, p.contact, p.email, p.address, p.medicalHistory,
        p.currentSymptoms, p.currentMedications, p.doctorAssigned,
        p.appointmentDate, p.emergencyContactName, p.emergencyContactNumber) == 17)
    {
        if (strcmp(p.patientID, deleteID) == 0) {
            found = 1;
            printf("\nRecord deleted for Patient ID: %s\n", deleteID);
            continue;
        }

        fprintf(temp,
            "%s\t%s\t%s\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n",
            p.patientID, p.password, p.fullName, p.age, p.dob, p.gender,
            p.bloodGroup, p.contact, p.email, p.address, p.medicalHistory,
            p.currentSymptoms, p.currentMedications, p.doctorAssigned,
            p.appointmentDate, p.emergencyContactName, p.emergencyContactNumber);
    }

    fclose(fp);
    fclose(temp);
    remove("patients.txt");
    rename("temp.txt", "patients.txt");

    if (!found)
        printf("\nNo patient found with ID: %s\n", deleteID);
}

static void changeAdminPassword() {
    char oldPass[50], newPass[50], confirmPass[50], savedPass[50];
    getAdminPassword(savedPass);

    printf("\nEnter Old Admin Password: ");
    scanf("%49s", oldPass);

    if (strcmp(oldPass, savedPass) != 0) {
        printf("\nIncorrect old password!\n");
        return;
    }

    printf("Enter New Password: ");
    scanf("%49s", newPass);
    printf("Confirm New Password: ");
    scanf("%49s", confirmPass);

    if (strcmp(newPass, confirmPass) != 0) {
        printf("\nPasswords do not match!\n");
        return;
    }

    FILE *fp = fopen("admin.txt", "w");
    if (!fp) {
        printf("Error opening admin.txt\n");
        return;
    }
    fprintf(fp, "%s", newPass);
    fclose(fp);

    printf("\nAdmin password changed successfully!\n");
}

void adminInterface() {
    int choice;
    do {
        printf("\n================ ADMIN PORTAL ================\n");
        printf("1. View All Patients\n");
        printf("2. Search Patient by ID\n");
        printf("3. Update Patient Record\n");
        printf("4. Delete Patient Record\n");
        printf("5. Manage Doctors Module\n");
        printf("6. Change Admin Password\n");
        printf("7. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: viewAllPatients(); break;
            case 2: searchPatientByID(); break;
            case 3: updatePatientRecord(); break;
            case 4: deletePatientRecord(); break;
            case 5: doctorModule(); break;
            case 6: changeAdminPassword(); break;
            case 7: return;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 7);
}

void adminLogin() {
    char savedPass[50];
    getAdminPassword(savedPass);

    char inputPass[50];
    int attempts = 3;

    while (attempts > 0) {
        printf("\n================ ADMIN LOGIN ================\n");
        printf("Enter Admin Password: ");
        scanf("%49s", inputPass);

        if (strcmp(inputPass, savedPass) == 0) {
            printf("\nLogin Successful!\n");
            adminInterface();
            return;
        } else {
            attempts--;
            printf("\nIncorrect Password! Attempts left: %d\n", attempts);
        }
    }
    printf("\nReturning to main menu...\n");
}
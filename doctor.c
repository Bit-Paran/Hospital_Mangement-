#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "doctor.h"
#include "utils.h"
#include "patient.h"

Doctor *doctorHead = NULL;

void saveDoctorsToFile() {
    FILE *fp = fopen("doctorData.txt", "w");
    if (!fp) {
        printf("Error opening doctorData.txt\n");
        return;
    }

    Doctor *temp = doctorHead;
    while (temp) {
        fprintf(fp, "%d|%s|%s|%s|%s|%d|%s|%s|%d|%d\n",
                temp->id, temp->password, temp->name, temp->specialization,
                temp->phone, temp->experience,
                temp->email, temp->availableDays, temp->startHour, temp->endHour);
        temp = temp->next;
    }

    fclose(fp);
}

void loadDoctorsFromFile() {
    FILE *fp = fopen("doctorData.txt", "r");
    if (!fp) return;

    Doctor *newDoc;
    char line[512];

    while (fgets(line, sizeof(line), fp)) {
        newDoc = (Doctor*)malloc(sizeof(Doctor));
        if (!newDoc) break;

        int n = sscanf(line,
                       "%d|%19[^|]|%99[^|]|%99[^|]|%19[^|]|%d|%99[^|]|%99[^|]|%d|%d",
                       &newDoc->id,
                       newDoc->password,
                       newDoc->name,
                       newDoc->specialization,
                       newDoc->phone,
                       &newDoc->experience,
                       newDoc->email,
                       newDoc->availableDays,
                       &newDoc->startHour,
                       &newDoc->endHour);

        if (n != 10) {
            free(newDoc);
            continue;
        }
        newDoc->next = doctorHead;
        doctorHead = newDoc;
    }
    fclose(fp);
}

Doctor* findDoctorById(int id) {
    Doctor *temp = doctorHead;
    while (temp) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

static void updateDoctorTiming(Doctor *doc) {
    printf("\nCurrent Days: %s\n", doc->availableDays);
    printf("Current slot hours: %d to %d\n", doc->startHour, doc->endHour);

    printf("Enter Updated Days: ");
    fgets(doc->availableDays, 100, stdin);
    doc->availableDays[strcspn(doc->availableDays, "\n")] = '\0';

    printf("Enter New Start Hour: ");
    scanf("%d", &doc->startHour);
    printf("Enter New End Hour: ");
    scanf("%d", &doc->endHour);
    clearInputBuffer();

    saveDoctorsToFile();
    printf("\nWeekly timings updated.\n");
}

void addDoctor() {
    Doctor *newDoc = (Doctor*)malloc(sizeof(Doctor));
    if (!newDoc) {
        printf("Memory error\n");
        return;
    }

    printf("\nEnter Doctor ID: ");
    scanf("%d", &newDoc->id);
    clearInputBuffer();

    printf("Set Doctor Password: ");
    fgets(newDoc->password, 20, stdin);
    newDoc->password[strcspn(newDoc->password, "\n")] = '\0';

    printf("Enter Name: ");
    fgets(newDoc->name, 100, stdin);
    newDoc->name[strcspn(newDoc->name, "\n")] = '\0';

    printf("Enter Specialization: ");
    fgets(newDoc->specialization, 100, stdin);
    newDoc->specialization[strcspn(newDoc->specialization, "\n")] = '\0';

    // PHONE VALIDATION
    do {
        printf("Enter Phone Number (10 digits): ");
        fgets(newDoc->phone, 20, stdin);
        newDoc->phone[strcspn(newDoc->phone, "\n")] = '\0';
        if (!isValidPhone(newDoc->phone))
            printf("Invalid phone! Must be exactly 10 digits.\n");
    } while (!isValidPhone(newDoc->phone));

    // EMAIL VALIDATION
    do {
        printf("Enter Email ID: ");
        fgets(newDoc->email, 100, stdin);
        newDoc->email[strcspn(newDoc->email, "\n")] = '\0';
        if (!isValidEmail(newDoc->email))
            printf("Invalid email! Must contain '@'.\n");
    } while (!isValidEmail(newDoc->email));

    printf("Enter Years of Experience: ");
    scanf("%d", &newDoc->experience);
    clearInputBuffer();

    printf("Enter Available Days (e.g. Mon-Fri): ");
    fgets(newDoc->availableDays, 100, stdin);
    newDoc->availableDays[strcspn(newDoc->availableDays, "\n")] = '\0';

    printf("Enter Slot Start Hour (24-hr, e.g. 9): ");
    scanf("%d", &newDoc->startHour);
    printf("Enter Slot End Hour (24-hr, e.g. 13 for 9-13): ");
    scanf("%d", &newDoc->endHour);
    clearInputBuffer();

    newDoc->next = doctorHead;
    doctorHead = newDoc;

    saveDoctorsToFile();
    printf("\nDoctor record added.\n");
}

void viewDoctors() {
    Doctor *temp = doctorHead;
    if (!temp) {
        printf("\nNo doctor records.\n");
        return;
    }

    printf("\n================ DOCTOR DETAILS ================\n");
    while (temp) {
        printf("ID: %d\n", temp->id);
        printf("Name: %s\n", temp->name);
        printf("Spec: %s\n", temp->specialization);
        printf("Phone: %s\n", temp->phone);
        printf("Email: %s\n", temp->email);
        printf("Exp: %d years\n", temp->experience);
        printf("Days: %s\n", temp->availableDays);
        printf("Slot Hours: %d to %d\n", temp->startHour, temp->endHour);
        printf("------------------------------------------------\n");
        temp = temp->next;
    }
}

void updateDoctor() {
    int id, choice;
    printf("\nEnter Doctor ID to Update: ");
    scanf("%d", &id);
    clearInputBuffer();

    Doctor *temp = findDoctorById(id);
    if (!temp) {
        printf("\nDoctor ID not found.\n");
        return;
    }

    printf("\nUpdating Doctor: %s\n", temp->name);

    do {
        printf("\nSelect field to update:\n");
        printf("1. Name\n");
        printf("2. Specialization\n");
        printf("3. Phone\n");
        printf("4. Email\n");
        printf("5. Experience\n");
        printf("6. Available Days\n");
        printf("7. Start Hour\n");
        printf("8. End Hour\n");
        printf("9. Exit Update\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {

        case 1:
            printf("Enter New Name: ");
            fgets(temp->name, 100, stdin);
            temp->name[strcspn(temp->name, "\n")] = '\0';
            break;

        case 2:
            printf("Enter New Specialization: ");
            fgets(temp->specialization, 100, stdin);
            temp->specialization[strcspn(temp->specialization, "\n")] = '\0';
            break;

        case 3:
            do {
                printf("Enter New Phone: ");
                fgets(temp->phone, 20, stdin);
                temp->phone[strcspn(temp->phone, "\n")] = '\0';
                if (!isValidPhone(temp->phone))
                    printf("Invalid phone! Must be 10 digits.\n");
            } while (!isValidPhone(temp->phone));
            break;

        case 4:
            do {
                printf("Enter New Email: ");
                fgets(temp->email, 100, stdin);
                temp->email[strcspn(temp->email, "\n")] = '\0';
                if (!isValidEmail(temp->email))
                    printf("Invalid email! Must contain '@'.\n");
            } while (!isValidEmail(temp->email));
            break;

        case 5:
            printf("Enter New Experience: ");
            scanf("%d", &temp->experience);
            clearInputBuffer();
            break;

        case 6:
            printf("Enter New Available Days: ");
            fgets(temp->availableDays, 100, stdin);
            temp->availableDays[strcspn(temp->availableDays, "\n")] = '\0';
            break;

        case 7:
            printf("Enter New Start Hour: ");
            scanf("%d", &temp->startHour);
            clearInputBuffer();
            break;

        case 8:
            printf("Enter New End Hour: ");
            scanf("%d", &temp->endHour);
            clearInputBuffer();
            break;

        case 9:
            printf("\nExiting update menu.\n");
            break;

        default:
            printf("Invalid choice! Try again.\n");
        }

        if (choice >= 1 && choice <= 8) {
            saveDoctorsToFile();
            printf("Field updated successfully.\n");
        }

    } while (choice != 9);
}

void deleteDoctor() {
    int id;
    printf("\nEnter Doctor ID to delete: ");
    scanf("%d", &id);
    clearInputBuffer();

    Doctor *temp = doctorHead, *prev = NULL;

    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        printf("\nDoctor not found.\n");
        return;
    }

    if (!prev) doctorHead = temp->next;
    else prev->next = temp->next;

    free(temp);
    saveDoctorsToFile();
    printf("\nDoctor deleted.\n");
}

void searchDoctor() {
    int id;
    printf("\nEnter Doctor ID to search: ");
    scanf("%d", &id);
    clearInputBuffer();

    Doctor *doc = findDoctorById(id);
    if (!doc) {
        printf("\nDoctor not found.\n");
        return;
    }

    printf("\nDoctor Found:\n");
    printf("ID: %d\nName: %s\nSpec: %s\nPhone: %s\nEmail: %s\nExp: %d\nDays: %s\nSlot Hours: %d to %d\n",
           doc->id, doc->name, doc->specialization, doc->phone, doc->email,
           doc->experience, doc->availableDays, doc->startHour, doc->endHour);
}

int totalDoctors() {
    int count = 0;
    Doctor *temp = doctorHead;
    while (temp) {
        count++;
        temp = temp->next;
    }
    return count;
}

void updateWeeklyTiming() {
    int id;
    printf("\nEnter Doctor ID to Update Weekly Timing: ");
    scanf("%d", &id);
    clearInputBuffer();

    Doctor *doc = findDoctorById(id);
    if (!doc) {
        printf("\nDoctor not found.\n");
        return;
    }

    updateDoctorTiming(doc);
}

static void doctorViewAppointments(Doctor *doc) {
    FILE *fp = fopen("appointments.txt", "r");
    if (!fp) {
        printf("\nNo appointments found.\n");
        return;
    }

    char line[256];
    char pid[20], date[20];
    int docId, hour;
    int count = 0;

    printf("\nAppointments for Dr. %s (ID: %d):\n", doc->name, doc->id);

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%19s %d %d %19s", pid, &docId, &hour, date) == 4) {
            if (docId == doc->id) {
                char pname[100];
                getPatientNameByID(pid, pname, sizeof(pname));
                printf("Patient: %s (%s) | Date: %s | Time: %d:00-%d:00\n",
                       pname, pid, date, hour, hour + 1);
                count++;
            }
        }
    }

    fclose(fp);

    if (count == 0)
        printf("No appointments for you.\n");
}

static void doctorChangePassword(Doctor *doc) {
    char oldPass[20], newPass[20], confirmPass[20];

    printf("\nEnter Old Password: ");
    scanf("%19s", oldPass);

    if (strcmp(oldPass, doc->password) != 0) {
        printf("\nIncorrect old password.\n");
        return;
    }

    printf("Enter New Password: ");
    scanf("%19s", newPass);
    printf("Confirm New Password: ");
    scanf("%19s", confirmPass);

    if (strcmp(newPass, confirmPass) != 0) {
        printf("\nPasswords do not match.\n");
        return;
    }

    strcpy(doc->password, newPass);
    saveDoctorsToFile();
    printf("\nDoctor password updated successfully.\n");
}

static void doctorPortal(Doctor *doc) {
    int choice;
    do {
        printf("\n================ DOCTOR PORTAL ================\n");
        printf("Welcome, Dr. %s (ID: %d)\n", doc->name, doc->id);
        printf("1. View Profile\n");
        printf("2. View Appointments\n");
        printf("3. Update Weekly Timings\n");
        printf("4. Change Password\n");
        printf("5. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                printf("\n===== YOUR PROFILE =====\n");
                printf("ID: %d\n", doc->id);
                printf("Name: %s\n", doc->name);
                printf("Specialization: %s\n", doc->specialization);
                printf("Phone: %s\n", doc->phone);
                printf("Email: %s\n", doc->email);
                printf("Experience: %d years\n", doc->experience);
                printf("Available Days: %s\n", doc->availableDays);
                printf("Slot Hours: %d to %d\n", doc->startHour, doc->endHour);
                printf("========================\n");
                break;
            case 2:
                doctorViewAppointments(doc);
                break;
            case 3:
                updateDoctorTiming(doc);
                break;
            case 4:
                doctorChangePassword(doc);
                break;
            case 5:
                printf("\nLogging out...\n");
                return;
            default:
                printf("\nInvalid choice.\n");
        }
    } while (choice != 5);
}

void doctorLogin() {
    int id;
    char pass[20];
    int attempts = 3;

    if (!doctorHead) {
        printf("\nNo doctors available. Ask admin to add doctors.\n");
        return;
    }

    while (attempts > 0) {
        printf("\n================ DOCTOR LOGIN ================\n");
        printf("Enter Doctor ID: ");
        scanf("%d", &id);
        printf("Enter Password: ");
        scanf("%19s", pass);

        Doctor *doc = findDoctorById(id);
        if (doc && strcmp(doc->password, pass) == 0) {
            printf("\nLogin Successful!\n");
            doctorPortal(doc);
            return;
        } else {
            attempts--;
            printf("\nInvalid ID or Password. Attempts left: %d\n", attempts);
        }
    }

    printf("\nReturning to main menu...\n");
}

/* Admin-side doctor module menu */

void doctorModule() {
    int ch;
    do {
        printf("\n================ DOCTOR MODULE (ADMIN) ================\n");
        printf("1. Add Doctor\n");
        printf("2. View All Doctors\n");
        printf("3. Update Doctor\n");
        printf("4. Delete Doctor\n");
        printf("5. Search Doctor\n");
        printf("6. Show Total Doctors\n");
        printf("7. Update Weekly Timings\n");
        printf("8. Back\n");
        printf("Enter choice: ");
        scanf("%d", &ch);
        clearInputBuffer();

        switch (ch) {
            case 1: addDoctor(); break;
            case 2: viewDoctors(); break;
            case 3: updateDoctor(); break;
            case 4: deleteDoctor(); break;
            case 5: searchDoctor(); break;
            case 6: printf("\nTotal Doctors: %d\n", totalDoctors()); break;
            case 7: updateWeeklyTiming(); break;
            case 8: printf("\nReturning...\n"); break;
            default: printf("\nInvalid choice.\n");
        }
    } while (ch != 8);
}
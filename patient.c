#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "patient.h"
#include "utils.h"
#include "appointment.h"

static void generatePatientID(char *id) {
    int num = rand() % 9000 + 1000;
    sprintf(id, "PAT%d", num);
}

void addNewPatient() {
    Patient p;
    FILE *fp;

    printf("=====================================================================\n");
    printf("\t\t\t ADD NEW PATIENT\n");
    printf("=====================================================================\n");

    generatePatientID(p.patientID);
    printf("Generated Patient ID: %s\n", p.patientID);

    printf("Set Password for Patient: ");
    clearInputBuffer();
    fgets(p.password, sizeof(p.password), stdin);
    p.password[strcspn(p.password, "\n")] = '\0';

    printf("\n--- Basic Information ---\n");
    printf("Full Name: ");
    fgets(p.fullName, sizeof(p.fullName), stdin);
    p.fullName[strcspn(p.fullName, "\n")] = '\0';

    printf("Age: ");
    scanf("%d", &p.age);
    clearInputBuffer();

    printf("Date of Birth (DD/MM/YYYY): ");
    fgets(p.dob, sizeof(p.dob), stdin);
    p.dob[strcspn(p.dob, "\n")] = '\0';

    printf("Gender (Male/Female/Other): ");
    fgets(p.gender, sizeof(p.gender), stdin);
    p.gender[strcspn(p.gender, "\n")] = '\0';

    printf("Blood Group: ");
    fgets(p.bloodGroup, sizeof(p.bloodGroup), stdin);
    p.bloodGroup[strcspn(p.bloodGroup, "\n")] = '\0';

    do {
        printf("Contact Number (10 digits): ");
        fgets(p.contact, sizeof(p.contact), stdin);
        p.contact[strcspn(p.contact, "\n")] = '\0';
        if (!isValidPhone(p.contact)) {
            printf("Invalid phone number! Must be exactly 10 digits.\n");
        }
    } while (!isValidPhone(p.contact));

    do {
        printf("Email Address: ");
        fgets(p.email, sizeof(p.email), stdin);
        p.email[strcspn(p.email, "\n")] = '\0';
        if (!isValidEmail(p.email)) {
            printf("Invalid email! Must contain '@' and no spaces.\n");
        }
    } while (!isValidEmail(p.email));

    printf("Address: ");
    fgets(p.address, sizeof(p.address), stdin);
    p.address[strcspn(p.address, "\n")] = '\0';

    printf("\n--- Medical Information ---\n");
    printf("Medical History / Pre-existing Conditions: ");
    fgets(p.medicalHistory, sizeof(p.medicalHistory), stdin);
    p.medicalHistory[strcspn(p.medicalHistory, "\n")] = '\0';

    printf("Current Symptoms / Reason for Visit: ");
    fgets(p.currentSymptoms, sizeof(p.currentSymptoms), stdin);
    p.currentSymptoms[strcspn(p.currentSymptoms, "\n")] = '\0';

    printf("Current Medications: ");
    fgets(p.currentMedications, sizeof(p.currentMedications), stdin);
    p.currentMedications[strcspn(p.currentMedications, "\n")] = '\0';

    printf("Doctor Assigned (optional text): ");
    fgets(p.doctorAssigned, sizeof(p.doctorAssigned), stdin);
    p.doctorAssigned[strcspn(p.doctorAssigned, "\n")] = '\0';

    printf("Appointment/Admission Date (DD/MM/YYYY): ");
    fgets(p.appointmentDate, sizeof(p.appointmentDate), stdin);
    p.appointmentDate[strcspn(p.appointmentDate, "\n")] = '\0';

    printf("\n--- Emergency Information ---\n");
    printf("Emergency Contact Name: ");
    fgets(p.emergencyContactName, sizeof(p.emergencyContactName), stdin);
    p.emergencyContactName[strcspn(p.emergencyContactName, "\n")] = '\0';

    do {
        printf("Emergency Contact Number (10 digits): ");
        fgets(p.emergencyContactNumber, sizeof(p.emergencyContactNumber), stdin);
        p.emergencyContactNumber[strcspn(p.emergencyContactNumber, "\n")] = '\0';
        if (!isValidPhone(p.emergencyContactNumber)) {
            printf("Invalid phone number! Must be exactly 10 digits.\n");
        }
    } while (!isValidPhone(p.emergencyContactNumber));

    fp = fopen("patients.txt", "a");
    if (!fp) {
        printf("Error opening patients.txt\n");
        return;
    }

    fprintf(fp,
        "%s\t%s\t%s\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n",
        p.patientID,
        p.password,
        p.fullName,
        p.age,
        p.dob,
        p.gender,
        p.bloodGroup,
        p.contact,
        p.email,
        p.address,
        p.medicalHistory,
        p.currentSymptoms,
        p.currentMedications,
        p.doctorAssigned,
        p.appointmentDate,
        p.emergencyContactName,
        p.emergencyContactNumber
    );

    fclose(fp);

    printf("\nPatient Registered Successfully!\n");
    printf("Your Patient ID: %s\n", p.patientID);
    printf("Please remember your ID and Password for login.\n\n");
}

int validatePatientLogin(const char *id, const char *password) {
    FILE *fp = fopen("patients.txt", "r");
    if (!fp) {
        printf("No patient records found.\n");
        return 0;
    }

    char line[1024];
    int found = 0;
    while (fgets(line, sizeof(line), fp)) {
        char pid[20], pass[20], name[50], dob[15], gender[10], blood[10], contact[15],
             email[50], address[100], medHistory[100], symptoms[100], medications[100],
             doctor[50], appointment[20], emergencyName[50], emergencyNumber[20];
        int age;

        int n = sscanf(line,
            "%19[^\t]\t%19[^\t]\t%49[^\t]\t%d\t%49[^\t]\t%49[^\t]\t%49[^\t]\t"
            "%49[^\t]\t%49[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t"
            "%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\n]",
            pid, pass, name, &age, dob, gender, blood,
            contact, email, address, medHistory, symptoms,
            medications, doctor, appointment, emergencyName, emergencyNumber);

        if (n == 17 && strcmp(pid, id) == 0 && strcmp(pass, password) == 0) {
            found = 1;
            break;
        }
    }
    fclose(fp);
    return found;
}


void viewPatientRecord() {
    char id[20], pass[20];
    printf("\nEnter Patient ID: ");
    scanf("%19s", id);
    printf("Enter Password: ");
    scanf("%19s", pass);

    FILE *fp = fopen("patients.txt", "r");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }

    char line[1024];
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        char pid[20], password[20], name[50], dob[15], gender[10], blood[10], contact[15],
             email[50], address[200], medHistory[200], symptoms[200], medications[200],
             doctor[100], appointment[20], emergencyName[50], emergencyNumber[20];
        int age;

        int n = sscanf(line,
            "%19[^\t]\t%19[^\t]\t%49[^\t]\t%d\t%49[^\t]\t%49[^\t]\t%49[^\t]\t"
            "%49[^\t]\t%49[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t"
            "%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\n]",
            pid, password, name, &age, dob, gender, blood,
            contact, email, address, medHistory, symptoms,
            medications, doctor, appointment, emergencyName, emergencyNumber);

        if (n == 17 && strcmp(pid, id) == 0 && strcmp(password, pass) == 0) {
            found = 1;

            printf("\n===== PATIENT RECORD =====\n");
            printf("Patient ID       : %s\n", pid);
            printf("Full Name        : %s\n", name);
            printf("Age              : %d\n", age);
            printf("DOB              : %s\n", dob);
            printf("Gender           : %s\n", gender);
            printf("Blood Group      : %s\n", blood);
            printf("Contact          : %s\n", contact);
            printf("Email            : %s\n", email);
            printf("Address          : %s\n", address);
            printf("Medical History  : %s\n", medHistory);
            printf("Symptoms         : %s\n", symptoms);
            printf("Medications      : %s\n", medications);
            printf("Doctor Assigned  : %s\n", doctor);
            printf("Appointment Date : %s\n", appointment);
            printf("Emergency Name   : %s\n", emergencyName);
            printf("Emergency Number : %s\n", emergencyNumber);
            printf("=====================================\n");
            break;
        }
    }

    if (!found)
        printf("\nInvalid Patient ID or Password!\n");

    fclose(fp);
}


void updatePatientRecord() {
    char searchID[20];
    printf("\nEnter Patient ID to update: ");
    scanf("%19s", searchID);
    clearInputBuffer();

    FILE *fp = fopen("patients.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!fp || !temp) {
        printf("Error opening file.\n");
        return;
    }

    Patient p;
    int found = 0, choice;

    while (fscanf(fp,
        "%19[^\t]\t%19[^\t]\t%49[^\t]\t%d\t"
        "%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\t]\t"
        "%99[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t"
        "%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\n]\n",
        p.patientID, p.password, p.fullName, &p.age,
        p.dob, p.gender, p.bloodGroup, p.contact, p.email,
        p.address, p.medicalHistory, p.currentSymptoms,
        p.currentMedications, p.doctorAssigned,
        p.appointmentDate, p.emergencyContactName,
        p.emergencyContactNumber) == 17)
    {
        if (strcmp(p.patientID, searchID) == 0) {
            found = 1;

            printf("\n================ CURRENT PATIENT DETAILS ================\n");
            printf("1. Full Name          : %s\n", p.fullName);
            printf("2. Age                : %d\n", p.age);
            printf("3. DOB                : %s\n", p.dob);
            printf("4. Gender             : %s\n", p.gender);
            printf("5. Blood Group        : %s\n", p.bloodGroup);
            printf("6. Contact            : %s\n", p.contact);
            printf("7. Email              : %s\n", p.email);
            printf("8. Address            : %s\n", p.address);
            printf("9. Medical History    : %s\n", p.medicalHistory);
            printf("10. Current Symptoms  : %s\n", p.currentSymptoms);
            printf("11. Medications       : %s\n", p.currentMedications);
            printf("12. Doctor Assigned   : %s\n", p.doctorAssigned);
            printf("13. Appointment Date  : %s\n", p.appointmentDate);
            printf("14. Emergency Name    : %s\n", p.emergencyContactName);
            printf("15. Emergency Number  : %s\n", p.emergencyContactNumber);
            printf("=========================================================\n");

            printf("\nEnter the number of the field you want to update (1-15): ");
            scanf("%d", &choice);
            clearInputBuffer();

            switch (choice) {
                case 1:
                    printf("Enter new Full Name: ");
                    fgets(p.fullName, sizeof(p.fullName), stdin);
                    p.fullName[strcspn(p.fullName, "\n")] = '\0';
                    break;
                case 2:
                    printf("Enter new Age: ");
                    scanf("%d", &p.age);
                    clearInputBuffer();
                    break;
                case 3:
                    printf("Enter new DOB (DD/MM/YYYY): ");
                    fgets(p.dob, sizeof(p.dob), stdin);
                    p.dob[strcspn(p.dob, "\n")] = '\0';
                    break;
                case 4:
                    printf("Enter new Gender: ");
                    fgets(p.gender, sizeof(p.gender), stdin);
                    p.gender[strcspn(p.gender, "\n")] = '\0';
                    break;
                case 5:
                    printf("Enter new Blood Group: ");
                    fgets(p.bloodGroup, sizeof(p.bloodGroup), stdin);
                    p.bloodGroup[strcspn(p.bloodGroup, "\n")] = '\0';
                    break;
                case 6:
                    do {
                        printf("Enter new Contact Number: ");
                        fgets(p.contact, sizeof(p.contact), stdin);
                        p.contact[strcspn(p.contact, "\n")] = '\0';
                        if (!isValidPhone(p.contact))
                            printf("Invalid phone! Must be 10 digits.\n");
                    } while (!isValidPhone(p.contact));
                    break;
                case 7:
                    do {
                        printf("Enter new Email: ");
                        fgets(p.email, sizeof(p.email), stdin);
                        p.email[strcspn(p.email, "\n")] = '\0';
                        if (!isValidEmail(p.email))
                            printf("Invalid email! Must contain '@'.\n");
                    } while (!isValidEmail(p.email));
                    break;
                case 8:
                    printf("Enter new Address: ");
                    fgets(p.address, sizeof(p.address), stdin);
                    p.address[strcspn(p.address, "\n")] = '\0';
                    break;
                case 9:
                    printf("Enter new Medical History: ");
                    fgets(p.medicalHistory, sizeof(p.medicalHistory), stdin);
                    p.medicalHistory[strcspn(p.medicalHistory, "\n")] = '\0';
                    break;
                case 10:
                    printf("Enter new Current Symptoms: ");
                    fgets(p.currentSymptoms, sizeof(p.currentSymptoms), stdin);
                    p.currentSymptoms[strcspn(p.currentSymptoms, "\n")] = '\0';
                    break;
                case 11:
                    printf("Enter new Current Medications: ");
                    fgets(p.currentMedications, sizeof(p.currentMedications), stdin);
                    p.currentMedications[strcspn(p.currentMedications, "\n")] = '\0';
                    break;
                case 12:
                    printf("Enter new Doctor Assigned: ");
                    fgets(p.doctorAssigned, sizeof(p.doctorAssigned), stdin);
                    p.doctorAssigned[strcspn(p.doctorAssigned, "\n")] = '\0';
                    break;
                case 13:
                    printf("Enter new Appointment Date (DD/MM/YYYY): ");
                    fgets(p.appointmentDate, sizeof(p.appointmentDate), stdin);
                    p.appointmentDate[strcspn(p.appointmentDate, "\n")] = '\0';
                    break;
                case 14:
                    printf("Enter new Emergency Contact Name: ");
                    fgets(p.emergencyContactName, sizeof(p.emergencyContactName), stdin);
                    p.emergencyContactName[strcspn(p.emergencyContactName, "\n")] = '\0';
                    break;
                case 15:
                    do {
                        printf("Enter new Emergency Contact Number: ");
                        fgets(p.emergencyContactNumber, sizeof(p.emergencyContactNumber), stdin);
                        p.emergencyContactNumber[strcspn(p.emergencyContactNumber, "\n")] = '\0';
                        if (!isValidPhone(p.emergencyContactNumber))
                            printf("Invalid phone! Must be 10 digits.\n");
                    } while (!isValidPhone(p.emergencyContactNumber));
                    break;
                default:
                    printf("Invalid choice!\n");
                    break;
            }
        }

        fprintf(temp,
            "%s\t%s\t%s\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n",
            p.patientID, p.password, p.fullName, p.age, p.dob, p.gender,
            p.bloodGroup, p.contact, p.email, p.address, p.medicalHistory,
            p.currentSymptoms, p.currentMedications, p.doctorAssigned,
            p.appointmentDate, p.emergencyContactName,
            p.emergencyContactNumber);
    }

    fclose(fp);
    fclose(temp);
    remove("patients.txt");
    rename("temp.txt", "patients.txt");

    if (!found)
        printf("\nNo patient found with ID: %s\n", searchID);
}


void changePatientPassword() {
    char patientID[20], oldPass[20], newPass[20], confirmPass[20];
    Patient p;
    int found = 0;

    FILE *fp = fopen("patients.txt", "r");
    FILE *temp = fopen("temp.txt", "w");

    if (!fp || !temp) {
        printf("Error opening file.\n");
        return;
    }

    printf("\nEnter Patient ID: ");
    scanf("%19s", patientID);
    printf("Enter Old Password: ");
    scanf("%19s", oldPass);

    while (fscanf(fp,
        "%19[^\t]\t%19[^\t]\t%49[^\t]\t%d\t"
        "%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\t]\t"
        "%99[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t"
        "%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\n]\n",
        p.patientID, p.password, p.fullName, &p.age,
        p.dob, p.gender, p.bloodGroup, p.contact, p.email,
        p.address, p.medicalHistory, p.currentSymptoms,
        p.currentMedications, p.doctorAssigned,
        p.appointmentDate, p.emergencyContactName,
        p.emergencyContactNumber) == 17)
    {
        if (strcmp(p.patientID, patientID) == 0 && strcmp(p.password, oldPass) == 0) {
            found = 1;

            printf("\nEnter New Password: ");
            scanf("%19s", newPass);
            printf("Confirm New Password: ");
            scanf("%19s", confirmPass);

            if (strcmp(newPass, confirmPass) == 0) {
                strcpy(p.password, newPass);
                printf("Password changed successfully!\n");
            } else {
                printf("Passwords do not match! Keeping old password.\n");
            }
        }

        fprintf(temp,
            "%s\t%s\t%s\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n",
            p.patientID, p.password, p.fullName, p.age, p.dob, p.gender,
            p.bloodGroup, p.contact, p.email, p.address, p.medicalHistory,
            p.currentSymptoms, p.currentMedications, p.doctorAssigned,
            p.appointmentDate, p.emergencyContactName,
            p.emergencyContactNumber);
    }

    fclose(fp);
    fclose(temp);
    remove("patients.txt");
    rename("temp.txt", "patients.txt");

    if (!found)
        printf("\nInvalid Patient ID or Old Password!\n");
}

void getPatientNameByID(const char *patientID, char *nameBuf, int bufSize) {
    FILE *fp = fopen("patients.txt", "r");
    if (!fp) {
        strncpy(nameBuf, "Unknown", bufSize);
        nameBuf[bufSize - 1] = '\0';
        return;
    }

    Patient p;

    while (fscanf(fp,
        "%19[^\t]\t%19[^\t]\t%49[^\t]\t%d\t"
        "%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\t]\t"
        "%99[^\t]\t%99[^\t]\t%99[^\t]\t%99[^\t]\t"
        "%49[^\t]\t%49[^\t]\t%49[^\t]\t%49[^\n]\n",
        p.patientID, p.password, p.fullName, &p.age,
        p.dob, p.gender, p.bloodGroup, p.contact, p.email,
        p.address, p.medicalHistory, p.currentSymptoms,
        p.currentMedications, p.doctorAssigned,
        p.appointmentDate, p.emergencyContactName,
        p.emergencyContactNumber) == 17)
    {
        if (strcmp(p.patientID, patientID) == 0) {
            strncpy(nameBuf, p.fullName, bufSize);
            nameBuf[bufSize - 1] = '\0';
            fclose(fp);
            return;
        }
    }

    fclose(fp);
    strncpy(nameBuf, "Unknown", bufSize);
    nameBuf[bufSize - 1] = '\0';
}


void patientMenu() {
    int choice;
    do {
        printf("\n================ PATIENT PORTAL ================\n");
        printf("1. View Personal Record\n");
        printf("2. Update Personal Information\n");
        printf("3. Book Appointment\n");
        printf("4. View Appointments\n");
        printf("5. Change Password\n");
        printf("6. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: viewPatientRecord(); break;
            case 2: updatePatientRecord(); break;
            case 3: patientBookAppointment(); break;
            case 4: patientViewAppointments(); break;
            case 5: changePatientPassword(); break;
            case 6: return;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 6);
}

void patientInterface() {
    int choice;
    do {
        printf("\n================ PATIENT ACCESS ================\n");
        printf("1. New Registration\n");
        printf("2. Patient Menu (Existing Users)\n");
        printf("3. Back to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addNewPatient(); break;
            case 2: patientMenu(); break;
            case 3: return;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 3);
}

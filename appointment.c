#include <stdio.h>
#include <string.h>
#include "appointment.h"
#include "doctor.h"
#include "patient.h"
#include "utils.h"

static int countAppointmentsForSlot(int doctorId, const char *date, int hour) {
    FILE *fp = fopen("appointments.txt", "r");
    if (!fp) return 0;

    char pid[20], dt[20];
    int dId, h;
    int count = 0;

    while (fscanf(fp, "%19s %d %d %19s", pid, &dId, &h, dt) == 4) {
        if (dId == doctorId && h == hour && strcmp(dt, date) == 0)
            count++;
    }
    fclose(fp);
    return count;
}

static void showDoctorAvailabilityForDate(Doctor *doc, const char *date) {
    printf("\nDoctor: %s (ID: %d)\n", doc->name, doc->id);
    printf("Date: %s\n", date);
    printf("Available hourly slots (max %d patients/hour):\n", MAX_SLOTS_PER_HOUR);

    int any = 0;
    for (int hour = doc->startHour; hour < doc->endHour; hour++) {
        int booked = countAppointmentsForSlot(doc->id, date, hour);
        if (booked < MAX_SLOTS_PER_HOUR) {
            printf("Hour %d:00 - %d:00 -> %d slots left\n",
                   hour, hour + 1, MAX_SLOTS_PER_HOUR - booked);
            any = 1;
        }
    }
    if (!any) printf("No available slots for this date.\n");
}

void patientBookAppointment() {
    char patientID[20], password[20];
    printf("\n==== BOOK APPOINTMENT ====\n");
    printf("Enter Patient ID: ");
    scanf("%19s", patientID);
    printf("Enter Password: ");
    scanf("%19s", password);

    if (!validatePatientLogin(patientID, password)) {
        printf("\nInvalid Patient ID or Password. Cannot book.\n");
        return;
    }

    if (!doctorHead) {
        printf("\nNo doctors available. Ask admin to add doctors.\n");
        return;
    }

    printf("\nAvailable Doctors:\n");
    Doctor *temp = doctorHead;
    while (temp) {
        printf("ID: %d | Name: %s | Spec: %s | Slot Hours: %d to %d\n",
               temp->id, temp->name, temp->specialization, temp->startHour, temp->endHour);
        temp = temp->next;
    }

    int docId;
    printf("\nEnter Doctor ID to book with: ");
    scanf("%d", &docId);
    clearInputBuffer();

    Doctor *doc = findDoctorById(docId);
    if (!doc) {
        printf("\nDoctor ID not found.\n");
        return;
    }

    char date[20];
    printf("Enter Appointment Date (DD/MM/YYYY): ");
    fgets(date, sizeof(date), stdin);
    date[strcspn(date, "\n")] = '\0';

    if (date[0] == '\0') {
        printf("Invalid date.\n");
        return;
    }

    showDoctorAvailabilityForDate(doc, date);

    int hourChoice;
    printf("\nEnter hour (e.g. %d-%d) you want to book: ", doc->startHour, doc->endHour - 1);
    scanf("%d", &hourChoice);

    if (hourChoice < doc->startHour || hourChoice >= doc->endHour) {
        printf("Invalid hour.\n");
        return;
    }

    int booked = countAppointmentsForSlot(doc->id, date, hourChoice);
    if (booked >= MAX_SLOTS_PER_HOUR) {
        printf("That hour is already full.\n");
        return;
    }

    FILE *fp = fopen("appointments.txt", "a");
    if (!fp) {
        printf("Error opening appointments.txt\n");
        return;
    }

    fprintf(fp, "%s %d %d %s\n", patientID, doc->id, hourChoice, date);
    fclose(fp);

    printf("\nAppointment booked successfully!\n");
    printf("Patient: %s | Doctor: %s | Time: %d:00-%d:00 | Date: %s\n",
           patientID, doc->name, hourChoice, hourChoice + 1, date);
}

void patientViewAppointments() {
    char patientID[20], password[20];
    printf("\n==== VIEW APPOINTMENTS ====\n");
    printf("Enter Patient ID: ");
    scanf("%19s", patientID);
    printf("Enter Password: ");
    scanf("%19s", password);

    if (!validatePatientLogin(patientID, password)) {
        printf("\nInvalid login.\n");
        return;
    }

    FILE *fp = fopen("appointments.txt", "r");
    if (!fp) {
        printf("\nNo appointments found.\n");
        return;
    }

    char pid[20], date[20];
    int docId, hour;
    int count = 0;

    printf("\nYour Appointments:\n");
    while (fscanf(fp, "%19s %d %d %19s", pid, &docId, &hour, date) == 4) {
        if (strcmp(pid, patientID) == 0) {
            Doctor *doc = findDoctorById(docId);
            char docName[100] = "Unknown";
            if (doc) strcpy(docName, doc->name);

            printf("Doctor: %s (ID: %d) | Date: %s | Time: %d:00-%d:00\n",
                   docName, docId, date, hour, hour + 1);
            count++;
        }
    }
    fclose(fp);

    if (count == 0)
        printf("No appointments found.\n");
}

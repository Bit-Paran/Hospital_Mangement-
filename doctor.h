#ifndef DOCTOR_H
#define DOCTOR_H

typedef struct Doctor {
    int id;
    char password[20];
    char name[100];
    char specialization[100];
    char phone[20];
    char email[100];
    int experience;
    char availableDays[100];
    int startHour;
    int endHour;
    struct Doctor *next;
} Doctor;

extern Doctor *doctorHead;

void loadDoctorsFromFile();
void saveDoctorsToFile();
Doctor* findDoctorById(int id);
void doctorModule();   // admin manages doctors
void doctorLogin();    // doctor portal

#endif

#ifndef PATIENT_H
#define PATIENT_H

typedef struct {
    char patientID[10];
    char fullName[50];
    int age;
    char dob[15];
    char gender[10];
    char bloodGroup[5];
    char contact[15];
    char email[50];
    char address[100];
    char medicalHistory[100];
    char currentSymptoms[100];
    char currentMedications[100];
    char doctorAssigned[50];
    char appointmentDate[15];
    char emergencyContactName[50];
    char emergencyContactNumber[15];
    char password[20];
} Patient;

void patientInterface();
void patientMenu();
void addNewPatient();
void viewPatientRecord();
void updatePatientRecord();
void changePatientPassword();
int validatePatientLogin(const char *id, const char *password);
void getPatientNameByID(const char *patientID, char *nameBuf, int bufSize);

#endif

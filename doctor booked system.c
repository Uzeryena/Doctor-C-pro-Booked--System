#include <stdio.h>
struct Doctor {
    int id;
    char name[50];
    char specialization[50];
};
struct Appointment {
    char patientName[100];
    char patientNumber[20];
    int doctorId;
    int timeSlotIndex; // Index of the booked time slot
};
int main() {
    struct Doctor doctors[3] = {
        {1, "Dr. Ali Abdi ", "General practitioner"},
        {2, "Dr. Amina Yousuf", "Pediatrics"},
        {3, "Dr. Hassan Ahmed", "Dermatology"}
    };
        char timeSlots[][6] = {
        "10:00", "11:00", "12:00", "13:00", "14:00",
        "15:00", "16:00", "17:00", "18:00"};
    int numTimeSlots = 9;
    // w array ka kooban 0-1 wxan lgula socda hdu wqtiga furanyhy hdii la qatay (1 = Available, 0 = taken)
    int timeSlotAvailable[9];
    for (int i = 0; i < numTimeSlots; i++) {
        timeSlotAvailable[i] = 1;
    }

    struct Appointment appointments[15];
    int choice, count = 0;

    printf("\n==============================\n");
    printf("   DOCTOR BOOKING SYSTEM\n");
    printf("==============================\n");

    do {
        printf("\nSelect an Option\n");
        printf("1. View Doctors\n");
        printf("2. Book Appointment\n");
        printf("3. check existing Appointments\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        //hubisaa dorashada userka
        switch (choice) {
            case 1:
                printf("\n--- Available Doctors ---\n");
                for (int i = 0; i < 3; i++) {
                    printf("ID: %d | Name: %s | Specialization: %s\n",
                           doctors[i].id,
                           doctors[i].name,
                           doctors[i].specialization);
                }
                break;

            case 2: { // Use a block for variable scoping
                if (count >= 15) {
                    printf("All appointment slots are full!\n");
                    break;
                }
              printf("\n--- Available Time Slots ---\n");
                for (int i = 0; i < numTimeSlots; i++) {
                    printf("%d) %s | Status: %s\n",
                           i + 1, timeSlots[i],
                           timeSlotAvailable[i] ? "Available" : "booked");
                }//vriable csb o lgu keydinayo wqtiga uu qabsaday userka

                int timeChoice;
                printf("Select a time slot number (1-%d): ", numTimeSlots);
                scanf("%d", &timeChoice);

                if (timeChoice < 1 || timeChoice > numTimeSlots || !timeSlotAvailable[timeChoice - 1]) {
                    printf("Invalid selection or slot already taken! Appointment not booked.\n");
                } else
                {
                    timeSlotAvailable[timeChoice - 1] = 0;

                    printf("Enter patient full name: ");
                    scanf(" %[^\n]", appointments[count].patientName);

                    printf("Enter phone number: ");
                    scanf(" %[^\n]", appointments[count].patientNumber);

                    printf("Enter Doctor ID (1-3): ");
                    scanf("%d", &appointments[count].doctorId);
                    //validation
                    if (appointments[count].doctorId < 1 || appointments[count].doctorId > 3) {
                        printf("Invalid Doctor ID! Appointment not booked.\n");
                        timeSlotAvailable[timeChoice - 1] = 1;
                    }
                    else {
                        appointments[count].timeSlotIndex = timeChoice - 1;
                        printf("Appointment booked successfully!\n");
                        count++;
                    }
                }
                break;
            }

            case 3:
                printf("\n--- All Appointments ---\n");
                if (count == 0) {
                    printf("No appointments booked yet.\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        printf("Patient: %s | Phone: %s | Doctor ID: %d | Time: %s\n",
                               appointments[i].patientName,
                               appointments[i].patientNumber,
                               appointments[i].doctorId,
                               timeSlots[appointments[i].timeSlotIndex]);
    }
                }
                break;

            case 4:
                printf("Thank you for using the system!\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}

#include <stdio.h>
#include <string.h>

#define MAX_SLOTS 10
#define CAR_RATE 20
#define MOTOR_RATE 10

typedef struct {
    int slot_no;
    int occupied;
    int vehicle_type;
    char reg_no[20];
    int hours;
} Slot;

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

const char* getVehicleTypeName(int type) {
    if (type == 1) return "Car";
    if (type == 2) return "Motorcycle";
    return "Unknown";
}

int calculateFee(int hrs, int vehicle_type) {
    if (hrs <= 0) {
        return 0;
    }
    if (vehicle_type == 1) {
        return hrs * CAR_RATE;
    }
    if (vehicle_type == 2) {
        return hrs * MOTOR_RATE;
    }
    return 0;
}

void displayStatus(Slot slots[], int size) {
    int free_count = 0;
    printf("\n--- Campus Parking Status ---\n");
    for (int i = 0; i < size; i++) {
        if (slots[i].occupied) {
            printf("Slot %2d: OCCUPIED | Type: %-10s | Plate: %-12s | Planned: %d hr(s)\n",
                   slots[i].slot_no,
                   getVehicleTypeName(slots[i].vehicle_type),
                   slots[i].reg_no,
                   slots[i].hours);
        } else {
            printf("Slot %2d: AVAILABLE\n", slots[i].slot_no);
            free_count++;
        }
    }
    printf("Available Spaces: %d / %d\n", free_count, size);
}

int findVehicle(Slot slots[], int size, const char reg[]) {
    for (int i = 0; i < size; i++) {
        if (slots[i].occupied && strcmp(slots[i].reg_no, reg) == 0) {
            return i;
        }
    }
    return -1;
}

int findFreeSlot(Slot slots[], int size) {
    for (int i = 0; i < size; i++) {
        if (!slots[i].occupied) {
            return i;
        }
    }
    return -1;
}

void vehicleEntry(Slot slots[], int size) {
    char reg[20];
    int vehicle_type, hours;

    int idx = findFreeSlot(slots, size);
    if (idx == -1) {
        printf("\nParking lot is FULL! No spaces available.\n");
        return;
    }

    printf("Select Vehicle Type (1 = Car [Php.%d/hr], 2 = Motorcycle [Php.%d/hr]): ", CAR_RATE, MOTOR_RATE);
    if (scanf("%d", &vehicle_type) != 1 || (vehicle_type != 1 && vehicle_type != 2)) {
        clearBuffer();
        printf("Invalid vehicle type! Choose 1 for Car or 2 for Motorcycle.\n");
        return;
    }
    clearBuffer();

    printf("Enter vehicle registration/plate number: ");
    if (scanf(" %19[^\n]", reg) != 1) {
        clearBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearBuffer();

    if (findVehicle(slots, size, reg) != -1) {
        printf("Error: Vehicle '%s' is already parked inside!\n", reg);
        return;
    }

    printf("Enter expected parking duration in hours (1-24): ");
    if (scanf("%d", &hours) != 1 || hours < 1 || hours > 24) {
        clearBuffer();
        printf("Invalid duration! Enter hours between 1 and 24.\n");
        return;
    }
    clearBuffer();

    slots[idx].occupied = 1;
    slots[idx].vehicle_type = vehicle_type;
    strcpy(slots[idx].reg_no, reg);
    slots[idx].hours = hours;
    printf("Success: %s '%s' assigned to Slot %d.\n",
           getVehicleTypeName(vehicle_type), reg, slots[idx].slot_no);
}

void printBill(int slot_no, int vehicle_type, const char reg[], int planned_hrs, int actual_hrs) {
    int total = calculateFee(actual_hrs, vehicle_type);
    int rate = (vehicle_type == 1) ? CAR_RATE : MOTOR_RATE;

    printf("\n========================================\n");
    printf("       CAMPUS PARKING BILL RECEIPT      \n");
    printf("========================================\n");
    printf("Slot Number      : %d\n", slot_no);
    printf("Vehicle Type     : %s\n", getVehicleTypeName(vehicle_type));
    printf("Plate Number     : %s\n", reg);
    printf("Planned Hours    : %d hr(s)\n", planned_hrs);
    printf("Actual Hours     : %d hr(s)\n", actual_hrs);
    printf("Hourly Rate      : Php. %d / hr\n", rate);
    printf("----------------------------------------\n");
    printf("Total Payable    : Php. %d\n", total);
    printf("========================================\n");
}

void vehicleExit(Slot slots[], int size) {
    char reg[20];
    int actual_hours;

    printf("Enter vehicle registration/plate number for exit: ");
    if (scanf(" %19[^\n]", reg) != 1) {
        clearBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearBuffer();

    int idx = findVehicle(slots, size, reg);
    if (idx == -1) {
        printf("Vehicle '%s' not found in parking lot.\n", reg);
        return;
    }

    printf("Enter actual parked hours (1-48): ");
    if (scanf("%d", &actual_hours) != 1 || actual_hours < 1 || actual_hours > 48) {
        clearBuffer();
        printf("Invalid hours entered! Exit cancelled.\n");
        return;
    }
    clearBuffer();

    printBill(slots[idx].slot_no, slots[idx].vehicle_type, slots[idx].reg_no, slots[idx].hours, actual_hours);

    slots[idx].occupied = 0;
    slots[idx].vehicle_type = 0;
    slots[idx].reg_no[0] = '\0';
    slots[idx].hours = 0;
}

void updateRecord(Slot slots[], int size) {
    char reg[20];
    char new_reg[20];
    int sub_choice, new_hours, new_type;

    printf("Enter vehicle registration/plate number to update: ");
    if (scanf(" %19[^\n]", reg) != 1) {
        clearBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearBuffer();

    int idx = findVehicle(slots, size, reg);
    if (idx == -1) {
        printf("Vehicle '%s' not found in parking lot.\n", reg);
        return;
    }

    printf("\nUpdating Slot %d (Type: %s | Plate: %s | Planned: %d hr(s))\n",
           slots[idx].slot_no, getVehicleTypeName(slots[idx].vehicle_type),
           slots[idx].reg_no, slots[idx].hours);
    printf("1. Update Registration/Plate Number\n");
    printf("2. Update Planned Parking Hours\n");
    printf("3. Update Vehicle Type (Car / Motorcycle)\n");
    printf("Select field to update: ");

    if (scanf("%d", &sub_choice) != 1) {
        clearBuffer();
        printf("Invalid input! Update cancelled.\n");
        return;
    }
    clearBuffer();

    if (sub_choice == 1) {
        printf("Enter new vehicle registration/plate number: ");
        if (scanf(" %19[^\n]", new_reg) != 1) {
            clearBuffer();
            printf("Invalid vehicle number! Update cancelled.\n");
            return;
        }
        clearBuffer();

        if (findVehicle(slots, size, new_reg) != -1) {
            printf("Error: Vehicle '%s' is already parked in another slot!\n", new_reg);
            return;
        }

        strcpy(slots[idx].reg_no, new_reg);
        printf("Success: Plate number updated to '%s'.\n", slots[idx].reg_no);

    } else if (sub_choice == 2) {
        printf("Enter new expected parking duration (1-24 hrs): ");
        if (scanf("%d", &new_hours) != 1 || new_hours < 1 || new_hours > 24) {
            clearBuffer();
            printf("Invalid duration! Enter hours between 1 and 24.\n");
            return;
        }
        clearBuffer();

        slots[idx].hours = new_hours;
        printf("Success: Planned duration updated to %d hr(s).\n", slots[idx].hours);

    } else if (sub_choice == 3) {
        printf("Select new Vehicle Type (1 = Car, 2 = Motorcycle): ");
        if (scanf("%d", &new_type) != 1 || (new_type != 1 && new_type != 2)) {
            clearBuffer();
            printf("Invalid vehicle type! Update cancelled.\n");
            return;
        }
        clearBuffer();

        slots[idx].vehicle_type = new_type;
        printf("Success: Vehicle type updated to %s.\n", getVehicleTypeName(slots[idx].vehicle_type));

    } else {
        printf("Invalid option! Update cancelled.\n");
    }
}

void deleteRecord(Slot slots[], int size) {
    char reg[20];
    char confirm;

    printf("Enter vehicle registration/plate number to delete: ");
    if (scanf(" %19[^\n]", reg) != 1) {
        clearBuffer();
        printf("Invalid vehicle number!\n");
        return;
    }
    clearBuffer();

    int idx = findVehicle(slots, size, reg);
    if (idx == -1) {
        printf("Vehicle '%s' not found in parking lot.\n", reg);
        return;
    }

    printf("\nRecord Found -> Slot %d | Type: %s | Plate: %s | Planned: %d hr(s)\n",
           slots[idx].slot_no, getVehicleTypeName(slots[idx].vehicle_type),
           slots[idx].reg_no, slots[idx].hours);
    printf("Are you sure you want to delete this record? (y/n): ");

    if (scanf(" %c", &confirm) != 1) {
        clearBuffer();
        printf("Invalid input! Deletion cancelled.\n");
        return;
    }
    clearBuffer();

    if (confirm == 'y' || confirm == 'Y') {
        slots[idx].occupied = 0;
        slots[idx].vehicle_type = 0;
        slots[idx].reg_no[0] = '\0';
        slots[idx].hours = 0;
        printf("Success: Record deleted and Slot %d is now AVAILABLE.\n", slots[idx].slot_no);
    } else {
        printf("Deletion cancelled.\n");
    }
}

void sortRecords(Slot slots[], int size) {
    int sort_choice;

    printf("\n--- Sort Parking Records (Insertion Sort) ---\n");
    printf("1. Sort by Planned Hours (Shortest to Longest)\n");
    printf("2. Sort by Registration Number (A-Z)\n");
    printf("3. Sort by Vehicle Type (Cars first, then Motorcycles)\n");
    printf("4. Restore Default Slot Order (1 to %d)\n", size);
    printf("Select sorting option: ");

    if (scanf("%d", &sort_choice) != 1 || sort_choice < 1 || sort_choice > 4) {
        clearBuffer();
        printf("Invalid sorting choice!\n");
        return;
    }
    clearBuffer();

    for (int i = 1; i < size; i++) {
        Slot key = slots[i];
        int j = i - 1;

        while (j >= 0) {
            int should_shift = 0;

            if (sort_choice == 1) {
                if (!slots[j].occupied && key.occupied) {
                    should_shift = 1;
                } else if (slots[j].occupied && key.occupied && slots[j].hours > key.hours) {
                    should_shift = 1;
                }
            } else if (sort_choice == 2) {
                if (!slots[j].occupied && key.occupied) {
                    should_shift = 1;
                } else if (slots[j].occupied && key.occupied && strcmp(slots[j].reg_no, key.reg_no) > 0) {
                    should_shift = 1;
                }
            } else if (sort_choice == 3) {
                if (!slots[j].occupied && key.occupied) {
                    should_shift = 1;
                } else if (slots[j].occupied && key.occupied && slots[j].vehicle_type > key.vehicle_type) {
                    should_shift = 1;
                }
            } else if (sort_choice == 4) {
                if (slots[j].slot_no > key.slot_no) {
                    should_shift = 1;
                }
            }

            if (should_shift) {
                slots[j + 1] = slots[j];
                j--;
            } else {
                break;
            }
        }
        slots[j + 1] = key;
    }

    printf("\nRecords sorted successfully using Insertion Sort!\n");
    displayStatus(slots, size);
}

int main() {
    Slot slots[MAX_SLOTS];
    int choice = 0;

    for (int i = 0; i < MAX_SLOTS; i++) {
        slots[i].slot_no = i + 1;
        slots[i].occupied = 0;
        slots[i].vehicle_type = 0;
        slots[i].reg_no[0] = '\0';
        slots[i].hours = 0;
    }

    do {
        printf("\n=== Smart Campus Parking System ===\n");
        printf("Rates: Car = Php.%d/hr | Motorcycle = Php.%d/hr\n", CAR_RATE, MOTOR_RATE);
        printf("1. Vehicle Entry (Create)\n");
        printf("2. View Parking Status (Read)\n");
        printf("3. Update Vehicle Record (Update)\n");
        printf("4. Delete Vehicle Record (Delete)\n");
        printf("5. Sort Records (Insertion Sort)\n");
        printf("6. Vehicle Exit & Generate Bill\n");
        printf("7. Exit System\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf("Invalid input! Please enter a number (1-7).\n");
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1:
                vehicleEntry(slots, MAX_SLOTS);
                break;
            case 2:
                displayStatus(slots, MAX_SLOTS);
                break;
            case 3:
                updateRecord(slots, MAX_SLOTS);
                break;
            case 4:
                deleteRecord(slots, MAX_SLOTS);
                break;
            case 5:
                sortRecords(slots, MAX_SLOTS);
                break;
            case 6:
                vehicleExit(slots, MAX_SLOTS);
                break;
            case 7:
                printf("Exiting Smart Campus Parking System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Select options 1 to 7.\n");
        }
    } while (choice != 7);

    return 0;
}

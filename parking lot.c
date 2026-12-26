/*
 * Parking Lot Management System
 * Concepts: structures, enumerated types, arrays, functions, pointers
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TOTAL_SLOTS 10
#define NUM_LEN     15
typedef enum { BIKE = 1, CAR, TRUCK } VehicleType;
typedef enum { EMPTY, OCCUPIED } SlotStatus;
typedef struct {
    char         number[NUM_LEN];
    VehicleType type;
    int          entryHour;
} Vehicle;
typedef struct {
    int          slotNo;
    VehicleType allowed;
    SlotStatus status;
    Vehicle      vehicle;
} Slot;
/* ---------- function prototypes ---------- */
void initSlots(Slot s[]);
int   readLine(const char *msg, char *buf, int size);
int   readInt(const char *msg);
Slot *findVehicle(Slot s[], const char *number);
void parkVehicle(Slot s[]);
void removeVehicle(Slot s[]);
void displaySlots(const Slot s[]);
void searchVehicle(Slot s[]);
const char *typeName(VehicleType t)
{
    switch (t) {
        case BIKE: return "Bike";
        case CAR:   return "Car";
        case TRUCK: return "Truck";
    }
    return "Unknown";
}
int rateOf(VehicleType t)                /* charge per hour in rupees */
{
    switch (t) {
        case BIKE: return 10;
        case CAR:   return 30;
        case TRUCK: return 50;
    }
    return 0;
}
/* slots 1-4: bikes, 5-8: cars, 9-10: trucks */
void initSlots(Slot s[])
{
    int i;
    for (i = 0; i < TOTAL_SLOTS; i++) {
        s[i].slotNo = i + 1;
        s[i].allowed = (i < 4) ? BIKE : (i < 8) ? CAR : TRUCK;
        s[i].status = EMPTY;
    }
}
int readLine(const char *msg, char *buf, int size)
{
    int c;
    printf("%s", msg);
    fflush(stdout);
    if (fgets(buf, size, stdin) == NULL)
        exit(0);                       /* end of input */
    if (strchr(buf, '\n') == NULL) {   /* line too long */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        return 0;
    }
    buf[strcspn(buf, "\n")] = '\0';
    return buf[0] != '\0';
}
int readInt(const char *msg)           /* returns -1 if not a number */
{
    char buf[20], extra;
    int value;
    if (!readLine(msg, buf, sizeof buf) ||
        sscanf(buf, "%d %c", &value, &extra) != 1)
        return -1;
    return value;
}
Slot *findVehicle(Slot s[], const char *number)
{
    int i;
    for (i = 0; i < TOTAL_SLOTS; i++)
        if (s[i].status == OCCUPIED &&
            strcmp(s[i].vehicle.number, number) == 0)
            return &s[i];
    return NULL;
}
void parkVehicle(Slot s[])
{
    Vehicle v;
    int i, type;
    if (!readLine("Enter vehicle number : ", v.number, NUM_LEN)) {
        printf("Error: invalid vehicle number.\n");
        return;
    }
    if (findVehicle(s, v.number) != NULL) {
        printf("Error: vehicle is already parked.\n");
        return;
    }
    type = readInt("Type (1-Bike 2-Car 3-Truck): ");
    if (type < BIKE || type > TRUCK) {
        printf("Error: invalid vehicle type.\n");
        return;
    }
    v.type = (VehicleType)type;
    v.entryHour = readInt("Enter entry hour (0-23): ");
    if (v.entryHour < 0 || v.entryHour > 23) {
        printf("Error: invalid hour.\n");
        return;
    }
    for (i = 0; i < TOTAL_SLOTS; i++) {
        if (s[i].status == EMPTY && s[i].allowed == v.type) {
            s[i].vehicle = v;
            s[i].status = OCCUPIED;
            printf("Vehicle parked in slot %d.\n", s[i].slotNo);
            return;
        }
    }
    printf("Sorry, no free %s slot.\n", typeName(v.type));
}
void removeVehicle(Slot s[])
{
    char number[NUM_LEN];
    Slot *p;
    int exitHour, hours;
    readLine("Enter vehicle number : ", number, NUM_LEN);
    p = findVehicle(s, number);
    if (p == NULL) {
        printf("Vehicle not found.\n");
        return;
    }
    exitHour = readInt("Enter exit hour (0-23): ");
    if (exitHour < p->vehicle.entryHour || exitHour > 23) {
        printf("Error: invalid exit hour.\n");
        return;
    }
    hours = exitHour - p->vehicle.entryHour;
    if (hours == 0)
        hours = 1;                      /* minimum charge */
    printf("Slot %d is now free. Hours: %d, Fee: Rs. %d\n",
           p->slotNo, hours, hours * rateOf(p->vehicle.type));
    p->status = EMPTY;
}
void displaySlots(const Slot s[])
{
    int i, freeCount = 0;
    printf("\n%-5s %-6s %-9s %s\n", "Slot", "For", "Status", "Vehicle");
    for (i = 0; i < TOTAL_SLOTS; i++) {
        if (s[i].status == EMPTY)
            freeCount++;
        printf("%-5d %-6s %-9s %s\n", s[i].slotNo,
               typeName(s[i].allowed),
               s[i].status == EMPTY ? "Empty" : "Occupied",
               s[i].status == EMPTY ? "-" : s[i].vehicle.number);
    }
    printf("Free slots: %d of %d\n", freeCount, TOTAL_SLOTS);
}
void searchVehicle(Slot s[])
{
    char number[NUM_LEN];
    Slot *p;
    readLine("Enter vehicle number : ", number, NUM_LEN);
    p = findVehicle(s, number);
       if (p == NULL)
            printf("Vehicle not found.\n");
       else
            printf("%s %s is in slot %d, entry hour %d.\n",
                   typeName(p->vehicle.type), p->vehicle.number,
                   p->slotNo, p->vehicle.entryHour);
}
int main(void)
{
    Slot slots[TOTAL_SLOTS];
    int choice;
       initSlots(slots);
       do {
            printf("\n===== PARKING LOT MANAGEMENT =====\n");
            printf("1. Park vehicle\n");
            printf("2. Remove vehicle\n");
            printf("3. Display slots\n");
            printf("4. Search vehicle\n");
            printf("5. Exit\n");
            choice = readInt("Enter your choice: ");
            switch (choice) {
                case 1: parkVehicle(slots);   break;
                case 2: removeVehicle(slots); break;
                case 3: displaySlots(slots); break;
                case 4: searchVehicle(slots); break;
                case 5: printf("Thank you.\n"); break;
                default: printf("Invalid choice. Try again.\n");
            }
       } while (choice != 5);
       return 0;
}

#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_OCCUPANTS 5
#define NAME_LENGTH 50

/* Student record used by the room allocation module */
typedef struct {
    int studentId;
    char name[NAME_LENGTH];
    int preferredRoomType; /* 1 = AC, 0 = Non-AC */
    int isActive;           /* 1 = active, 0 = checked out */
    int roomNumber;         /* 0 means no room allocated */
} Student;

/* Room record */
typedef struct {
    int roomNumber;
    char roomType[20];      /* "AC" or "Non-AC" */
    int capacity;
    int occupied;
    char occupants[MAX_OCCUPANTS][NAME_LENGTH];
} Room;

/* Initialize sample room inventory */
void initRooms(Room *rooms, int *roomCount)
{
    *roomCount = 6;

    rooms[0] = (Room){101, "AC",     2, 0, {{0}}};
    rooms[1] = (Room){102, "AC",     2, 0, {{0}}};
    rooms[2] = (Room){201, "Non-AC", 3, 0, {{0}}};
    rooms[3] = (Room){202, "Non-AC", 3, 0, {{0}}};
    rooms[4] = (Room){301, "AC",     2, 0, {{0}}};
    rooms[5] = (Room){302, "Non-AC", 4, 0, {{0}}};
}

/*
 * Allocate a room in two passes:
 * 1. Find a partially occupied room of the preferred type.
 * 2. If none is available, find an empty room of the preferred type.
 */
void allocateRoom(Student *student, Room *rooms, int roomCount)
{
    static int allocationCount = 0;
    register int i;
    const char *desiredType;
    Room *selectedRoom = NULL;
    FILE *fp;

    if (student == NULL || rooms == NULL) {
        printf("\nStudent or room record not found!\n");
        return;
    }

    if (student->isActive == 0) {
        printf("\nStudent is checked out and cannot be allocated a room!\n");
        return;
    }

    if (student->roomNumber > 0) {
        printf("\nStudent is already allocated to Room %d!\n",
               student->roomNumber);
        return;
    }

    desiredType = (student->preferredRoomType == 1) ? "AC" : "Non-AC";

    /* Pass 1: Search for a partially occupied matching room. */
    for (i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].roomType, desiredType) == 0 &&
            rooms[i].occupied > 0 &&
            rooms[i].occupied < rooms[i].capacity) {
            selectedRoom = &rooms[i];
            break;
        }
    }

    /* Pass 2: If no partially occupied room is found, search for an empty room. */
    if (selectedRoom == NULL) {
        for (i = 0; i < roomCount; i++) {
            if (strcmp(rooms[i].roomType, desiredType) == 0 &&
                rooms[i].occupied == 0 &&
                rooms[i].capacity > 0) {
                selectedRoom = &rooms[i];
                break;
            }
        }
    }

    if (selectedRoom == NULL) {
        printf("\nNo available %s room for %s!\n",
               desiredType, student->name);
        return;
    }

    if (selectedRoom->occupied >= MAX_OCCUPANTS) {
        printf("\nRoom occupant limit reached. Allocation cancelled.\n");
        return;
    }

    /* Update room and student records using pointers. */
    strncpy(selectedRoom->occupants[selectedRoom->occupied],
            student->name, NAME_LENGTH - 1);
    selectedRoom->occupants[selectedRoom->occupied][NAME_LENGTH - 1] = '\0';
    selectedRoom->occupied++;

    student->roomNumber = selectedRoom->roomNumber;
    allocationCount++;

    printf("\nRoom allocated successfully!\n");
    printf("Student : %s\n", student->name);
    printf("Room    : %d\n", selectedRoom->roomNumber);
    printf("Type    : %s\n", selectedRoom->roomType);
    printf("Total successful allocations: %d\n", allocationCount);

    /* Log the allocation to a file. */
    fp = fopen("allocation.txt", "a");
    if (fp == NULL) {
        printf("Warning: Could not open allocation.txt for logging.\n");
        return;
    }

    fprintf(fp, "Student ID: %d | Name: %s | Room: %d | Type: %s\n",
            student->studentId, student->name,
            selectedRoom->roomNumber, selectedRoom->roomType);
    fclose(fp);
}

/* Display room occupancy details */
void displayRooms(const Room *rooms, int roomCount)
{
    int i, j;

    printf("\n----- HOSTEL ROOM STATUS -----\n");

    for (i = 0; i < roomCount; i++) {
        printf("\nRoom Number: %d\n", rooms[i].roomNumber);
        printf("Room Type  : %s\n", rooms[i].roomType);
        printf("Occupancy  : %d/%d\n",
               rooms[i].occupied, rooms[i].capacity);

        for (j = 0; j < rooms[i].occupied; j++) {
            printf("Occupant   : %s\n", rooms[i].occupants[j]);
        }
    }
}

/* Demonstration of Module 2 */
int main(void)
{
    Room rooms[MAX_ROOMS];
    int roomCount;

    Student students[] = {
        {1001, "Arun",   1, 1, 0},
        {1002, "Priya",  1, 1, 0},
        {1003, "Kavin",  0, 1, 0},
        {1004, "Meena",  0, 1, 0}
    };
    int studentCount = (int)(sizeof(students) / sizeof(students[0]));
    int i;

    initRooms(rooms, &roomCount);

    printf("STUDENT HOSTEL ROOM ALLOCATION SYSTEM\n");
    printf("-------------------------------------\n");

    for (i = 0; i < studentCount; i++) {
        allocateRoom(&students[i], rooms, roomCount);
    }

    displayRooms(rooms, roomCount);

    return 0;
}

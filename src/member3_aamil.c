#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_ROOMS 50

// Student Structure
typedef struct
{
    int studentID;
    char name[50];
    int roomNumber;
    int isActive;
} Student;

// Room Structure
typedef struct
{
    int roomNumber;
    int capacity;
    int occupied;
} Room;


// Function to vacate a room
void vacateRoom(Student *student, Room *rooms, int roomCount)
{
    register int i;

    for (i = 0; i < roomCount; i++)
    {
        if (rooms[i].roomNumber == student->roomNumber)
        {
            if (rooms[i].occupied > 0)
            {
                rooms[i].occupied--;

                printf("\nRoom %d vacated successfully!",
                       rooms[i].roomNumber);

                printf("\nAvailable Beds: %d",
                       rooms[i].capacity - rooms[i].occupied);

                student->roomNumber = -1;
                return;
            }
            else
            {
                printf("\nNo occupied beds found in this room!");
                return;
            }
        }
    }

    printf("\nRoom not found!");
}


// Function to check out a student
void checkOutStudent(Student *students, int studentCount,
                     Room *rooms, int roomCount)
{
    int studentID;
    register int i;

    auto int status = 0;

    printf("\nEnter Student ID to Check-Out: ");
    scanf("%d", &studentID);

    // Search for student
    for (i = 0; i < studentCount; i++)
    {
        if (students[i].studentID == studentID)
        {
            status = 1;

            if (students[i].isActive == 0)
            {
                printf("\nStudent has already checked out!");
                return;
            }

            printf("\nStudent Found!");
            printf("\nStudent Name: %s", students[i].name);
            printf("\nRoom Number: %d", students[i].roomNumber);

            // Vacate allocated room
            vacateRoom(&students[i], rooms, roomCount);

            if (students[i].roomNumber == -1)
            {
                students[i].isActive = 0;

                printf("\n\nStudent Check-Out Successful!");
                printf("\nStudent ID: %d", students[i].studentID);
                printf("\nStudent Status: Checked Out");
            }

            return;
        }
    }

    if (status == 0)
    {
        printf("\nStudent ID not found!");
    }
}


// Function to display room availability
void displayRoomAvailability(Room *rooms, int roomCount)
{
    register int i;

    printf("\n\n========== ROOM AVAILABILITY ==========\n");

    for (i = 0; i < roomCount; i++)
    {
        printf("\nRoom Number       : %d", rooms[i].roomNumber);
        printf("\nTotal Capacity    : %d", rooms[i].capacity);
        printf("\nOccupied Beds     : %d", rooms[i].occupied);
        printf("\nAvailable Beds    : %d",
               rooms[i].capacity - rooms[i].occupied);

        printf("\n---------------------------------------\n");
    }
}


// Testing main function
int main()
{
    Student students[MAX_STUDENTS] =
    {
        {1001, "Arun", 101, 1},
        {1002, "Rahul", 101, 1},
        {1003, "Kumar", 102, 1},
        {1004, "Vijay", 103, 1}
    };

    Room rooms[MAX_ROOMS] =
    {
        {101, 3, 2},
        {102, 2, 1},
        {103, 4, 1}
    };

    int studentCount = 4;
    int roomCount = 3;
    int choice;

    do
    {
        printf("\n\n====== CHECK-OUT & ROOM VACATING ======");
        printf("\n1. Student Check-Out");
        printf("\n2. Display Room Availability");
        printf("\n3. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                checkOutStudent(students, studentCount,
                                rooms, roomCount);
                break;

            case 2:
                displayRoomAvailability(rooms, roomCount);
                break;

            case 3:
                printf("\nExiting Module...");
                break;

            default:
                printf("\nInvalid Choice!");
        }

    } while (choice != 3);

    return 0;
}

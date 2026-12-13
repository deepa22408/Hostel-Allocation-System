#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_ROOMS 50
#define MAX_OCCUPANTS 5

// EXTERN: Shared hostel base monthly fee rate across the application
extern float baseMonthlyRate;
float baseMonthlyRate = 3000.0f;

// UNION: Stores either a mobile number or a landline number
typedef union {
    char mobile[20];
    char landline[20];
} GuardianContact;

// STRUCTURE 1: Student record
typedef struct {
    int studentID;
    char name[50];
    int age;
    char department[50];
    char guardianName[50];
    int contactType;          // 1 = Mobile, 2 = Landline
    GuardianContact contact;
    int preferredRoomType;    // 1 = AC, 2 = Non-AC
    int roomNumber;           // 0 or -1 when unassigned/checked out
    int isActive;             // 1 = Active/Checked-in, 0 = Checked-out
} Student;

// STRUCTURE 2: Room record
typedef struct {
    int roomNumber;
    char roomType[20];        // "AC" or "Non-AC"
    int capacity;
    int occupied;
    char occupants[MAX_OCCUPANTS][50];
} Room;

// STRUCTURE 3: Hostel fee record
typedef struct {
    int studentID;
    char studentName[50];
    int roomNumber;
    char roomType[20];
    int months;
    float monthlyRate;
    float totalFee;
    float amountPaid;
    float balanceDue;
} HostelFee;

// Clear leftover characters in stdin
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // discard unread input
    }
}

// Read string safely without trailing newline
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        buf[strcspn(buf, "\n")] = '\0';
    }
}

// Read integer safely
int readIntPrompt(const char *prompt) {
    char buf[100];
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        return atoi(buf);
    }
    return -1;
}

// Read float safely
float readFloatPrompt(const char *prompt) {
    char buf[100];
    printf("%s", prompt);
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        return (float)atof(buf);
    }
    return -1.0f;
}

// Initialize sample rooms array
void initRooms(Room *rooms, int *roomCount) {
    *roomCount = 6;
    rooms[0] = (Room){101, "AC",     2, 0, {{0}}};
    rooms[1] = (Room){102, "AC",     2, 0, {{0}}};
    rooms[2] = (Room){201, "Non-AC", 3, 0, {{0}}};
    rooms[3] = (Room){202, "Non-AC", 3, 0, {{0}}};
    rooms[4] = (Room){301, "AC",     2, 0, {{0}}};
    rooms[5] = (Room){302, "Non-AC", 4, 0, {{0}}};
}

// Find student pointer by ID
Student *findStudent(Student *students, int studentCount, int id, int activeOnly) {
    register int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].studentID == id) {
            if (!activeOnly || students[i].isActive == 1) {
                return &students[i];
            }
        }
    }
    return NULL;
}

// Find room pointer by room number
Room *findRoomByNumber(Room *rooms, int roomCount, int roomNumber) {
    register int i;
    for (i = 0; i < roomCount; i++) {
        if (rooms[i].roomNumber == roomNumber) {
            return &rooms[i];
        }
    }
    return NULL;
}

// PART 1: Register a new student and log to file
void registerStudent(Student *students, int *studentCount) {
    if (*studentCount >= MAX_STUDENTS) {
        printf("\nStudent capacity (%d) reached!\n", MAX_STUDENTS);
        return;
    }

    int id = readIntPrompt("\nEnter Student ID: ");
    if (id <= 0) {
        printf("Invalid Student ID!\n");
        return;
    }

    if (findStudent(students, *studentCount, id, 0) != NULL) {
        printf("Student ID %d already exists!\n", id);
        return;
    }

    Student *s = &students[*studentCount];
    s->studentID = id;

    printf("Enter Student Name: ");
    readLine(s->name, sizeof(s->name));

    s->age = readIntPrompt("Enter Age: ");
    if (s->age <= 0) {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter Department: ");
    readLine(s->department, sizeof(s->department));

    printf("Enter Guardian Name: ");
    readLine(s->guardianName, sizeof(s->guardianName));

    printf("\nGuardian Contact Type:\n1. Mobile Number\n2. Landline Number\n");
    s->contactType = readIntPrompt("Enter choice (1 or 2): ");

    if (s->contactType == 1) {
        printf("Enter Mobile Number: ");
        readLine(s->contact.mobile, sizeof(s->contact.mobile));
    } else if (s->contactType == 2) {
        printf("Enter Landline Number: ");
        readLine(s->contact.landline, sizeof(s->contact.landline));
    } else {
        printf("Invalid contact type!\n");
        return;
    }

    printf("\nPreferred Room Type:\n1. AC\n2. Non-AC\n");
    s->preferredRoomType = readIntPrompt("Enter preference (1 or 2): ");
    if (s->preferredRoomType != 1 && s->preferredRoomType != 2) {
        printf("Invalid preference; defaulting to Non-AC.\n");
        s->preferredRoomType = 2;
    }

    s->roomNumber = 0;
    s->isActive = 1;
    (*studentCount)++;

    // FILE POINTER: Save student registration record
    FILE *fp = fopen("students.txt", "a");
    if (fp != NULL) {
        const char *contactVal = (s->contactType == 1) ? s->contact.mobile : s->contact.landline;
        fprintf(fp, "ID: %d | Name: %s | Age: %d | Dept: %s | Guardian: %s | %s: %s | Pref: %s\n",
                s->studentID,
                s->name,
                s->age,
                s->department,
                s->guardianName,
                (s->contactType == 1) ? "Mobile" : "Landline",
                contactVal,
                (s->preferredRoomType == 1) ? "AC" : "Non-AC");
        fclose(fp);
    }

    printf("\nStudent Registered Successfully!\n");
}

// PART 2: Smart room allocation using pointers, static, and register
void allocateRoom(Student *student, Room *rooms, int roomCount) {
    // STATIC: Tracks total successful allocations across calls
    static int allocationCount = 0;

    if (student == NULL) {
        printf("\nStudent record not found!\n");
        return;
    }

    if (student->isActive == 0) {
        printf("\nStudent is checked out and cannot be allocated a room!\n");
        return;
    }

    if (student->roomNumber > 0) {
        printf("\nStudent is already allocated to Room %d!\n", student->roomNumber);
        return;
    }

    const char *desiredType = (student->preferredRoomType == 1) ? "AC" : "Non-AC";
    Room *roomPtr = rooms;
    Room *selectedRoom = NULL;

    // REGISTER: Loop counter for searching rooms
    register int i;

    // Preference 1: Share a partially occupied room of matching type
    for (i = 0; i < roomCount; i++) {
        if (strcmp(roomPtr[i].roomType, desiredType) == 0 &&
            roomPtr[i].occupied > 0 &&
            roomPtr[i].occupied < roomPtr[i].capacity &&
            roomPtr[i].occupied < MAX_OCCUPANTS) {
            selectedRoom = &roomPtr[i];
            break;
        }
    }

    // Preference 2: Use an empty room of matching type
    if (selectedRoom == NULL) {
        for (i = 0; i < roomCount; i++) {
            if (strcmp(roomPtr[i].roomType, desiredType) == 0 &&
                roomPtr[i].occupied == 0 &&
                roomPtr[i].capacity > 0) {
                selectedRoom = &roomPtr[i];
                break;
            }
        }
    }

    if (selectedRoom == NULL) {
        printf("\nNo available %s rooms found!\n", desiredType);
        return;
    }

    strncpy(selectedRoom->occupants[selectedRoom->occupied], student->name, 49);
    selectedRoom->occupants[selectedRoom->occupied][49] = '\0';
    selectedRoom->occupied++;
    student->roomNumber = selectedRoom->roomNumber;
    allocationCount++;

    // FILE POINTER: Save room allocation record
    FILE *fp = fopen("allocation.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "Student ID: %d | Name: %s | Room: %d (%s) | Total Allocations: %d\n",
                student->studentID,
                student->name,
                selectedRoom->roomNumber,
                selectedRoom->roomType,
                allocationCount);
        fclose(fp);
    }

    printf("\nRoom Allocated Successfully!\n");
    printf("Room Number       : %d (%s)\n", selectedRoom->roomNumber, selectedRoom->roomType);
    printf("Occupied / Cap    : %d / %d\n", selectedRoom->occupied, selectedRoom->capacity);
    printf("Total Allocations : %d\n", allocationCount);
}

// PART 3: Vacate room and check out student
void vacateRoom(Student *student, Room *rooms, int roomCount) {
    if (student == NULL) {
        printf("\nStudent record not found!\n");
        return;
    }

    if (student->roomNumber <= 0) {
        printf("\nStudent %s (ID: %d) does not have an allocated room!\n",
               student->name, student->studentID);
        student->isActive = 0;
        return;
    }

    Room *room = findRoomByNumber(rooms, roomCount, student->roomNumber);
    if (room == NULL) {
        printf("\nAllocated room %d not found in room list!\n", student->roomNumber);
        return;
    }

    register int i;
    int removedSlot = -1;

    for (i = 0; i < room->occupied; i++) {
        if (strcmp(room->occupants[i], student->name) == 0) {
            removedSlot = i;
            break;
        }
    }

    if (removedSlot != -1) {
        for (i = removedSlot; i < room->occupied - 1; i++) {
            strcpy(room->occupants[i], room->occupants[i + 1]);
        }
        room->occupants[room->occupied - 1][0] = '\0';
    }

    if (room->occupied > 0) {
        room->occupied--;
    }

    int vacatedRoomNo = student->roomNumber;
    student->roomNumber = -1;
    student->isActive = 0;

    // FILE POINTER: Save check-out / vacating record
    FILE *fp = fopen("checkout.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "Student ID: %d | Name: %s | Vacated Room: %d\n",
                student->studentID, student->name, vacatedRoomNo);
        fclose(fp);
    }

    printf("\nCheck-Out & Room Vacating Successful!\n");
    printf("Student ID        : %d\n", student->studentID);
    printf("Vacated Room      : %d\n", vacatedRoomNo);
    printf("Available Beds    : %d\n", room->capacity - room->occupied);
}

// PART 4: Calculate hostel fee using auto and extern, and save payment record
void calculateHostelFee(Student *student, Room *rooms, int roomCount,
                        HostelFee *records, int *feeCount) {
    if (student == NULL) {
        printf("\nStudent record not found!\n");
        return;
    }

    if (*feeCount >= MAX_STUDENTS) {
        printf("\nFee record limit reached!\n");
        return;
    }

    // AUTO: Local variables for fee calculation
    auto float rate = baseMonthlyRate;
    auto int months = 0;
    auto float paid = 0.0f;
    auto float total = 0.0f;
    auto float balance = 0.0f;

    const char *roomTypeLabel = (student->preferredRoomType == 1) ? "AC" : "Non-AC";
    if (student->roomNumber > 0) {
        Room *r = findRoomByNumber(rooms, roomCount, student->roomNumber);
        if (r != NULL) {
            roomTypeLabel = r->roomType;
        }
    }

    if (strcmp(roomTypeLabel, "AC") == 0) {
        rate = baseMonthlyRate + 1500.0f;
    }

    months = readIntPrompt("\nEnter Number of Months: ");
    if (months <= 0) {
        printf("Invalid number of months!\n");
        return;
    }

    paid = readFloatPrompt("Enter Amount Paid (Rs.): ");
    if (paid < 0.0f) {
        printf("Invalid payment amount!\n");
        return;
    }

    total = rate * (float)months;
    balance = total - paid;

    HostelFee *fee = &records[*feeCount];
    fee->studentID = student->studentID;
    strncpy(fee->studentName, student->name, 49);
    fee->studentName[49] = '\0';
    fee->roomNumber = (student->roomNumber > 0) ? student->roomNumber : 0;
    strncpy(fee->roomType, roomTypeLabel, 19);
    fee->roomType[19] = '\0';
    fee->months = months;
    fee->monthlyRate = rate;
    fee->totalFee = total;
    fee->amountPaid = paid;
    fee->balanceDue = balance;
    (*feeCount)++;

    // FILE POINTER: Save payment record
    FILE *fp = fopen("payments.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "Student ID: %d | Name: %s | Room: %d (%s) | Months: %d | Total: %.2f | Paid: %.2f | Balance: %.2f\n",
                fee->studentID,
                fee->studentName,
                fee->roomNumber,
                fee->roomType,
                fee->months,
                fee->totalFee,
                fee->amountPaid,
                fee->balanceDue);
        fclose(fp);
    }

    printf("\n--- Hostel Fee Summary ---\n");
    printf("Student      : %s (ID: %d)\n", fee->studentName, fee->studentID);
    printf("Monthly Rate : Rs. %.2f\n", fee->monthlyRate);
    printf("Total Fee    : Rs. %.2f\n", fee->totalFee);
    printf("Amount Paid  : Rs. %.2f\n", fee->amountPaid);
    printf("Balance Due  : Rs. %.2f\n", fee->balanceDue);
}

// Display room availability and occupants
void displayRoomAvailability(Room *rooms, int roomCount) {
    register int i, j;
    printf("\n========== ROOM AVAILABILITY ==========\n");
    for (i = 0; i < roomCount; i++) {
        printf("\nRoom Number    : %d (%s)", rooms[i].roomNumber, rooms[i].roomType);
        printf("\nCapacity       : %d", rooms[i].capacity);
        printf("\nOccupied Beds  : %d", rooms[i].occupied);
        printf("\nAvailable Beds : %d", rooms[i].capacity - rooms[i].occupied);
        printf("\nOccupants      : ");
        if (rooms[i].occupied == 0) {
            printf("None");
        } else {
            for (j = 0; j < rooms[i].occupied; j++) {
                printf("%s%s", rooms[i].occupants[j], (j < rooms[i].occupied - 1) ? ", " : "");
            }
        }
        printf("\n---------------------------------------\n");
    }
}

// Display student records
void displayStudents(Student *students, int studentCount) {
    register int i;
    if (studentCount == 0) {
        printf("\nNo students registered yet.\n");
        return;
    }

    printf("\n========== REGISTERED STUDENTS ==========\n");
    for (i = 0; i < studentCount; i++) {
        Student *s = &students[i];
        printf("\nID         : %d", s->studentID);
        printf("\nName       : %s", s->name);
        printf("\nAge        : %d", s->age);
        printf("\nDepartment : %s", s->department);
        printf("\nGuardian   : %s", s->guardianName);
        if (s->contactType == 1) {
            printf("\nMobile     : %s", s->contact.mobile);
        } else {
            printf("\nLandline   : %s", s->contact.landline);
        }
        printf("\nRoom No.   : %d", s->roomNumber);
        printf("\nStatus     : %s", s->isActive ? "Checked In (Active)" : "Checked Out");
        printf("\n-----------------------------------------\n");
    }
}

// Generate consolidated hostel report file and print summary
void generateHostelReport(Student *students, int studentCount,
                          Room *rooms, int roomCount,
                          HostelFee *fees, int feeCount) {
    register int i;
    int totalCapacity = 0, totalOccupied = 0;
    float totalBilled = 0.0f, totalPaid = 0.0f, totalDue = 0.0f;

    for (i = 0; i < roomCount; i++) {
        totalCapacity += rooms[i].capacity;
        totalOccupied += rooms[i].occupied;
    }

    for (i = 0; i < feeCount; i++) {
        totalBilled += fees[i].totalFee;
        totalPaid += fees[i].amountPaid;
        totalDue += fees[i].balanceDue;
    }

    printf("\n========== HOSTEL SUMMARY REPORT ==========\n");
    printf("Total Registered Students : %d\n", studentCount);
    printf("Total Bed Capacity        : %d\n", totalCapacity);
    printf("Occupied Beds             : %d\n", totalOccupied);
    printf("Available Beds            : %d\n", totalCapacity - totalOccupied);
    printf("Base Monthly Rate         : Rs. %.2f\n", baseMonthlyRate);
    printf("Total Billed Fees         : Rs. %.2f\n", totalBilled);
    printf("Total Collected           : Rs. %.2f\n", totalPaid);
    printf("Total Balance Due         : Rs. %.2f\n", totalDue);
    printf("===========================================\n");

    FILE *fp = fopen("hostel_report.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "STUDENT HOSTEL ROOM ALLOCATION REPORT\n");
        fprintf(fp, "====================================\n");
        fprintf(fp, "Registered Students : %d\n", studentCount);
        fprintf(fp, "Total Capacity      : %d\n", totalCapacity);
        fprintf(fp, "Occupied Beds       : %d\n", totalOccupied);
        fprintf(fp, "Available Beds      : %d\n", totalCapacity - totalOccupied);
        fprintf(fp, "Base Monthly Rate   : %.2f\n", baseMonthlyRate);
        fprintf(fp, "Total Billed        : %.2f\n", totalBilled);
        fprintf(fp, "Total Paid          : %.2f\n", totalPaid);
        fprintf(fp, "Total Balance Due   : %.2f\n", totalDue);
        fclose(fp);
        printf("Report written to 'hostel_report.txt'.\n");
    }
}

// PART 5: Main menu and integration
int main(void) {
    Student students[MAX_STUDENTS];
    Room rooms[MAX_ROOMS];
    HostelFee feeRecords[MAX_STUDENTS];

    int studentCount = 0;
    int roomCount = 0;
    int feeCount = 0;
    int choice;

    initRooms(rooms, &roomCount);

    do {
        printf("\n===========================================");
        printf("\n STUDENT HOSTEL ROOM ALLOCATION SYSTEM");
        printf("\n===========================================");
        printf("\n1. Register Student");
        printf("\n2. Allocate Room");
        printf("\n3. Check-Out / Vacate Room");
        printf("\n4. Calculate Hostel Fee");
        printf("\n5. Display Students");
        printf("\n6. Display Room Availability");
        printf("\n7. Generate Hostel Report");
        printf("\n8. Exit");
        printf("\n-------------------------------------------");

        choice = readIntPrompt("\nEnter your choice: ");

        switch (choice) {
            case 1:
                registerStudent(students, &studentCount);
                break;

            case 2: {
                int id = readIntPrompt("\nEnter Student ID for Room Allocation: ");
                Student *s = findStudent(students, studentCount, id, 0);
                if (s != NULL) {
                    allocateRoom(s, rooms, roomCount);
                } else {
                    printf("\nStudent ID %d not found!\n", id);
                }
                break;
            }

            case 3: {
                int id = readIntPrompt("\nEnter Student ID for Check-Out: ");
                Student *s = findStudent(students, studentCount, id, 0);
                if (s != NULL) {
                    vacateRoom(s, rooms, roomCount);
                } else {
                    printf("\nStudent ID %d not found!\n", id);
                }
                break;
            }

            case 4: {
                int id = readIntPrompt("\nEnter Student ID for Fee Calculation: ");
                Student *s = findStudent(students, studentCount, id, 0);
                if (s != NULL) {
                    calculateHostelFee(s, rooms, roomCount, feeRecords, &feeCount);
                } else {
                    printf("\nStudent ID %d not found!\n", id);
                }
                break;
            }

            case 5:
                displayStudents(students, studentCount);
                break;

            case 6:
                displayRoomAvailability(rooms, roomCount);
                break;

            case 7:
                generateHostelReport(students, studentCount, rooms, roomCount, feeRecords, feeCount);
                break;

            case 8:
                printf("\nExiting Student Hostel Room Allocation System...\n");
                break;

            default:
                printf("\nInvalid choice! Please select between 1 and 8.\n");
        }
    } while (choice != 8);

    return 0;
}

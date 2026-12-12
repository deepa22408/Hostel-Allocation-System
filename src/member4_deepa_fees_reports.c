#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

extern float baseMonthlyRate;

// STRUCTURE: Hostel fee record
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
        if (r != NULL) roomTypeLabel = r->roomType;
    }

    if (strcmp(roomTypeLabel, "AC") == 0) {
        rate = baseMonthlyRate + 1500.0f;
    }

    months = readIntPrompt("\nEnter Number of Months: ");
    if (months <= 0) { printf("Invalid number of months!\n"); return; }

    paid = readFloatPrompt("Enter Amount Paid (Rs.): ");
    if (paid < 0.0f) { printf("Invalid payment amount!\n"); return; }

    total = rate * (float)months;
    balance = total - paid;

    HostelFee *rec = &records[*feeCount];
    rec->studentID = student->studentID;
    strcpy(rec->studentName, student->name);
    rec->roomNumber = student->roomNumber;
    strcpy(rec->roomType, roomTypeLabel);
    rec->months = months;
    rec->monthlyRate = rate;
    rec->totalFee = total;
    rec->amountPaid = paid;
    rec->balanceDue = balance;
    (*feeCount)++;

    printf("\n--- Hostel Fee Summary ---\n");
    printf("Student      : %s (ID: %d)\n", rec->studentName, rec->studentID);
    printf("Monthly Rate : Rs. %.2f\n", rec->monthlyRate);
    printf("Total Fee    : Rs. %.2f\n", rec->totalFee);
    printf("Amount Paid  : Rs. %.2f\n", rec->amountPaid);
    printf("Balance Due  : Rs. %.2f\n", rec->balanceDue);

    FILE *fp = fopen("payments.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d | %s | %s | Months: %d | Total: %.2f | Paid: %.2f | Due: %.2f\n",
                rec->studentID, rec->studentName, rec->roomType,
                rec->months, rec->totalFee, rec->amountPaid, rec->balanceDue);
        fclose(fp);
    }
}

// Generate consolidated summary report and export to hostel_report.txt
void generateHostelReport(Student *students, int studentCount,
                          Room *rooms, int roomCount,
                          HostelFee *records, int feeCount) {
    register int i;
    int totalCapacity = 0, totalOccupied = 0;
    float totalBilled = 0.0f, totalCollected = 0.0f, totalBalance = 0.0f;

    for (i = 0; i < roomCount; i++) {
        totalCapacity += rooms[i].capacity;
        totalOccupied += rooms[i].occupied;
    }
    for (i = 0; i < feeCount; i++) {
        totalBilled += records[i].totalFee;
        totalCollected += records[i].amountPaid;
        totalBalance += records[i].balanceDue;
    }

    printf("\n=========== HOSTEL SUMMARY REPORT ===========\n");
    printf("Total Registered Students : %d\n", studentCount);
    printf("Total Bed Capacity        : %d\n", totalCapacity);
    printf("Occupied Beds             : %d\n", totalOccupied);
    printf("Available Beds            : %d\n", totalCapacity - totalOccupied);
    printf("Base Monthly Rate         : Rs. %.2f\n", baseMonthlyRate);
    printf("Total Billed Fees         : Rs. %.2f\n", totalBilled);
    printf("Total Collected           : Rs. %.2f\n", totalCollected);
    printf("Total Balance Due         : Rs. %.2f\n", totalBalance);
    printf("=============================================\n");

    FILE *fp = fopen("hostel_report.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "=========== HOSTEL SUMMARY REPORT ===========\n");
        fprintf(fp, "Total Registered Students : %d\n", studentCount);
        fprintf(fp, "Total Bed Capacity        : %d\n", totalCapacity);
        fprintf(fp, "Occupied Beds             : %d\n", totalOccupied);
        fprintf(fp, "Available Beds            : %d\n", totalCapacity - totalOccupied);
        fprintf(fp, "Base Monthly Rate         : Rs. %.2f\n", baseMonthlyRate);
        fprintf(fp, "Total Billed Fees         : Rs. %.2f\n", totalBilled);
        fprintf(fp, "Total Collected           : Rs. %.2f\n", totalCollected);
        fprintf(fp, "Total Balance Due         : Rs. %.2f\n", totalBalance);
        fprintf(fp, "=============================================\n");
        fclose(fp);
        printf("Report written to 'hostel_report.txt'.\n");
    }
}

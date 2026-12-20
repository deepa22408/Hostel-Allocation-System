#ifndef HOSTEL_H
#define HOSTEL_H

#include <stdio.h>
#include <stdlib.h>

// Global hostel settings
extern float hostelFeePerDay;
extern int totalHostelRooms;

// Function declarations of Member 1
void studentRegistration();
void displayStudents();

// Function declarations of Member 2
void setupRooms();
void allocateRoom();

// Function declarations of Member 3
void studentCheckout();
void vacateRoom();

// Function declarations of Member 4
void calculateFees();
void generateReport();

#endif

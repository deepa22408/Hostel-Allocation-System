# Student Hostel Room Allocation System (C)

A console-based **Student Hostel Room Allocation System** written in C that manages student registration, AC/Non-AC room allocation, check-out/vacating, fee calculations, room availability tracking, and summary report generation (`hostel_report.txt`).

## Team Members (5 Collaborators)
1. **Member 1** – Student Registration & Input Validation (`Choice 1`)
2. **Member 2** – Room Allocation & Occupancy Management (`Choice 2`)
3. **Member 3** – Check-Out / Vacate Room Module (`Choice 3`)
4. **Member 4** – Hostel Fee Calculation & Reports (`Choice 4 & 7`)
5. **Member 5** – Student & Room Availability Display (`Choice 5 & 6`)

## Features
- **Register Student:** Stores student ID, name, age, department, guardian contact (mobile/landline), and AC/Non-AC preference.
- **Allocate Room:** Assigns available beds in AC (e.g., Room 101) or Non-AC (e.g., Room 302) rooms.
- **Check-Out / Vacate Room:** Frees up beds and updates student status to `Checked Out`.
- **Calculate Hostel Fee:** Computes total fee based on monthly rate and duration, tracks amount paid, and calculates balance due.
- **Display Students & Room Availability:** Lists all registered student records and real-time room occupancy.
- **Generate Hostel Report:** Prints a complete summary and exports it to `hostel_report.txt`.

## Program Execution & Output Screenshots

### 1. Register Student (Choice 1)
![Register Student](screenshots/01_register_student.png)

### 2. Allocate Room (Choice 2)
![Allocate Room](screenshots/02_allocate_room.png)

### 3. Check-Out / Vacate Room (Choice 3)
![Check-Out Room](screenshots/03_checkout_room.png)

### 4. Calculate Hostel Fee & Display Students (Choice 4 & 5)
![Calculate Fee](screenshots/04_fee_calculation.png)

### 5. Student Details & Room Availability (Choice 5 & 6)
![Room Availability](screenshots/05_display_students_rooms.png)

### 6. Generate Hostel Summary Report (Choice 7)
![Summary Report](screenshots/06_hostel_summary_report.png)

### 7. Report Export (`hostel_report.txt`) & Exit (Choice 8)
![Report Saved and Exit](screenshots/07_report_saved_exit.png)

## How to Compile & Run
```bash
gcc src/hostel.c -o hostel
./hostel
```

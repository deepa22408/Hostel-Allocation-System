#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX
STUDENTS 100
_
// UNION: Stores either a mobile number or a landline number
typedef union {
char mobile[20];
char landline[20];
} GuardianContact;
// STRUCTURE: Student record
typedef struct {
int studentID;
char name[50];
int age;
char department[50];
char guardianName[50];
int contactType; GuardianContact contact;
int preferredRoomType; int roomNumber; int isActive; } Student;
// 1 = Mobile, 2 = Landline
// 1 = AC, 2 = Non-AC
// 0 when unassigned,
// 1 = Active, 0 = Checked Out
-1 when checked out
void readLine(char *buf, int size) {
if (fgets(buf, size, stdin) != NULL) {
buf[strcspn(buf,
"\n")] =
'\0'
;
}
}
int readIntPrompt(const char *prompt) {
char buf[100];
printf("%s"
, prompt);
if (fgets(buf, sizeof(buf), stdin) != NULL) {
return atoi(buf);
}
return -1;
// Find student pointer by ID
Student *findStudent(Student *students, int studentCount, int id, int activeOnly)
}
{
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

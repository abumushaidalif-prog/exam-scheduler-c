#include "common.h"
#include "data.h"
#include "schedule.h"
#include "seating.h"
#include "fileio.h"

int main(void) {
    int ch;
    loadData();

    do {
        printf("\n===== EXAM SCHEDULER =====\n");
        printf("1. Add Student\n");
        printf("2. Add Course\n");
        printf("3. Add Room\n");
        printf("4. Enroll Student\n");
        printf("5. Generate Timetable\n");
        printf("6. Allocate Seats\n");
        printf("7. Show Timetable\n");
        printf("8. Student Lookup (exam schedule)\n");
        printf("9. Room Seating Grid\n");
        printf("10. Show Enrollment Matrix\n");
        printf("11. Set Exam Days/Slots\n");
        printf("12. Show Conflict Matrix\n");
        printf("13. Student Seat Lookup\n");
        printf("14. Room Utilization Report\n");
        printf("0. Save & Exit\n");
        printf("Choice: ");

        if (scanf("%d", &ch) != 1) {
            while (getchar() != '\n');
            ch = -1;
        }

        switch (ch) {
            case 1: addStudent(); break;
            case 2: addCourse(); break;
            case 3: addRoom(); break;
            case 4: enrollStudent(); break;
            case 5:
                buildConflictMatrix();
                if (scheduleCourses())
                    printf("Timetable generated successfully. Use menu 7 to view.\n");
                break;
            case 6: allocateRoomsAndSeats(); break;
            case 7: printTimetable(); break;
            case 8: {
                int id;
                printf("Student ID: ");
                if (scanf("%d", &id) == 1) showStudentSchedule(id);
                else while (getchar() != '\n');
                break;
            }
            case 9: roomGridMenu(); break;
            case 10: printEnrollMatrix(); break;
            case 11: setExamPeriod(); break;
            case 12: printConflictMatrix(); break;
            case 13: {
                int id;
                printf("Student ID: ");
                if (scanf("%d", &id) == 1) printStudentSeat(id);
                else while (getchar() != '\n');
                break;
            }
            case 14: printUtilization(); break;
            case 0: saveData(); printf("Goodbye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (ch != 0);

    return 0;
}
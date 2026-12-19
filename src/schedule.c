#include "common.h"
#include "data.h"
#include "schedule.h"

/* Slot er shomoy (display er jonno) */
static const char *slotTime[MAX_SLOTS] = {
    "09:00 AM", "12:00 PM", "03:00 PM", "06:00 PM"
};

/* ---- Set number of exam days and slots per day ---- */
void setExamPeriod(void) {
    int d, s;
    printf("Number of exam days (1-%d): ", MAX_DAYS);
    if (scanf("%d", &d) != 1 || d < 1 || d > MAX_DAYS) {
        printf("Invalid number of days!\n");
        while (getchar() != '\n');
        return;
    }
    printf("Slots per day (1-%d): ", MAX_SLOTS);
    if (scanf("%d", &s) != 1 || s < 1 || s > MAX_SLOTS) {
        printf("Invalid number of slots!\n");
        while (getchar() != '\n');
        return;
    }
    while (getchar() != '\n');
    numDays = d;
    numSlots = s;
    printf("Exam period set: %d day(s) x %d slot(s) = %d total slots.\n",
           numDays, numSlots, numDays * numSlots);
}

/* ---- Step 1: conflict matrix banano ---- */
void buildConflictMatrix(void) {
    int s, a, b;

    /* age sob 0 kore nao */
    for (a = 0; a < courseCount; a++)
        for (b = 0; b < courseCount; b++)
            conflict[a][b] = 0;

    /* protita student er jonno: tar enrolled course gulor jora conflict */
    for (s = 0; s < studentCount; s++) {
        for (a = 0; a < courseCount; a++) {
            if (!enroll[s][a]) continue;
            for (b = a + 1; b < courseCount; b++) {
                if (enroll[s][b]) {
                    conflict[a][b] = 1;
                    conflict[b][a] = 1;   /* symmetric */
                }
            }
        }
    }
}

/* ---- Conflict matrix print ---- */
void printConflictMatrix(void) {
    int a, b;
    if (courseCount == 0) {
        printf("No courses.\n");
        return;
    }
    buildConflictMatrix();
    printf("\n%-9s", "");
    for (b = 0; b < courseCount; b++) printf("%-9s", courses[b].code);
    printf("\n");
    for (a = 0; a < courseCount; a++) {
        printf("%-9s", courses[a].code);
        for (b = 0; b < courseCount; b++) printf("%-9d", conflict[a][b]);
        printf("\n");
    }
}

/* ---- Ekta course er koyta conflict (graph er degree) ---- */
static int countConflicts(int c) {
    int j, n = 0;
    for (j = 0; j < courseCount; j++) n += conflict[c][j];
    return n;
}

/* ---- Step 2: Greedy graph coloring ---- */
/* return 1 = shob course schedule hoyeche, 0 = infeasible */
int scheduleCourses(void) {
    int order[MAX_COURSES];
    int i, j, k, c, totalSlots;

    if (courseCount == 0) {
        printf("No courses to schedule!\n");
        return 0;
    }
    if (numDays < 1 || numSlots < 1) {
        printf("Invalid exam period! Set days and slots first.\n");
        return 0;
    }

    buildConflictMatrix();

    /* shob course ke "unscheduled" mark koro */
    for (i = 0; i < courseCount; i++) {
        order[i] = i;
        courses[i].day = -1;
        courses[i].slot = -1;
    }

    /* Bubble sort: beshi conflict wala course age.
       Conflict soman hole beshi student wala course age. */
    for (i = 0; i < courseCount - 1; i++) {
        for (j = 0; j < courseCount - i - 1; j++) {
            int a = order[j], b = order[j + 1];
            int ca = countConflicts(a), cb = countConflicts(b);
            if (ca < cb ||
                (ca == cb && courses[a].studentCount < courses[b].studentCount)) {
                int t = order[j];
                order[j] = order[j + 1];
                order[j + 1] = t;
            }
        }
    }

    totalSlots = numDays * numSlots;

    /* protita course ke prothom valid slot dao */
    for (i = 0; i < courseCount; i++) {
        int placed = 0;
        c = order[i];
        for (k = 0; k < totalSlots && !placed; k++) {
            int ok = 1;
            for (j = 0; j < courseCount; j++) {
                if (conflict[c][j] && courses[j].day != -1 &&
                    courses[j].day * numSlots + courses[j].slot == k) {
                    ok = 0;     /* conflicting course ei slot e already ache */
                    break;
                }
            }
            if (ok) {
                courses[c].day  = k / numSlots;
                courses[c].slot = k % numSlots;
                placed = 1;
            }
        }
        if (!placed) {
            printf("INFEASIBLE: course %s cannot be scheduled with %d day(s) x %d slot(s).\n",
                   courses[c].code, numDays, numSlots);
            printf("Increase the number of days or slots.\n");
            /* adha schedule rekhe lav nai, sob reset */
            for (j = 0; j < courseCount; j++) {
                courses[j].day = -1;
                courses[j].slot = -1;
            }
            return 0;
        }
    }
    return 1;
}

/* ---- Timetable print ---- */
void printTimetable(void) {
    int d, s, c, any = 0;
    for (c = 0; c < courseCount; c++)
        if (courses[c].day != -1) any = 1;
    if (!any) {
        printf("No timetable yet. Generate it first (menu 5).\n");
        return;
    }

    printf("\n========== EXAM TIMETABLE ==========\n");
    for (d = 0; d < numDays; d++) {
        printf("\nDay %d\n", d + 1);
        for (s = 0; s < numSlots; s++) {
            int found = 0;
            printf("  Slot %d (%s): ", s + 1, slotTime[s]);
            for (c = 0; c < courseCount; c++) {
                if (courses[c].day == d && courses[c].slot == s) {
                    if (found) printf(", ");
                    printf("%s [%d students, %d min]", courses[c].code,
                           courses[c].studentCount, courses[c].duration);
                    found = 1;
                }
            }
            if (!found) printf("-");
            printf("\n");
        }
    }

    /* je course schedule hoyni (jodi thake) */
    for (c = 0; c < courseCount; c++)
        if (courses[c].day == -1)
            printf("\nNot scheduled: %s\n", courses[c].code);
}

/* ---- Student er exam schedule ---- */
void showStudentSchedule(int sid) {
    int s = findStudent(sid), c, count = 0;
    if (s == -1) {
        printf("Student not found!\n");
        return;
    }
    printf("\nStudent: %d - %s\n", students[s].id, students[s].name);
    for (c = 0; c < courseCount; c++) {
        if (!enroll[s][c]) continue;
        count++;
        if (courses[c].day == -1)
            printf("  %-8s %-25s : not scheduled\n", courses[c].code, courses[c].title);
        else
            printf("  %-8s %-25s : Day %d, Slot %d (%s)\n",
                   courses[c].code, courses[c].title,
                   courses[c].day + 1, courses[c].slot + 1,
                   slotTime[courses[c].slot]);
    }
    if (count == 0) printf("  Not enrolled in any course.\n");
}
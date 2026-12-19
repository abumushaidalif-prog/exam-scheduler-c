#include "common.h"
#include "data.h"
#include "fileio.h"

#define STUDENT_FILE "data/students.txt"
#define COURSE_FILE  "data/courses.txt"
#define ROOM_FILE    "data/rooms.txt"
#define ENROLL_FILE  "data/enroll.txt"
#define CONFIG_FILE  "data/config.txt"

/* ================= SAVE ================= */
void saveData(void) {
    FILE *fp;
    int s, c, r;

    /* students: id|name */
    fp = fopen(STUDENT_FILE, "w");
    if (!fp) { printf("Cannot write %s\n", STUDENT_FILE); return; }
    for (s = 0; s < studentCount; s++)
        fprintf(fp, "%d|%s\n", students[s].id, students[s].name);
    fclose(fp);

    /* courses: code|title|duration|day|slot */
    fp = fopen(COURSE_FILE, "w");
    if (!fp) { printf("Cannot write %s\n", COURSE_FILE); return; }
    for (c = 0; c < courseCount; c++)
        fprintf(fp, "%s|%s|%d|%d|%d\n", courses[c].code, courses[c].title,
                courses[c].duration, courses[c].day, courses[c].slot);
    fclose(fp);

    /* rooms: name rows cols */
    fp = fopen(ROOM_FILE, "w");
    if (!fp) { printf("Cannot write %s\n", ROOM_FILE); return; }
    for (r = 0; r < roomCount; r++)
        fprintf(fp, "%s %d %d\n", rooms[r].name, rooms[r].rows, rooms[r].cols);
    fclose(fp);

    /* enrollment: studentID courseCode (shudhu jekhane 1 ache) */
    fp = fopen(ENROLL_FILE, "w");
    if (!fp) { printf("Cannot write %s\n", ENROLL_FILE); return; }
    for (s = 0; s < studentCount; s++)
        for (c = 0; c < courseCount; c++)
            if (enroll[s][c])
                fprintf(fp, "%d %s\n", students[s].id, courses[c].code);
    fclose(fp);

    /* config */
    fp = fopen(CONFIG_FILE, "w");
    if (!fp) { printf("Cannot write %s\n", CONFIG_FILE); return; }
    fprintf(fp, "%d %d\n", numDays, numSlots);
    fclose(fp);

    printf("Data saved.\n");
}

/* ================= LOAD ================= */
void loadData(void) {
    FILE *fp;
    char line[200];
    int s, c;

    /* purono data reset */
    studentCount = courseCount = roomCount = 0;
    for (s = 0; s < MAX_STUDENTS; s++)
        for (c = 0; c < MAX_COURSES; c++)
            enroll[s][c] = 0;

    /* students */
    fp = fopen(STUDENT_FILE, "r");
    if (fp) {
        while (studentCount < MAX_STUDENTS && fgets(line, sizeof line, fp)) {
            int id;
            char name[50];
            if (sscanf(line, "%d|%49[^\n]", &id, name) == 2) {
                students[studentCount].id = id;
                strcpy(students[studentCount].name, name);
                students[studentCount].courseCount = 0;
                studentCount++;
            }
        }
        fclose(fp);
    }

    /* courses */
    fp = fopen(COURSE_FILE, "r");
    if (fp) {
        while (courseCount < MAX_COURSES && fgets(line, sizeof line, fp)) {
            char code[10], title[60];
            int dur, day, slot;
            if (sscanf(line, "%9[^|]|%59[^|]|%d|%d|%d",
                       code, title, &dur, &day, &slot) == 5) {
                strcpy(courses[courseCount].code, code);
                strcpy(courses[courseCount].title, title);
                courses[courseCount].duration = dur;
                courses[courseCount].day = day;
                courses[courseCount].slot = slot;
                courses[courseCount].studentCount = 0;
                courseCount++;
            }
        }
        fclose(fp);
    }

    /* rooms */
    fp = fopen(ROOM_FILE, "r");
    if (fp) {
        while (roomCount < MAX_ROOMS && fgets(line, sizeof line, fp)) {
            char name[10];
            int rows, cols;
            if (sscanf(line, "%9s %d %d", name, &rows, &cols) == 3) {
                strcpy(rooms[roomCount].name, name);
                rooms[roomCount].rows = rows;
                rooms[roomCount].cols = cols;
                rooms[roomCount].capacity = rows * cols;
                roomCount++;
            }
        }
        fclose(fp);
    }

    /* enrollment (student ar course age load hoye gese tai find kora jabe) */
    fp = fopen(ENROLL_FILE, "r");
    if (fp) {
        while (fgets(line, sizeof line, fp)) {
            int id;
            char code[10];
            if (sscanf(line, "%d %9s", &id, code) == 2) {
                s = findStudent(id);
                c = findCourse(code);
                if (s != -1 && c != -1 && !enroll[s][c]) {
                    enroll[s][c] = 1;
                    students[s].courseCount++;
                    courses[c].studentCount++;
                }
            }
        }
        fclose(fp);
    }

    /* config */
    fp = fopen(CONFIG_FILE, "r");
    if (fp) {
        int d, sl;
        if (fscanf(fp, "%d %d", &d, &sl) == 2 &&
            d >= 1 && d <= MAX_DAYS && sl >= 1 && sl <= MAX_SLOTS) {
            numDays = d;
            numSlots = sl;
        }
        fclose(fp);
    }
}
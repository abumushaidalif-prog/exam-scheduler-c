#include "common.h"
#include "data.h"

/* ---- Global variables DEFINE (ekbar, ekhane) ---- */
Student students[MAX_STUDENTS];
Course  courses[MAX_COURSES];
Room    rooms[MAX_ROOMS];
int studentCount = 0, courseCount = 0, roomCount = 0;
int enroll[MAX_STUDENTS][MAX_COURSES];
int conflict[MAX_COURSES][MAX_COURSES];
Seat seats[MAX_STUDENTS * MAX_COURSES];
int seatCount = 0;
int numDays = 3, numSlots = 2;

/* ---- Helper: line er baki input phele dey ---- */
static void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ---- Helper: prompt dekhiye int pore, valid hole 1 return kore ---- */
static int readInt(const char *prompt, int *out) {
    printf("%s", prompt);
    if (scanf("%d", out) != 1) {
        clearInput();
        return 0;
    }
    clearInput();
    return 1;
}

/* ---- Search ---- */
int findStudent(int id) {
    for (int i = 0; i < studentCount; i++)
        if (students[i].id == id) return i;
    return -1;
}

int findCourse(const char *code) {
    for (int i = 0; i < courseCount; i++)
        if (strcmp(courses[i].code, code) == 0) return i;
    return -1;
}

/* ---- Add Student ---- */
void addStudent(void) {
    int id;
    if (studentCount >= MAX_STUDENTS) {
        printf("Student limit reached!\n");
        return;
    }
    if (!readInt("Student ID: ", &id) || id <= 0) {
        printf("Invalid ID! Must be a positive number.\n");
        return;
    }
    if (findStudent(id) != -1) {
        printf("This ID already exists!\n");
        return;
    }
    students[studentCount].id = id;
    printf("Name: ");
    scanf(" %49[^\n]", students[studentCount].name);
    clearInput();
    students[studentCount].courseCount = 0;
    studentCount++;
    printf("Student added.\n");
}

/* ---- Add Course ---- */
void addCourse(void) {
    char code[10];
    int duration;
    if (courseCount >= MAX_COURSES) {
        printf("Course limit reached!\n");
        return;
    }
    printf("Course code (e.g. CSE101): ");
    scanf("%9s", code);
    clearInput();
    if (findCourse(code) != -1) {
        printf("Course code already exists!\n");
        return;
    }
    strcpy(courses[courseCount].code, code);
    printf("Course title: ");
    scanf(" %59[^\n]", courses[courseCount].title);
    clearInput();
    if (!readInt("Exam duration (minutes): ", &duration) || duration <= 0) {
        printf("Invalid duration!\n");
        return;
    }
    courses[courseCount].duration = duration;
    courses[courseCount].day = -1;      /* ekhono schedule hoyni */
    courses[courseCount].slot = -1;
    courses[courseCount].studentCount = 0;
    courseCount++;
    printf("Course added.\n");
}

/* ---- Add Room ---- */
void addRoom(void) {
    int rows, cols;
    if (roomCount >= MAX_ROOMS) {
        printf("Room limit reached!\n");
        return;
    }
    printf("Room name (e.g. R101): ");
    scanf("%9s", rooms[roomCount].name);
    clearInput();
    if (!readInt("Number of rows: ", &rows) || rows <= 0) {
        printf("Invalid rows!\n");
        return;
    }
    if (!readInt("Number of columns: ", &cols) || cols <= 0) {
        printf("Invalid columns!\n");
        return;
    }
    rooms[roomCount].rows = rows;
    rooms[roomCount].cols = cols;
    rooms[roomCount].capacity = rows * cols;
    roomCount++;
    printf("Room added. Capacity = %d\n", rows * cols);
}

/* ---- Enroll student in a course ---- */
void enrollStudent(void) {
    int sid, s, c;
    char code[10];
    if (!readInt("Student ID: ", &sid)) {
        printf("Invalid input!\n");
        return;
    }
    s = findStudent(sid);
    if (s == -1) {
        printf("Student not found!\n");
        return;
    }
    if (students[s].courseCount >= MAX_ENROLL) {
        printf("A student can enroll in maximum %d courses!\n", MAX_ENROLL);
        return;
    }
    printf("Course code: ");
    scanf("%9s", code);
    clearInput();
    c = findCourse(code);
    if (c == -1) {
        printf("Course not found!\n");
        return;
    }
    if (enroll[s][c]) {
        printf("Already enrolled in this course!\n");
        return;
    }
    enroll[s][c] = 1;
    students[s].courseCount++;
    courses[c].studentCount++;
    printf("Enrolled successfully.\n");
}

/* ---- Print student x course matrix ---- */
void printEnrollMatrix(void) {
    if (studentCount == 0 || courseCount == 0) {
        printf("No data to show.\n");
        return;
    }
    printf("\n%-8s", "ID");
    for (int c = 0; c < courseCount; c++) printf("%-9s", courses[c].code);
    printf("\n");
    for (int s = 0; s < studentCount; s++) {
        printf("%-8d", students[s].id);
        for (int c = 0; c < courseCount; c++)
            printf("%-9d", enroll[s][c]);
        printf("\n");
    }
}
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

/* ---- Stubs: Member 1 pore asol code boshabe ---- */
int  findStudent(int id)            { (void)id; return -1; }
int  findCourse(const char *code)   { (void)code; return -1; }
void addStudent(void)               { printf("TODO addStudent\n"); }
void addCourse(void)                { printf("TODO addCourse\n"); }
void addRoom(void)                  { printf("TODO addRoom\n"); }
void enrollStudent(void)            { printf("TODO enrollStudent\n"); }
void printEnrollMatrix(void)        { printf("TODO printEnrollMatrix\n"); }
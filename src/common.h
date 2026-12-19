#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 200
#define MAX_COURSES  30
#define MAX_ROOMS    10
#define MAX_ENROLL   6      /* ek student max 6 course */
#define MAX_DAYS     10
#define MAX_SLOTS    4      /* per day slot */

typedef struct {
    int  id;
    char name[50];
    int  courseCount;
} Student;

typedef struct {
    char code[10];
    char title[60];
    int  duration;          /* minutes */
    int  day;               /* -1 = not scheduled */
    int  slot;
    int  studentCount;
} Course;

typedef struct {
    char name[10];
    int  capacity;
    int  rows;
    int  cols;
} Room;

typedef struct {
    int studentIdx;
    int courseIdx;
    int roomIdx;
    int row;
    int col;
} Seat;

/* ---- Global data (sob module share korbe) ---- */
extern Student students[MAX_STUDENTS];
extern Course  courses[MAX_COURSES];
extern Room    rooms[MAX_ROOMS];
extern int studentCount, courseCount, roomCount;

extern int enroll[MAX_STUDENTS][MAX_COURSES];   /* student x course matrix */
extern int conflict[MAX_COURSES][MAX_COURSES];  /* course x course matrix */

extern Seat seats[MAX_STUDENTS * MAX_COURSES];
extern int seatCount;

extern int numDays, numSlots;

#endif
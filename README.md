# Exam Scheduling and Seating Arrangement System

CSE 0613 111L - Structured Programming Lab (Autumn'26), CIU
Project 9 | Language: C | Interface: Menu-driven console

## Features
- Student, course and room registration with validation
- Student x course enrolment matrix (max 6 courses per student)
- Course x course conflict matrix
- Greedy graph-coloring exam scheduler (D days x S slots)
- Room allocation with course splitting across rooms
- Alternating-course seating arrangement
- Student-wise seat lookup, room-wise grid, utilization report
- File persistence (data/*.txt)

## Build
    gcc -Wall -Wextra -std=c99 src/main.c src/data.c src/schedule.c src/seating.c src/fileio.c -o exam

## Run (from project root folder)
    ./exam        (Windows: exam.exe)

## Suggested usage order
1. Add students, courses, rooms (menu 1-3)
2. Enroll students (menu 4)
3. Set days/slots (menu 11)
4. Generate timetable (menu 5), view (menu 7)
5. Allocate seats (menu 6), view grid/lookup/report (menu 9, 13, 14)
6. Exit with 0 to save data

## Project structure
- src/common.h   shared structs and global declarations
- src/data.c     registration, enrolment, search
- src/schedule.c conflict matrix, greedy scheduling, timetable
- src/seating.c  room allocation, seating, reports
- src/fileio.c   save/load
- data/          saved data files
- docs/          report, test cases, task distribution

## Author
Solo project - all modules implemented by Abu Mushaid I-VN Musa Alif (GitHub: abumushaidalif-prog).
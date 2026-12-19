#ifndef SCHEDULE_H
#define SCHEDULE_H

void buildConflictMatrix(void);
int  scheduleCourses(void);
void printTimetable(void);
void showStudentSchedule(int sid);
void printConflictMatrix(void);
void setExamPeriod(void);

#endif
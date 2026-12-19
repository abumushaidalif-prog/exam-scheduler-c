# Test Cases

| ID | Type | Menu | Input | Expected | Actual | Pass |
|---|---|---|---|---|---|---|
| T1 | Normal | 1 | ID 101, name Rahim | Student added | | |
| T2 | Invalid | 1 | ID 101 again | This ID already exists | | |
| T3 | Invalid | 1 | ID abc | Invalid ID | | |
| T4 | Invalid | 1 | ID -5 | Invalid ID | | |
| T5 | Normal | 2 | CSE101, Programming, 120 | Course added | | |
| T6 | Invalid | 2 | duration 0 | Invalid duration | | |
| T7 | Invalid | 2 | CSE101 again | Course code already exists | | |
| T8 | Normal | 3 | R1, rows 5, cols 6 | Capacity = 30 | | |
| T9 | Invalid | 3 | rows 0 | Invalid rows | | |
| T10 | Normal | 4 | 101, CSE101 | Enrolled successfully | | |
| T11 | Invalid | 4 | same again | Already enrolled | | |
| T12 | Boundary | 4 | 7th course for one student | Max 6 courses message | | |
| T13 | Invalid | 4 | student 999 | Student not found | | |
| T14 | Normal | 12 | after enrolments | Conflict matrix symmetric, shared-student courses = 1 | | |
| T15 | Normal | 11 then 5 | 3 days x 2 slots | Timetable generated, no conflicting courses in same slot | | |
| T16 | Boundary | 11 then 5 | 1 day x 1 slot, conflicting courses | INFEASIBLE message | | |
| T17 | Invalid | 11 | days 0 | Invalid number of days | | |
| T18 | Normal | 8 | student 102 | All exams with different day/slot | | |
| T19 | Invalid | 6 | before timetable | Generate timetable first | | |
| T20 | Normal | 6 then 9 | day 1 slot 1 room 1 | Seat grid with student IDs | | |
| T21 | Boundary | 6 | room smaller than students | Course split across rooms or WARNING | | |
| T22 | Invalid | 9 | day 9 | Invalid day/slot | | |
| T23 | Normal | 13 | student 102 | Room, row, seat per exam | | |
| T24 | Invalid | 13 | student 999 | Student not found | | |
| T25 | Normal | 14 | after allocation | Utilization table | | |
| T26 | Persistence | 0, rerun, 10 | | Data restored | | |
| T27 | Invalid | menu | abc as choice | Invalid choice, no crash | | |
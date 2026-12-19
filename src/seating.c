#include "common.h"
#include "data.h"
#include "seating.h"

static const char *slotTime[MAX_SLOTS] = {
    "09:00 AM", "12:00 PM", "03:00 PM", "06:00 PM"
};

/* ---- kono course schedule hoyeche kina ---- */
static int isScheduled(void) {
    for (int c = 0; c < courseCount; c++)
        if (courses[c].day != -1) return 1;
    return 0;
}

/* ---- Main allocation ---- */
void allocateRoomsAndSeats(void) {
    int d, s, c, st, r, i;

    if (roomCount == 0) {
        printf("No rooms! Add a room first (menu 3).\n");
        return;
    }
    if (!isScheduled()) {
        printf("Generate the timetable first (menu 5).\n");
        return;
    }

    seatCount = 0;

    for (d = 0; d < numDays; d++) {
        for (s = 0; s < numSlots; s++) {
            /* ei slot er course list */
            int slotCourses[MAX_COURSES], nc = 0;
            for (c = 0; c < courseCount; c++)
                if (courses[c].day == d && courses[c].slot == s)
                    slotCourses[nc++] = c;
            if (nc == 0) continue;

            /* ei slot er student list: course wise, tarpor round-robin kore mishano */
            int queue[MAX_STUDENTS * MAX_COURSES][2];  /* [0]=student, [1]=course */
            int qn = 0;
            int pos[MAX_COURSES] = {0};     /* protita course er porer student kothay */
            int remaining = 0;

            /* course er student gulo age list kore nao */
            int list[MAX_COURSES][MAX_STUDENTS];
            int cnt[MAX_COURSES] = {0};
            for (i = 0; i < nc; i++) {
                c = slotCourses[i];
                for (st = 0; st < studentCount; st++)
                    if (enroll[st][c]) list[i][cnt[i]++] = st;
                remaining += cnt[i];
            }

            /* round-robin: course 1 er 1 jon, course 2 er 1 jon, ... */
            while (remaining > 0) {
                for (i = 0; i < nc; i++) {
                    if (pos[i] < cnt[i]) {
                        queue[qn][0] = list[i][pos[i]++];
                        queue[qn][1] = slotCourses[i];
                        qn++;
                        remaining--;
                    }
                }
            }

            /* room e boshao: prothom room bhore, tarpor porer room */
            int roomNext[MAX_ROOMS] = {0};
            for (i = 0; i < qn; i++) {
                int placed = 0;
                for (r = 0; r < roomCount && !placed; r++) {
                    if (roomNext[r] < rooms[r].capacity) {
                        int idx = roomNext[r]++;
                        seats[seatCount].studentIdx = queue[i][0];
                        seats[seatCount].courseIdx  = queue[i][1];
                        seats[seatCount].roomIdx    = r;
                        seats[seatCount].row = idx / rooms[r].cols;
                        seats[seatCount].col = idx % rooms[r].cols;
                        seatCount++;
                        placed = 1;
                    }
                }
                if (!placed) {
                    printf("WARNING: Not enough room capacity on Day %d Slot %d for student %d (%s)\n",
                           d + 1, s + 1, students[queue[i][0]].id,
                           courses[queue[i][1]].code);
                }
            }
        }
    }
    printf("Seats allocated: %d seat assignment(s).\n", seatCount);
}

/* ---- Student wise seating ---- */
void printStudentSeat(int sid) {
    int s = findStudent(sid), i, found = 0;
    if (s == -1) {
        printf("Student not found!\n");
        return;
    }
    if (seatCount == 0) {
        printf("Seats not allocated yet (menu 6).\n");
        return;
    }
    printf("\nSeating for %d - %s\n", students[s].id, students[s].name);
    for (i = 0; i < seatCount; i++) {
        if (seats[i].studentIdx != s) continue;
        int c = seats[i].courseIdx;
        printf("  %-8s Day %d, Slot %d (%s) -> Room %s, Row %d, Seat %d\n",
               courses[c].code, courses[c].day + 1, courses[c].slot + 1,
               slotTime[courses[c].slot], rooms[seats[i].roomIdx].name,
               seats[i].row + 1, seats[i].col + 1);
        found = 1;
    }
    if (!found) printf("  No seat assigned.\n");
}

/* ---- Room wise grid (day, slot, room: 0-based) ---- */
void printRoomGrid(int day, int slot, int room) {
    int i, r, c;
    if (room < 0 || room >= roomCount) {
        printf("Invalid room!\n");
        return;
    }
    if (day < 0 || day >= numDays || slot < 0 || slot >= numSlots) {
        printf("Invalid day/slot!\n");
        return;
    }
    if (seatCount == 0) {
        printf("Seats not allocated yet (menu 6).\n");
        return;
    }

    printf("\nRoom %s | Day %d | Slot %d (%s)\n", rooms[room].name,
           day + 1, slot + 1, slotTime[slot]);

    int rr = rooms[room].rows, cc = rooms[room].cols;
    int grid[MAX_STUDENTS];   /* grid ba 0 = khali, nahole student id */
    int gridCourse[MAX_STUDENTS];
    int total = rr * cc;
    if (total > MAX_STUDENTS) total = MAX_STUDENTS;
    for (i = 0; i < total; i++) { grid[i] = 0; gridCourse[i] = -1; }

    for (i = 0; i < seatCount; i++) {
        int cr = seats[i].courseIdx;
        if (seats[i].roomIdx != room) continue;
        if (courses[cr].day != day || courses[cr].slot != slot) continue;
        int idx = seats[i].row * cc + seats[i].col;
        if (idx < total) {
            grid[idx] = students[seats[i].studentIdx].id;
            gridCourse[idx] = cr;
        }
    }

    printf("      ");
    for (c = 0; c < cc; c++) printf("   C%-3d  ", c + 1);
    printf("\n");
    for (r = 0; r < rr; r++) {
        printf("R%-3d  ", r + 1);
        for (c = 0; c < cc; c++) {
            int idx = r * cc + c;
            if (idx < total && grid[idx] != 0)
                printf(" %-7d ", grid[idx]);
            else
                printf(" %-7s ", "--");
        }
        printf("\n");
    }
}

/* ---- Menu: user theke day/slot/room nao ---- */
void roomGridMenu(void) {
    int d, s, r, i;
    if (roomCount == 0) {
        printf("No rooms!\n");
        return;
    }
    printf("Rooms: ");
    for (i = 0; i < roomCount; i++) printf("%d=%s ", i + 1, rooms[i].name);
    printf("\nDay (1-%d): ", numDays);
    if (scanf("%d", &d) != 1) { while (getchar() != '\n'); printf("Invalid!\n"); return; }
    printf("Slot (1-%d): ", numSlots);
    if (scanf("%d", &s) != 1) { while (getchar() != '\n'); printf("Invalid!\n"); return; }
    printf("Room number: ");
    if (scanf("%d", &r) != 1) { while (getchar() != '\n'); printf("Invalid!\n"); return; }
    while (getchar() != '\n');
    printRoomGrid(d - 1, s - 1, r - 1);
}

/* ---- Room utilization ---- */
void printUtilization(void) {
    int d, s, r, i;
    if (seatCount == 0) {
        printf("Seats not allocated yet (menu 6).\n");
        return;
    }
    printf("\n===== ROOM UTILIZATION =====\n");
    printf("%-5s %-5s %-8s %-10s %-10s\n", "Day", "Slot", "Room", "Used/Cap", "Percent");
    for (d = 0; d < numDays; d++) {
        for (s = 0; s < numSlots; s++) {
            for (r = 0; r < roomCount; r++) {
                int used = 0;
                for (i = 0; i < seatCount; i++) {
                    int c = seats[i].courseIdx;
                    if (seats[i].roomIdx == r && courses[c].day == d && courses[c].slot == s)
                        used++;
                }
                if (used > 0)
                    printf("%-5d %-5d %-8s %3d/%-6d %5.1f%%\n", d + 1, s + 1,
                           rooms[r].name, used, rooms[r].capacity,
                           100.0 * used / rooms[r].capacity);
            }
        }
    }
}
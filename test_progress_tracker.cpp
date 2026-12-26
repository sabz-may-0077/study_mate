// Console tests for Member 3's progress tracker functions.
// Build with g++ test_progress_tracker.cpp progress_tracker.cpp -o test_progress_tracker
#include <iostream>
#include <cmath>
#include "progress_tracker.h"

using namespace std;

int passed = 0, failed = 0;

// Prints PASS or FAIL for one test and updates the matching counter.
void check(const string &id, const string &name, bool ok) {
    if (ok) {
        passed++;
        cout << "[PASS] " << id << "  " << name << endl;
    }
    else {
        failed++;
        cout << "[FAIL] " << id << "  " << name << endl;
    }
}

// Checks whether two decimal values differ by less than 0.01.
// This allows for rounding, such as comparing 33.33 with 33.3333.
bool near(double a, double b) {
    return fabs(a - b) < 0.01;
}

// Builds and returns one Task using the values supplied by the test.
// It groups the day, month and year inside the deadline field.
Task makeTask(int id, int subj, string title,
              int d, int m, int y, double h, bool done) {
    Task t;
    t.id = id;
    t.subjectId = subj;
    t.title = title;

    t.deadline.day = d;
    t.deadline.month = m;
    t.deadline.year = y;

    t.hours = h;
    t.completed = done;

    return t;
}

// Creates seven sample tasks and runs 33 checks using 15 Dec 2026 as today.
// It prints the totals and returns 0 if every check passes or 1 if any check fails.
int main() {
    Date today = {15, 12, 2026};

    Task tasks[MAX_TASKS];
    int n = 0;

    tasks[n++] = makeTask(1, 1, "PF Assignment 3", 10, 12, 2026, 2, true);
    tasks[n++] = makeTask(2, 1, "PF Quiz Prep", 14, 12, 2026, 1, false);
    tasks[n++] = makeTask(3, 1, "Lab Project", 20, 12, 2026, 5, false);
    tasks[n++] = makeTask(4, 1, "Revise Loops", 30, 11, 2026, 1, true);

    tasks[n++] = makeTask(5, 2, "Physics Numericals", 15, 12, 2026, 3, false);
    tasks[n++] = makeTask(6, 2, "Physics Lab Report", 25, 1, 2027, 2, false);

    tasks[n++] = makeTask(7, 3, "Calculus Worksheet", 1, 12, 2026, 2, true);

    int res[MAX_TASKS];

    cout << "===== PROGRESS =====\n";

    check("TC01", "Subject 1 progress = 50%",
          near(subjectProgress(tasks, n, 1), 50.0));
    check("TC02", "Subject 2 progress = 0%",
          near(subjectProgress(tasks, n, 2), 0.0));
    check("TC03", "Subject 3 progress = 100%",
          near(subjectProgress(tasks, n, 3), 100.0));
    check("TC04", "Subject with no tasks = 0% (no crash)",
          near(subjectProgress(tasks, n, 4), 0.0));
    check("TC05", "Empty task list = 0%",
          near(subjectProgress(tasks, 0, 1), 0.0));
    check("TC06", "Hours-weighted subject 1 = 3/9 = 33.33%",
          near(subjectProgressByHours(tasks, n, 1), 33.33));
    check("TC07", "Overall progress = 3/7 = 42.86%",
          near(overallProgress(tasks, n), 42.857));

    cout << "\n===== DATE HELPERS =====\n";

    check("TC08", "Valid date 29 Feb 2028 (leap year)",
          isValidDate({29, 2, 2028}));
    check("TC09", "Invalid date 29 Feb 2027", !isValidDate({29, 2, 2027}));
    check("TC10", "Invalid date 31 Apr 2026", !isValidDate({31, 4, 2026}));
    check("TC11", "Invalid month 13", !isValidDate({1, 13, 2026}));
    check("TC12", "Invalid day 0", !isValidDate({0, 5, 2026}));

    check("TC13", "compareDates earlier/equal/later",
          compareDates({1, 1, 2026}, {2, 1, 2026}) == -1 &&
          compareDates({1, 1, 2026}, {1, 1, 2026}) == 0 &&
          compareDates({1, 1, 2027}, {31, 12, 2026}) == 1);

    Date d = addDays({30, 12, 2026}, 3);
    check("TC14", "addDays crosses year (30 Dec + 3 = 2 Jan 2027)",
          d.day == 2 && d.month == 1 && d.year == 2027);

    cout << "\n===== OVERDUE / UPCOMING =====\n";

    int c = findOverdueTasks(tasks, n, today, res);
    check("TC15", "Overdue count = 1 (PF Quiz Prep)",
          c == 1 && tasks[res[0]].id == 2);
    check("TC16", "Completed past-deadline task NOT overdue",
          tasks[res[0]].completed == false);

    c = findUpcomingTasks(tasks, n, today, 7, res);
    check("TC17", "Upcoming in 7 days = 2 (due today + Lab Project)", c == 2);

    c = findUpcomingTasks(tasks, n, today, 0, res);
    check("TC18", "Upcoming with 0 days = only due today",
          c == 1 && tasks[res[0]].id == 5);

    c = findUpcomingTasks(tasks, n, today, -5, res);
    check("TC19", "Negative days returns 0", c == 0);

    c = findOverdueTasks(tasks, 0, today, res);
    check("TC20", "Overdue on empty list = 0", c == 0);

    cout << "\n===== SEARCH & FILTER =====\n";

    c = searchTasksByTitle(tasks, n, "lab", res);
    check("TC21", "Search 'lab' (case-insensitive) = 2", c == 2);

    c = searchTasksByTitle(tasks, n, "PF", res);
    check("TC22", "Search 'PF' = 2", c == 2);

    c = searchTasksByTitle(tasks, n, "zzz", res);
    check("TC23", "Search with no match = 0", c == 0);

    c = searchTasksByTitle(tasks, n, "", res);
    check("TC24", "Empty keyword = 0 results", c == 0);

    c = filterTasksBySubject(tasks, n, 1, res);
    check("TC25", "Filter subject 1 = 4 tasks", c == 4);

    c = filterTasksByStatus(tasks, n, true, res);
    check("TC26", "Filter completed = 3", c == 3);

    c = filterTasksByStatus(tasks, n, false, res);
    check("TC27", "Filter pending = 4", c == 4);

    c = filterTasksByDateRange(tasks, n, {14, 12, 2026}, {20, 12, 2026}, res);
    check("TC28", "Date range 14-20 Dec = 3 (boundaries included)", c == 3);

    Subject subs[3] = {
        {1, "Programming Fundamentals"},
        {2, "Physics"},
        {3, "Calculus"}
    };
    c = searchSubjectsByName(subs, 3, "phys", res);
    check("TC29", "Subject search 'phys' = 1", c == 1 && res[0] == 1);

    cout << "\n===== SORTING =====\n";

    sortTasksByDeadline(tasks, n);
    bool sorted = true;

    for (int i = 0; i < n - 1; i++)
        if (compareDates(tasks[i].deadline, tasks[i + 1].deadline) > 0)
            sorted = false;

    check("TC30", "Tasks sorted earliest deadline first", sorted);

    check("TC31", "First task is 30 Nov 2026, last is 25 Jan 2027",
          tasks[0].deadline.month == 11 && tasks[n - 1].deadline.year == 2027);

    Task one[1] = { makeTask(9, 1, "Single", 1, 1, 2026, 1, false) };
    sortTasksByDeadline(one, 1);
    check("TC32", "Sort single-item array works", one[0].id == 9);

    sortTasksByDeadline(one, 0);
    check("TC33", "Sort empty array does not crash", true);

    cout << "\nRESULT: " << passed << " passed, " << failed << " failed\n";

    return failed == 0 ? 0 : 1;
}

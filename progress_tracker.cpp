
#include "progress_tracker.h"
#include <ctime>

// ----- 1. Date helpers -----

// Checks whether February has 29 days in the given year.
// Check divisibility by 4 for ordinary years and by 400 for century years.
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) ||
           (year % 400 == 0);
}

// Checks that the date exists and the year is between 1900 and 2100.
// It checks the month before looking up its length and allows leap days.
bool isValidDate(Date d) {
    if (d.year < 1900 || d.year > 2100)
        return false;

    if (d.month < 1 || d.month > 12)
        return false;

    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[d.month - 1];

    if (d.month == 2 && isLeapYear(d.year))
        maxDay = 29;

    return d.day >= 1 && d.day <= maxDay;
}

// Turns a date into a day number so dates are easy to compare.
// It counts full years and months, then adds the day. 1 Jan 1900 is day 1.
int dateToDays(Date d) {
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total = 0;

    for (int y = 1900; y < d.year; y++)
        total += isLeapYear(y) ? 366 : 365;

    for (int m = 1; m < d.month; m++) {
        total += daysInMonth[m - 1];
        if (m == 2 && isLeapYear(d.year))
            total += 1;
    }

    total += d.day;
    return total;
}

// Returns -1 if a is earlier than b, 0 if they match, or 1 if a is later.
// It compares their day numbers so different months and years work too.
int compareDates(Date a, Date b) {
    int x = dateToDays(a), y = dateToDays(b);

    if (x < y)
        return -1;
    if (x > y)
        return 1;

    return 0;
}

// Reads the computer's local date and returns it as a Date.
// Months start at 0 in tm, and tm_year counts years since 1900.
Date getToday() {
    time_t now = time(0);
    tm *t = localtime(&now);

    Date d;
    d.day = t->tm_mday;
    d.month = t->tm_mon + 1;
    d.year = t->tm_year + 1900;

    return d;
}

// Moves a copy of the date forward by n days.
// It handles leap days and starts a new month or year when needed.
Date addDays(Date d, int n) {
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    while (n > 0) {
        int maxDay = daysInMonth[d.month - 1];

        if (d.month == 2 && isLeapYear(d.year))
            maxDay = 29;

        d.day++;

        if (d.day > maxDay) {
            d.day = 1;
            d.month++;

            if (d.month > 12) {
                d.month = 1;
                d.year++;
            }
        }

        n--;
    }

    return d;
}

// ----- 2. Progress by subject and overall -----

// Counts all tasks that belong to one subject.
// It checks the subject ID of each task, whether pending or completed.
int countTasksForSubject(const Task tasks[], int taskCount, int subjectId) {
    int count = 0;

    for (int i = 0; i < taskCount; i++)
        if (tasks[i].subjectId == subjectId)
            count++;

    return count;
}

// Counts finished tasks for one subject.
// The subject ID must match and completed must be true.
int countCompletedForSubject(const Task tasks[], int taskCount, int subjectId) {
    int count = 0;

    for (int i = 0; i < taskCount; i++)
        if (tasks[i].subjectId == subjectId && tasks[i].completed)
            count++;

    return count;
}

// Calculates the percentage of tasks completed in one subject.
// It returns 0% for an empty subject. Otherwise, 2 completed tasks out of 4 give 50%.
double subjectProgress(const Task tasks[], int taskCount, int subjectId) {
    int total = countTasksForSubject(tasks, taskCount, subjectId);

    if (total == 0)
        return 0.0;

    int done = countCompletedForSubject(tasks, taskCount, subjectId);

    return (double)done / total * 100.0;
}

// Calculates progress using the estimated hours for each task.
// It divides the hours for finished tasks by total hours. 3 out of 9 gives 33.33%.
double subjectProgressByHours(const Task tasks[], int taskCount, int subjectId) {
    double totalHours = 0, doneHours = 0;

    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].subjectId == subjectId) {
            totalHours += tasks[i].hours;

            if (tasks[i].completed)
                doneHours += tasks[i].hours;
        }
    }

    if (totalHours <= 0)
        return 0.0;

    return doneHours / totalHours * 100.0;
}

// Calculates the percentage of finished tasks across all subjects.
// It divides the number done by the total count. In the test, 3 of 7 gives 42.86%.
double overallProgress(const Task tasks[], int taskCount) {
    if (taskCount == 0)
        return 0.0;

    int done = 0;

    for (int i = 0; i < taskCount; i++)
        if (tasks[i].completed)
            done++;

    return (double)done / taskCount * 100.0;
}

// ----- 3. Sorting by deadline -----

// Uses selection sort to put the earliest deadlines first.
// Each pass finds the earliest remaining task and swaps it into place in the array.
void sortTasksByDeadline(Task tasks[], int taskCount) {
    for (int i = 0; i < taskCount - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < taskCount; j++) {
            if (compareDates(tasks[j].deadline, tasks[minIndex].deadline) < 0)
                minIndex = j;
        }

        if (minIndex != i) {
            Task temp = tasks[i];
            tasks[i] = tasks[minIndex];
            tasks[minIndex] = temp;
        }
    }
}

// ----- 4. Overdue and upcoming tasks -----

// Finds unfinished tasks with deadlines before today.
// It saves their array indexes in result and returns the number of matches.
int findOverdueTasks(const Task tasks[], int taskCount, Date today, int result[]) {
    int found = 0;

    for (int i = 0; i < taskCount; i++) {
        if (!tasks[i].completed &&
            compareDates(tasks[i].deadline, today) < 0)
            result[found++] = i;
    }

    return found;
}

// Finds unfinished tasks due today or within the next given number of days.
// It includes both end dates. With 0 days, only tasks due today match.
int findUpcomingTasks(const Task tasks[], int taskCount,
                      Date today, int days, int result[]) {
    int found = 0;

    if (days < 0)
        return 0;

    Date limit = addDays(today, days);

    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].completed)
            continue;

        if (compareDates(tasks[i].deadline, today) >= 0 &&
            compareDates(tasks[i].deadline, limit) <= 0)
            result[found++] = i;
    }

    return found;
}

// ----- 5. Search and filters -----
// Searches and filters save indexes in result and return the match count.

// Changes English capital letters to lowercase in a copy of the text.
// For example, "Lab" becomes "lab" without changing the original title.
static string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] = s[i] + ('a' - 'A');

    return s;
}

// Checks whether the text contains a nonempty keyword, ignoring case.
// It makes both strings lowercase. A search result of string::npos means no match.
static bool containsText(const string &text, const string &keyword) {
    if (keyword.empty())
        return false;

    return toLowerStr(text).find(toLowerStr(keyword)) != string::npos;
}

// Searches task titles for part of a word or phrase, ignoring case.
// For example, "lab" matches both "Lab Project" and "Physics Lab Report".
int searchTasksByTitle(const Task tasks[], int taskCount,
                       const string &keyword, int result[]) {
    int found = 0;

    for (int i = 0; i < taskCount; i++)
        if (containsText(tasks[i].title, keyword))
            result[found++] = i;

    return found;
}

// Finds all tasks with the requested subject ID.
// It checks the ID, so a PF task called "Revise Loops" also matches subject 1.
int filterTasksBySubject(const Task tasks[], int taskCount,
                         int subjectId, int result[]) {
    int found = 0;

    for (int i = 0; i < taskCount; i++)
        if (tasks[i].subjectId == subjectId)
            result[found++] = i;

    return found;
}

// Selects completed tasks when the flag is true and pending tasks when it is false.
// It saves each matching index in result and returns the count.
int filterTasksByStatus(const Task tasks[], int taskCount,
                        bool completed, int result[]) {
    int found = 0;

    for (int i = 0; i < taskCount; i++)
        if (tasks[i].completed == completed)
            result[found++] = i;

    return found;
}

// Finds tasks due between two dates, including both end dates.
// It checks the deadline only, so completed tasks can also match.
int filterTasksByDateRange(const Task tasks[], int taskCount,
                           Date from, Date to, int result[]) {
    int found = 0;

    for (int i = 0; i < taskCount; i++) {
        if (compareDates(tasks[i].deadline, from) >= 0 &&
            compareDates(tasks[i].deadline, to) <= 0)
            result[found++] = i;
    }

    return found;
}

// Searches subject names for a keyword, ignoring case.
// It saves array indexes in result. For example, Physics has ID 2 but index 1.
int searchSubjectsByName(const Subject subjects[], int subjectCount,
                         const string &keyword, int result[]) {
    int found = 0;

    for (int i = 0; i < subjectCount; i++)
        if (containsText(subjects[i].name, keyword))
            result[found++] = i;

    return found;
}

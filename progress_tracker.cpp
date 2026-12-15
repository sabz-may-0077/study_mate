// progress_tracker.cpp - Progress, deadlines, search/filter
#include "progress_tracker.h"
#include <ctime>

// ======================= Date helpers =======================

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool isValidDate(Date d) {
    if (d.year < 1900 || d.year > 2100) return false;
    if (d.month < 1 || d.month > 12) return false;
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[d.month - 1];
    if (d.month == 2 && isLeapYear(d.year)) maxDay = 29;
    return d.day >= 1 && d.day <= maxDay;
}

// Converts a date to a day number so dates can be compared and subtracted.
int dateToDays(Date d) {
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total = 0;
    for (int y = 1900; y < d.year; y++)
        total += isLeapYear(y) ? 366 : 365;
    for (int m = 1; m < d.month; m++) {
        total += daysInMonth[m - 1];
        if (m == 2 && isLeapYear(d.year)) total += 1;
    }
    total += d.day;
    return total;
}

int compareDates(Date a, Date b) {
    int x = dateToDays(a), y = dateToDays(b);
    if (x < y) return -1;
    if (x > y) return 1;
    return 0;
}

Date getToday() {
    time_t now = time(0);
    tm *t = localtime(&now);
    Date d;
    d.day = t->tm_mday;
    d.month = t->tm_mon + 1;
    d.year = t->tm_year + 1900;
    return d;
}

Date addDays(Date d, int n) {
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    while (n > 0) {
        int maxDay = daysInMonth[d.month - 1];
        if (d.month == 2 && isLeapYear(d.year)) maxDay = 29;
        d.day++;
        if (d.day > maxDay) {
            d.day = 1;
            d.month++;
            if (d.month > 12) { d.month = 1; d.year++; }
        }
        n--;
    }
    return d;
}

// ======================= Progress =======================

int countTasksForSubject(const Task tasks[], int taskCount, int subjectId) {
    int count = 0;
    for (int i = 0; i < taskCount; i++)
        if (tasks[i].subjectId == subjectId) count++;
    return count;
}

int countCompletedForSubject(const Task tasks[], int taskCount, int subjectId) {
    int count = 0;
    for (int i = 0; i < taskCount; i++)
        if (tasks[i].subjectId == subjectId && tasks[i].completed) count++;
    return count;
}

double subjectProgress(const Task tasks[], int taskCount, int subjectId) {
    int total = countTasksForSubject(tasks, taskCount, subjectId);
    if (total == 0) return 0.0;                       // avoid divide by zero
    int done = countCompletedForSubject(tasks, taskCount, subjectId);
    return (double)done / total * 100.0;
}

double subjectProgressByHours(const Task tasks[], int taskCount, int subjectId) {
    double totalHours = 0, doneHours = 0;
    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].subjectId == subjectId) {
            totalHours += tasks[i].hours;
            if (tasks[i].completed) doneHours += tasks[i].hours;
        }
    }
    if (totalHours <= 0) return 0.0;
    return doneHours / totalHours * 100.0;
}

double overallProgress(const Task tasks[], int taskCount) {
    if (taskCount == 0) return 0.0;
    int done = 0;
    for (int i = 0; i < taskCount; i++)
        if (tasks[i].completed) done++;
    return (double)done / taskCount * 100.0;
}

// ======================= Sorting =======================

// Selection sort by deadline (earliest first).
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

// ======================= Overdue / upcoming =======================

int findOverdueTasks(const Task tasks[], int taskCount, Date today, int result[]) {
    int found = 0;
    for (int i = 0; i < taskCount; i++) {
        if (!tasks[i].completed && compareDates(tasks[i].deadline, today) < 0)
            result[found++] = i;
    }
    return found;
}

int findUpcomingTasks(const Task tasks[], int taskCount, Date today, int days, int result[]) {
    int found = 0;
    if (days < 0) return 0;
    Date limit = addDays(today, days);
    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].completed) continue;
        if (compareDates(tasks[i].deadline, today) >= 0 &&
            compareDates(tasks[i].deadline, limit) <= 0)
            result[found++] = i;
    }
    return found;
}

// ======================= Search & filter =======================

static string toLowerStr(string s) {
    for (size_t i = 0; i < s.length(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = s[i] + ('a' - 'A');
    return s;
}

// Case-insensitive "contains" search.
static bool containsText(const string &text, const string &keyword) {
    if (keyword.empty()) return false;
    return toLowerStr(text).find(toLowerStr(keyword)) != string::npos;
}

int searchTasksByTitle(const Task tasks[], int taskCount, const string &keyword, int result[]) {
    int found = 0;
    for (int i = 0; i < taskCount; i++)
        if (containsText(tasks[i].title, keyword)) result[found++] = i;
    return found;
}

int filterTasksBySubject(const Task tasks[], int taskCount, int subjectId, int result[]) {
    int found = 0;
    for (int i = 0; i < taskCount; i++)
        if (tasks[i].subjectId == subjectId) result[found++] = i;
    return found;
}

int filterTasksByStatus(const Task tasks[], int taskCount, bool completed, int result[]) {
    int found = 0;
    for (int i = 0; i < taskCount; i++)
        if (tasks[i].completed == completed) result[found++] = i;
    return found;
}

int filterTasksByDateRange(const Task tasks[], int taskCount, Date from, Date to, int result[]) {
    int found = 0;
    for (int i = 0; i < taskCount; i++) {
        if (compareDates(tasks[i].deadline, from) >= 0 &&
            compareDates(tasks[i].deadline, to) <= 0)
            result[found++] = i;
    }
    return found;
}

int searchSubjectsByName(const Subject subjects[], int subjectCount, const string &keyword, int result[]) {
    int found = 0;
    for (int i = 0; i < subjectCount; i++)
        if (containsText(subjects[i].name, keyword)) result[found++] = i;
    return found;
}

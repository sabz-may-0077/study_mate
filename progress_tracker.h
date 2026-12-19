// progress_tracker.h - Progress, deadlines, search/filter
#ifndef PROGRESS_TRACKER_H
#define PROGRESS_TRACKER_H

#include "structures.h"

// ---------- Date helpers ----------
bool isLeapYear(int year);
bool isValidDate(Date d);
int  dateToDays(Date d);                 // days since a fixed origin (for comparing/subtracting)
int  compareDates(Date a, Date b);       // -1 if a<b, 0 if equal, 1 if a>b
Date getToday();                         // system date
Date addDays(Date d, int n);

// ---------- Progress ----------
// Percentage (0-100) of tasks completed for one subject. 0 if no tasks.
double subjectProgress(const Task tasks[], int taskCount, int subjectId);
// Same, but weighted by hours.
double subjectProgressByHours(const Task tasks[], int taskCount, int subjectId);
// Progress across all tasks.
double overallProgress(const Task tasks[], int taskCount);
int    countTasksForSubject(const Task tasks[], int taskCount, int subjectId);
int    countCompletedForSubject(const Task tasks[], int taskCount, int subjectId);

// ---------- Sorting ----------
// Sorts the task array itself, earliest deadline first.
void sortTasksByDeadline(Task tasks[], int taskCount);

// ---------- Overdue / upcoming ----------
// The functions below fill result[] with INDEXES into tasks[] and return how many were found.
int findOverdueTasks(const Task tasks[], int taskCount, Date today, int result[]);
// Incomplete tasks due from today up to 'days' days ahead (inclusive).
int findUpcomingTasks(const Task tasks[], int taskCount, Date today, int days, int result[]);

// ---------- Search & filter ----------
int searchTasksByTitle(const Task tasks[], int taskCount, const string &keyword, int result[]);
int filterTasksBySubject(const Task tasks[], int taskCount, int subjectId, int result[]);
int filterTasksByStatus(const Task tasks[], int taskCount, bool completed, int result[]);
int filterTasksByDateRange(const Task tasks[], int taskCount, Date from, Date to, int result[]);
int searchSubjectsByName(const Subject subjects[], int subjectCount, const string &keyword, int result[]);

#endif

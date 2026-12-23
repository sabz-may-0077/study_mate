// =============================================================
//  StudyMate - Personal Study Planner and Progress Tracking System
//  Member 1: Data Structures and File Handling
//  File: data.h  (declarations - other members include this file)
// =============================================================
#ifndef DATA_H
#define DATA_H

#include <string>
using namespace std;

const int DATA_MAX_SUBJECTS = 20;
const int DATA_MAX_TASKS = 200;

// ---------- Structures ----------
struct DataSubject {
    string name;
};

struct DataTask {
    string subject;        // which subject this task belongs to
    string topic;          // e.g. "Arrays"
    string deadline;       // format "YYYY-MM-DD"
    int priority;          // 1 = High, 2 = Medium, 3 = Low
    float plannedHours;    // hours planned to study
    float hoursStudied;    // hours actually studied
    bool done;             // true = completed, false = pending
};

// ---------- Global arrays (shared by the whole program) ----------
extern DataSubject subjects[DATA_MAX_SUBJECTS];
extern int subjectCount;

extern DataTask tasks[DATA_MAX_TASKS];
extern int taskCount;

// ---------- Input validation ----------
bool isValidName(string name);
bool isValidDate(string date);
bool isValidHours(float hours);
bool isValidPriority(int priority);

// ---------- Subject functions ----------
int  findSubject(string name);                     // returns index or -1
bool addSubject(string name);
bool editSubject(string oldName, string newName);
bool deleteSubject(string name);                   // also deletes its tasks
void displaySubjects();

// ---------- Task functions ----------
bool addTask(string subject, string topic, string deadline,
             int priority, float plannedHours);
bool editTask(int index, string topic, string deadline,
              int priority, float plannedHours);
bool deleteTask(int index);
bool markTaskDone(int index, bool done);
bool logStudyHours(int index, float hours);
void displayTasks();
void displayTasksOfSubject(string subject);
string priorityText(int priority);

// ---------- File handling ----------
bool saveData(string subjectFile, string taskFile);
bool loadData(string subjectFile, string taskFile);

#endif

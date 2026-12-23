// =============================================================
//  StudyMate - Personal Study Planner and Progress Tracking System
//  Member 1: Data Structures and File Handling
//  File: data.cpp  (function definitions)
// =============================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include "data.h"
using namespace std;

// ---------- Global arrays ----------
DataSubject subjects[DATA_MAX_SUBJECTS];
int subjectCount = 0;

DataTask tasks[DATA_MAX_TASKS];
int taskCount = 0;

// =============================================================
//                     INPUT VALIDATION
// =============================================================

// Name must not be empty, not only spaces, and must not contain '|'
// ('|' is used to separate fields in the save file)
bool isValidName(string name) {
    if (name.length() == 0) return false;

    bool hasLetter = false;
    for (int i = 0; i < (int)name.length(); i++) {
        if (name[i] == '|') return false;
        if (name[i] != ' ') hasLetter = true;
    }
    return hasLetter;
}

// Date must be in the form YYYY-MM-DD with a real month and day
bool isValidDate(string date) {
    if (date.length() != 10) return false;
    if (date[4] != '-' || date[7] != '-') return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (date[i] < '0' || date[i] > '9') return false;
    }

    int year  = stoi(date.substr(0, 4));
    int month = stoi(date.substr(5, 2));
    int day   = stoi(date.substr(8, 2));

    if (year < 2000 || year > 2100) return false;
    if (month < 1 || month > 12) return false;

    int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (leap) daysInMonth[1] = 29;

    if (day < 1 || day > daysInMonth[month - 1]) return false;
    return true;
}

bool isValidHours(float hours) {
    return hours >= 0 && hours <= 1000;
}

bool isValidPriority(int priority) {
    return priority >= 1 && priority <= 3;
}

string priorityText(int priority) {
    if (priority == 1) return "High";
    if (priority == 2) return "Medium";
    return "Low";
}

// =============================================================
//                     SUBJECT FUNCTIONS
// =============================================================

int findSubject(string name) {
    for (int i = 0; i < subjectCount; i++) {
        if (subjects[i].name == name) return i;
    }
    return -1;
}

bool addSubject(string name) {
    if (!isValidName(name)) {
        cout << "Error: Subject name cannot be empty or contain '|'.\n";
        return false;
    }
    if (findSubject(name) != -1) {
        cout << "Error: Subject \"" << name << "\" already exists.\n";
        return false;
    }
    if (subjectCount >= DATA_MAX_SUBJECTS) {
        cout << "Error: Maximum number of subjects reached.\n";
        return false;
    }
    subjects[subjectCount].name = name;
    subjectCount++;
    return true;
}

bool editSubject(string oldName, string newName) {
    int index = findSubject(oldName);
    if (index == -1) {
        cout << "Error: Subject not found.\n";
        return false;
    }
    if (!isValidName(newName)) {
        cout << "Error: New name is not valid.\n";
        return false;
    }
    if (findSubject(newName) != -1) {
        cout << "Error: A subject with that name already exists.\n";
        return false;
    }
    subjects[index].name = newName;

    // update the subject name in all its tasks too
    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].subject == oldName) tasks[i].subject = newName;
    }
    return true;
}

bool deleteSubject(string name) {
    int index = findSubject(name);
    if (index == -1) {
        cout << "Error: Subject not found.\n";
        return false;
    }

    // delete all tasks of this subject (loop backwards so shifting is safe)
    for (int i = taskCount - 1; i >= 0; i--) {
        if (tasks[i].subject == name) deleteTask(i);
    }

    // shift the remaining subjects left by one
    for (int i = index; i < subjectCount - 1; i++) {
        subjects[i] = subjects[i + 1];
    }
    subjectCount--;
    return true;
}

void displaySubjects() {
    if (subjectCount == 0) {
        cout << "No subjects added yet.\n";
        return;
    }
    cout << "\n----- Subjects -----\n";
    for (int i = 0; i < subjectCount; i++) {
        cout << i + 1 << ". " << subjects[i].name << endl;
    }
}

// =============================================================
//                       TASK FUNCTIONS
// =============================================================

bool addTask(string subject, string topic, string deadline,
             int priority, float plannedHours) {
    if (findSubject(subject) == -1) {
        cout << "Error: Subject \"" << subject << "\" does not exist.\n";
        return false;
    }
    if (!isValidName(topic)) {
        cout << "Error: Topic cannot be empty or contain '|'.\n";
        return false;
    }
    if (!isValidDate(deadline)) {
        cout << "Error: Date must be a real date in YYYY-MM-DD format.\n";
        return false;
    }
    if (!isValidPriority(priority)) {
        cout << "Error: Priority must be 1 (High), 2 (Medium) or 3 (Low).\n";
        return false;
    }
    if (!isValidHours(plannedHours)) {
        cout << "Error: Hours cannot be negative.\n";
        return false;
    }
    if (taskCount >= DATA_MAX_TASKS) {
        cout << "Error: Maximum number of tasks reached.\n";
        return false;
    }

    tasks[taskCount].subject = subject;
    tasks[taskCount].topic = topic;
    tasks[taskCount].deadline = deadline;
    tasks[taskCount].priority = priority;
    tasks[taskCount].plannedHours = plannedHours;
    tasks[taskCount].hoursStudied = 0;
    tasks[taskCount].done = false;
    taskCount++;
    return true;
}

bool editTask(int index, string topic, string deadline,
              int priority, float plannedHours) {
    if (index < 0 || index >= taskCount) {
        cout << "Error: Invalid task number.\n";
        return false;
    }
    if (!isValidName(topic) || !isValidDate(deadline) ||
        !isValidPriority(priority) || !isValidHours(plannedHours)) {
        cout << "Error: Invalid task details.\n";
        return false;
    }
    tasks[index].topic = topic;
    tasks[index].deadline = deadline;
    tasks[index].priority = priority;
    tasks[index].plannedHours = plannedHours;
    return true;
}

bool deleteTask(int index) {
    if (index < 0 || index >= taskCount) {
        cout << "Error: Invalid task number.\n";
        return false;
    }
    // shift all tasks after this one left by one
    for (int i = index; i < taskCount - 1; i++) {
        tasks[i] = tasks[i + 1];
    }
    taskCount--;
    return true;
}

bool markTaskDone(int index, bool done) {
    if (index < 0 || index >= taskCount) {
        cout << "Error: Invalid task number.\n";
        return false;
    }
    tasks[index].done = done;
    return true;
}

bool logStudyHours(int index, float hours) {
    if (index < 0 || index >= taskCount) {
        cout << "Error: Invalid task number.\n";
        return false;
    }
    if (hours <= 0 || !isValidHours(hours)) {
        cout << "Error: Hours must be more than 0.\n";
        return false;
    }
    tasks[index].hoursStudied += hours;
    return true;
}

void printTask(int i) {
    cout << i + 1 << ". [" << (tasks[i].done ? "Done" : "Pending") << "] "
         << tasks[i].subject << " - " << tasks[i].topic
         << " | Due: " << tasks[i].deadline
         << " | Priority: " << priorityText(tasks[i].priority)
         << " | Hours: " << tasks[i].hoursStudied << "/" << tasks[i].plannedHours
         << endl;
}

void displayTasks() {
    if (taskCount == 0) {
        cout << "No tasks added yet.\n";
        return;
    }
    cout << "\n----- All Tasks -----\n";
    for (int i = 0; i < taskCount; i++) printTask(i);
}

void displayTasksOfSubject(string subject) {
    bool found = false;
    cout << "\n----- Tasks for " << subject << " -----\n";
    for (int i = 0; i < taskCount; i++) {
        if (tasks[i].subject == subject) {
            printTask(i);
            found = true;
        }
    }
    if (!found) cout << "No tasks for this subject.\n";
}

// =============================================================
//                       FILE HANDLING
// =============================================================
// subjects.txt : one subject name per line
// tasks.txt    : one task per line, fields separated by '|'
//   subject|topic|deadline|priority|plannedHours|hoursStudied|done

bool saveData(string subjectFile, string taskFile) {
    ofstream sOut(subjectFile);
    ofstream tOut(taskFile);
    if (!sOut || !tOut) {
        cout << "Error: Could not open files for saving.\n";
        return false;
    }

    for (int i = 0; i < subjectCount; i++) {
        sOut << subjects[i].name << endl;
    }

    for (int i = 0; i < taskCount; i++) {
        tOut << tasks[i].subject << "|"
             << tasks[i].topic << "|"
             << tasks[i].deadline << "|"
             << tasks[i].priority << "|"
             << tasks[i].plannedHours << "|"
             << tasks[i].hoursStudied << "|"
             << tasks[i].done << endl;
    }

    sOut.close();
    tOut.close();
    return true;
}

bool loadData(string subjectFile, string taskFile) {
    subjectCount = 0;
    taskCount = 0;

    ifstream sIn(subjectFile);
    if (!sIn) return false;   // no file yet = first time running, start empty

    string line;
    while (getline(sIn, line) && subjectCount < DATA_MAX_SUBJECTS) {
        if (isValidName(line)) {
            subjects[subjectCount].name = line;
            subjectCount++;
        }
    }
    sIn.close();

    ifstream tIn(taskFile);
    if (!tIn) return true;    // subjects loaded, no tasks yet

    while (getline(tIn, line) && taskCount < DATA_MAX_TASKS) {
        stringstream ss(line);
        string field[7];
        int count = 0;
        while (count < 7 && getline(ss, field[count], '|')) count++;

        if (count != 7) continue;   // skip broken lines

        try {
            DataTask t;
            t.subject      = field[0];
            t.topic        = field[1];
            t.deadline     = field[2];
            t.priority     = stoi(field[3]);
            t.plannedHours = stof(field[4]);
            t.hoursStudied = stof(field[5]);
            t.done         = (field[6] == "1");
            tasks[taskCount] = t;
            taskCount++;
        } catch (...) {
            continue;               // skip lines with bad numbers
        }
    }
    tIn.close();
    return true;
}

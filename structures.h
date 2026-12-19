// structures.h
// SHARED structures. Member 1 owns this file - if Member 1's Subject/Task
// structs have different field names, change them here OR adjust progress_tracker.cpp.
#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
using namespace std;

const int MAX_SUBJECTS = 50;
const int MAX_TASKS = 500;

struct Date {
    int day;
    int month;
    int year;
};

struct Subject {
    int id;
    string name;
};

struct Task {
    int id;
    int subjectId;      // which subject this task belongs to
    string title;
    Date deadline;
    double hours;       // estimated hours
    bool completed;
};

#endif

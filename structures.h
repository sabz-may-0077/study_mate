// Shared data types for the study tracker (Member 1).
#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>

using namespace std;

const int MAX_SUBJECTS = 50;
const int MAX_TASKS = 500;

// Stores the day, month and year of a deadline.
struct Date {
    int day;
    int month;
    int year;
};

// Keeps a subject ID and its name together.
struct Subject {
    int id;
    string name;
};

// Stores one task and links it to a subject through subjectId.
struct Task {
    int id;
    int subjectId;
    string title;
    Date deadline;
    double hours;
    bool completed;
};

#endif


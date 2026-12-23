# StudyMate – Member 1: Data Structures and File Handling

Part of the PF Lab Project **#80: Personal Study Planner and Progress Tracking System**.

## Files

| File | What it contains |
|---|---|
| `data.h` | `Subject` and `Task` structures, global arrays, and all function declarations. Other members include this file. |
| `data.cpp` | All function definitions: input validation, subject functions, task functions, file saving and loading. |
| `main.cpp` | A console menu used only to test Member 1's functions. The Qt GUI (Member 2) will replace it. |

## Features

- Add, edit, delete, and display subjects (deleting a subject also deletes its tasks)
- Add, edit, delete, and display tasks (topic, deadline, priority, planned hours)
- Mark tasks as done or pending, and log study hours
- Save data to `subjects.txt` and `tasks.txt`, and load it when the program starts
- Input validation: empty names, invalid dates (e.g. 2026-02-30), invalid priority, negative hours

## Save file format

- `subjects.txt`: one subject name per line
- `tasks.txt`: one task per line: `subject|topic|deadline|priority|plannedHours|hoursStudied|done`

## For Member 2 and Member 3

Include `data.h` and use the global arrays `subjects[]`, `subjectCount`, `tasks[]`, and `taskCount`.
Deadlines are stored as `"YYYY-MM-DD"` text, so they can be compared directly with `<` for sorting and overdue checks.

## How to run

Compile `main.cpp` and `data.cpp` together, for example:

```
g++ main.cpp data.cpp -o studymate
```

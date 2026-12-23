// =============================================================
//  StudyMate - Personal Study Planner and Progress Tracking System
//  Member 1: Data Structures and File Handling
//  File: main.cpp  (console menu to test Member 1's functions)
//  Note: This menu is only for testing. Member 2 will replace it
//        with the Qt GUI, which will call the same functions.
// =============================================================
#include <iostream>
#include <string>
#include "data.h"
using namespace std;

const string SUBJECT_FILE = "subjects.txt";
const string TASK_FILE = "tasks.txt";

// reads a whole line (allows spaces in names)
string readLine(string message) {
    string s;
    cout << message;
    getline(cin, s);
    return s;
}

// keeps asking until the user types a valid whole number
int readInt(string message) {
    int x;
    while (true) {
        cout << message;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }
        cout << "Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

// keeps asking until the user types a valid number (decimals allowed)
float readFloat(string message) {
    float x;
    while (true) {
        cout << message;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }
        cout << "Please enter a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int main() {
    loadData(SUBJECT_FILE, TASK_FILE);
    cout << "Loaded " << subjectCount << " subjects and "
         << taskCount << " tasks.\n";

    int choice;
    do {
        cout << "\n========== StudyMate ==========\n";
        cout << "1. Add subject\n";
        cout << "2. Edit subject\n";
        cout << "3. Delete subject\n";
        cout << "4. View subjects\n";
        cout << "5. Add task\n";
        cout << "6. Edit task\n";
        cout << "7. Delete task\n";
        cout << "8. Mark task done / pending\n";
        cout << "9. Log study hours\n";
        cout << "10. View all tasks\n";
        cout << "11. View tasks of a subject\n";
        cout << "0. Save and exit\n";
        choice = readInt("Enter choice: ");

        if (choice == 1) {
            string name = readLine("Subject name: ");
            if (addSubject(name)) cout << "Subject added.\n";
        }
        else if (choice == 2) {
            string oldName = readLine("Current subject name: ");
            string newName = readLine("New subject name: ");
            if (editSubject(oldName, newName)) cout << "Subject renamed.\n";
        }
        else if (choice == 3) {
            string name = readLine("Subject to delete: ");
            if (deleteSubject(name)) cout << "Subject and its tasks deleted.\n";
        }
        else if (choice == 4) {
            displaySubjects();
        }
        else if (choice == 5) {
            displaySubjects();
            string subject  = readLine("Subject: ");
            string topic    = readLine("Topic: ");
            string deadline = readLine("Deadline (YYYY-MM-DD): ");
            int priority    = readInt("Priority (1 High, 2 Medium, 3 Low): ");
            float hours     = readFloat("Planned hours: ");
            if (addTask(subject, topic, deadline, priority, hours))
                cout << "Task added.\n";
        }
        else if (choice == 6) {
            displayTasks();
            int n           = readInt("Task number to edit: ");
            string topic    = readLine("New topic: ");
            string deadline = readLine("New deadline (YYYY-MM-DD): ");
            int priority    = readInt("New priority (1 High, 2 Medium, 3 Low): ");
            float hours     = readFloat("New planned hours: ");
            if (editTask(n - 1, topic, deadline, priority, hours))
                cout << "Task updated.\n";
        }
        else if (choice == 7) {
            displayTasks();
            int n = readInt("Task number to delete: ");
            if (deleteTask(n - 1)) cout << "Task deleted.\n";
        }
        else if (choice == 8) {
            displayTasks();
            int n = readInt("Task number: ");
            int d = readInt("1 = Done, 0 = Pending: ");
            if (markTaskDone(n - 1, d == 1)) cout << "Task status updated.\n";
        }
        else if (choice == 9) {
            displayTasks();
            int n = readInt("Task number: ");
            float h = readFloat("Hours studied: ");
            if (logStudyHours(n - 1, h)) cout << "Study hours logged.\n";
        }
        else if (choice == 10) {
            displayTasks();
        }
        else if (choice == 11) {
            string subject = readLine("Subject: ");
            displayTasksOfSubject(subject);
        }
        else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

        // save after every change so nothing is lost
        if (choice >= 1 && choice <= 9) saveData(SUBJECT_FILE, TASK_FILE);

    } while (choice != 0);

    saveData(SUBJECT_FILE, TASK_FILE);
    cout << "Data saved. Goodbye!\n";
    return 0;
}

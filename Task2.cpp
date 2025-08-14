#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

struct Task {
    string description;
    bool completed = false;
};

vector<Task> tasks;

void showTasks() {
    cout << "\n--- Your To-Do List ---\n";
    if (tasks.empty()) {
        cout << "No tasks yet! \n";
        return;
    }
    for (size_t i = 0; i < tasks.size(); i++) {
        cout << setw(2) << i + 1 << ". "
             << (tasks[i].completed ? "[✔] " : "[ ] ")
             << tasks[i].description << "\n";
    }
}

void addTask() {
    cin.ignore();
    Task t;
    cout << "Enter task description: ";
    getline(cin, t.description);
    tasks.push_back(t);
    cout << "Task added successfully!\n";
}

void markCompleted() {
    showTasks();
    if (tasks.empty()) return;
    int num;
    cout << "Enter task number to mark completed: ";
    cin >> num;
    if (num > 0 && num <= (int)tasks.size()) {
        tasks[num - 1].completed = true;
        cout << "Marked as completed!\n";
    } else {
        cout << "Invalid number.\n";
    }
}

void deleteTask() {
    showTasks();
    if (tasks.empty()) return;
    int num;
    cout << "Enter task number to delete: ";
    cin >> num;
    if (num > 0 && num <= (int)tasks.size()) {
        tasks.erase(tasks.begin() + num - 1);
        cout << "Task deleted.\n";
    } else {
        cout << "Invalid number.\n";
    }
}

void saveTasks() {
    ofstream out("tasks.txt");
    for (auto &t : tasks) {
        out << t.completed << "|" << t.description << "\n";
    }
}

void loadTasks() {
    ifstream in("tasks.txt");
    if (!in) return;
    tasks.clear();
    string line;
    while (getline(in, line)) {
        size_t pos = line.find("|");
        if (pos != string::npos) {
            Task t;
            t.completed = (line[0] == '1');
            t.description = line.substr(pos + 1);
            tasks.push_back(t);
        }
    }
}

int main() {
    loadTasks();
    int choice;
    do {
        cout << "\n====== TO-DO LIST ======\n";
        cout << "1. Show all tasks\n";
        cout << "2. Add a task\n";
        cout << "3. Mark task as completed\n";
        cout << "4. Delete a task\n";
        cout << "5. Save & Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        switch (choice) {
            case 1: showTasks(); break;
            case 2: addTask(); break;
            case 3: markCompleted(); break;
            case 4: deleteTask(); break;
            case 5: saveTasks(); cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 5);

    return 0;
}
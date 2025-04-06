#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <sstream>

using namespace std;

class Subtask {
public:
    string name;
    string description;
    string deadline;
    string status;

    Subtask(string n, string d, string dl, string s)
        : name(n), description(d), deadline(dl), status(s) {}
};

class Task {
public:
    string name;
    string description;
    string deadline;
    string status;
    vector<Subtask> subtasks;

    Task(string n, string d, string dl, string s)
        : name(n), description(d), deadline(dl), status(s) {}

    void addSubtask(const string& subtaskName, const string& subtaskDescription, const string& subtaskDeadline, const string& subtaskStatus) {
        subtasks.push_back(Subtask(subtaskName, subtaskDescription, subtaskDeadline, subtaskStatus));
    }

    void updateSubtaskStatus(const string& subtaskName, const string& newStatus) {
        for (auto& subtask : subtasks) {
            if (subtask.name == subtaskName) {
                subtask.status = newStatus;
            }
        }
        checkIfAllSubtasksDone();
    }

    void checkIfAllSubtasksDone() {
        bool allDone = all_of(subtasks.begin(), subtasks.end(), [](const Subtask& s) {
            return s.status == "done";
        });
        if (allDone) {
            status = "done";
        }
    }
};

class TaskManager {
private:
    vector<Task> tasks;

public:
    void addTask(const string& name, const string& description, const string& deadline, const string& status) {
        tasks.push_back(Task(name, description, deadline, status));
    }

    void addSubtaskToTask(const string& taskName, const string& subtaskName, const string& subtaskDescription, const string& subtaskDeadline, const string& subtaskStatus) {
        auto it = find_if(tasks.begin(), tasks.end(), [&taskName](const Task& task) {
            return task.name == taskName;
        });

        if (it != tasks.end()) {
            it->addSubtask(subtaskName, subtaskDescription, subtaskDeadline, subtaskStatus);
        }
    }

    void updateSubtaskStatus(const string& taskName, const string& subtaskName, const string& newStatus) {
        auto it = find_if(tasks.begin(), tasks.end(), [&taskName](const Task& task) {
            return task.name == taskName;
        });

        if (it != tasks.end()) {
            it->updateSubtaskStatus(subtaskName, newStatus);
        }
    }

    void loadTasksFromFile(const string& filename) {
        ifstream file(filename);
        if (file.is_open()) {
            string line;
            while (getline(file, line)) {
                istringstream iss(line);
                string type;
                iss >> type;
                if (type == "task") {
                    string name, description, deadline, status;
                    iss >> name >> description >> deadline >> status;
                    addTask(name, description, deadline, status);
                } else if (type == "subtask") {
                    string taskName, subtaskName, subtaskDescription, subtaskDeadline, subtaskStatus;
                    iss >> taskName >> subtaskName >> subtaskDescription >> subtaskDeadline >> subtaskStatus;
                    addSubtaskToTask(taskName, subtaskName, subtaskDescription, subtaskDeadline, subtaskStatus);
                }
            }
            file.close();
        } else {
            cerr << "Unable to open file";
        }
    }

    void saveTasksToFile(const string& filename) {
        ofstream file(filename);
        if (file.is_open()) {
            for (const auto& task : tasks) {
                file << "task " << task.name << " " << task.description << " " << task.deadline << " " << task.status << "\n";
                for (const auto& subtask : task.subtasks) {
                    file << "subtask " << task.name << " " << subtask.name << " " << subtask.description << " " << subtask.deadline << " " << subtask.status << "\n";
                }
            }
            file.close();
        } else {
            cerr << "Unable to open file";
        }
    }

    void displayTasks() {
        for (const auto& task : tasks) {
            cout << "Task Name: " << task.name << "\n"
                 << "Description: " << task.description << "\n"
                 << "Deadline: " << task.deadline << "\n"
                 << "Status: " << task.status << "\n";
            for (const auto& subtask : task.subtasks) {
                cout << "  Subtask Name: " << subtask.name << "\n"
                     << "  Description: " << subtask.description << "\n"
                     << "  Deadline: " << subtask.deadline << "\n"
                     << "  Status: " << subtask.status << "\n";
            }
            cout << "---------------------------\n";
        }
    }

    void displayTaskWithHighestPriority() {
        auto it = min_element(tasks.begin(), tasks.end(), [](const Task& t1, const Task& t2) {
            return t1.deadline < t2.deadline;
        });
        if (it != tasks.end()) {
            cout << "Task with highest priority:\n"
                 << "Task Name: " << it->name << "\n"
                 << "Description: " << it->description << "\n"
                 << "Deadline: " << it->deadline << "\n"
                 << "Status: " << it->status << "\n";
        }
    }

    void displayTasksByDeadline() {
        sort(tasks.begin(), tasks.end(), [](const Task& t1, const Task& t2) {
            return t1.deadline < t2.deadline;
        });
        displayTasks();
    }
};

int main() {
    TaskManager taskManager;
    string filename;

    cout << "Enter the filename to load tasks from: ";
    cin >> filename;

    taskManager.loadTasksFromFile(filename);
    taskManager.displayTasks();

    string userInput;
    cout << "Do you want to change the status of any task? (yes/no): ";
    cin >> userInput;

    if (userInput == "yes") {
        string taskName, subtaskName, newStatus;
        cout << "Enter the name of the task: ";
        cin >> taskName;
        cout << "Enter the name of the subtask: ";
        cin >> subtaskName;
        cout << "Enter the new status (to_do/done): ";
        cin >> newStatus;

        taskManager.updateSubtaskStatus(taskName, subtaskName, newStatus);

        cout << "Enter the filename to save updated tasks: ";
        cin >> filename;

        taskManager.saveTasksToFile(filename);
        cout << "Tasks saved successfully to " << filename << endl;
    }

    taskManager.displayTaskWithHighestPriority();
    taskManager.displayTasksByDeadline();

    return 0;
}

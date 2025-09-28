#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

using namespace std;

int ID;

struct todo {
    int id;
    string task;
};

// Utility: Print stylish header
void printHeader(const string &title) {
    system("cls");
    cout << "\t=======================================================================" << endl;
    cout << "\t                                                                       " << endl;
    cout << "\t                     " << title << endl;
    cout << "\t                                                                       " << endl;
    cout << "\t=======================================================================" << endl << endl;
}

// Add New Task
void addTodo() {
    printHeader("Add a New Task");

    todo todo;
    cout << "\n\tEnter new task : ";
    cin.ignore();
    getline(cin, todo.task);
    ID++;

    ofstream write;
    write.open("todo.txt", ios::app);
    write << "\n" << ID;
    write << "\n" << todo.task;
    write.close();

    write.open("id.txt");
    write << ID;
    write.close();

    char ch;
    cout << "\n\tTask added successfully.";
    cout << "\n\tDo you want to add another task? (y/n): ";
    cin >> ch;

    if (ch == 'y' || ch == 'Y') {
        addTodo();
    }
}

// Display All Tasks
void print(todo s) {
    cout << "\tID: " << s.id << " | Task: " << s.task << endl;
}

void readData() {
    printHeader("Your Current ToDo List");

    todo todo;
    ifstream read;
    read.open("todo.txt");
    cout << "\n\t------------------- TASKS -------------------\n";

    while (!read.eof()) {
        read >> todo.id;
        read.ignore();
        getline(read, todo.task);
        if (!todo.task.empty())
            print(todo);
    }
    read.close();
}

// Search Task
int searchData() {
    printHeader("Search a Task");

    int id;
    cout << "\n\tEnter task ID to search: ";
    cin >> id;
    todo todo;
    ifstream read;
    read.open("todo.txt");

    while (!read.eof()) {
        read >> todo.id;
        read.ignore();
        getline(read, todo.task);
        if (todo.id == id) {
            cout << "\n\tTask found:\n";
            print(todo);
            return id;
        }
    }

    cout << "\n\tTask with ID " << id << " not found.";
    return -1;
}

// Delete Single Task
void deleteData() {
    printHeader("Delete a Task");

    int id = searchData();
    if (id == -1) return;

    cout << "\n\tDo you want to delete this task? (y/n): ";
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        todo todo;
        ofstream tempFile;
        tempFile.open("temp.txt");
        ifstream read;
        read.open("todo.txt");

        while (!read.eof()) {
            read >> todo.id;
            read.ignore();
            getline(read, todo.task);
            if (todo.id != id && !todo.task.empty()) {
                tempFile << "\n" << todo.id;
                tempFile << "\n" << todo.task;
            }
        }
        read.close();
        tempFile.close();
        remove("todo.txt");
        rename("temp.txt", "todo.txt");
        cout << "\n\tTask deleted successfully.";
    } else {
        cout << "\n\tDeletion cancelled.";
    }
}

// Delete All Tasks
void deleteAllTasks() {
    printHeader("Delete All Tasks");

    cout << "\n\tAre you sure you want to delete ALL tasks? (y/n): ";
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
        ofstream clearFile("todo.txt", ios::trunc); // clear file
        clearFile.close();
        ID = 0;
        ofstream resetId("id.txt", ios::trunc);
        resetId << ID;
        resetId.close();
        cout << "\n\tAll tasks deleted successfully.";
    } else {
        cout << "\n\tOperation cancelled.";
    }
}

int main() {
    system("cls");
    system("Color 0A"); // Black background + Light Green text
    system("title ToDo List Manager");

    printHeader("Welcome to Your ToDo List");

    ifstream read;
    read.open("id.txt");
    if (!read.fail()) {
        read >> ID;
    } else {
        ID = 0;
    }
    read.close();

    while (true) {
        cout << endl << endl;
        cout << "\t1. Add a Task";
        cout << "\n\t2. View All Tasks";
        cout << "\n\t3. Search a Task";
        cout << "\n\t4. Delete a Task";
        cout << "\n\t5. Delete All Tasks";
        cout << "\n\t0. Exit";

        int choice;
        cout << "\n\n\tEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addTodo();
            break;
        case 2:
            readData();
            break;
        case 3:
            searchData();
            break;
        case 4:
            deleteData();
            break;
        case 5:
            deleteAllTasks();
            break;
        case 0:
            cout << "\n\tExiting ToDo App. Goodbye!" << endl;
            exit(0);
        default:
            cout << "\n\tPlease enter a valid choice (0-5)";
        }

        cout << "\n\n\tPress Enter to continue...";
        cin.ignore();
        cin.get();
    }
}
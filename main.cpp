#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
using namespace std;

struct Student
{
    int roll;
    string name;
    string branch;
};

Student s[100];
int count = 0;

// LOAD FROM FILE
void loadFromFile()
{
    ifstream fin("students.txt");
    count = 0;

    string line;

    while (getline(fin, line))
    {
        stringstream ss(line);

        ss >> s[count].roll;
        ss >> s[count].name;
        ss >> s[count].branch;

        count++;
    }

    fin.close();
}

// SAVE ALL TO FILE (overwrite)
void saveToFile()
{
    ofstream fout("students.txt");

    for (int i = 0; i < count; i++)
    {
        fout << s[i].roll << " "
             << s[i].name << " "
             << s[i].branch << "\n";
    }

    fout.close();
}

// ADD
void addStudent()
{
    cout << "Enter Roll No: ";
    cin >> s[count].roll;

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, s[count].name);

    cout << "Enter Branch: ";
    getline(cin, s[count].branch);

    count++;

    saveToFile();

    cout << "Student Added Successfully!\n";
}

// DISPLAY
void displayStudents()
{
    if (count == 0)
    {
        cout << "No students found!\n";
        return;
    }

    for (int i = 0; i < count; i++)
    {
        cout << "\nRoll: " << s[i].roll;
        cout << "\nName: " << s[i].name;
        cout << "\nBranch: " << s[i].branch << "\n";
    }
}

// UPDATE
void updateStudent()
{
    int roll;
    cout << "Enter Roll No to update: ";
    cin >> roll;

    for (int i = 0; i < count; i++)
    {
        if (s[i].roll == roll)
        {
            cin.ignore();

            cout << "Enter new Name: ";
            getline(cin, s[i].name);

            cout << "Enter new Branch: ";
            getline(cin, s[i].branch);

            saveToFile();

            cout << "Student Updated!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

// DELETE
void deleteStudent()
{
    int roll;
    cout << "Enter Roll No to delete: ";
    cin >> roll;

    for (int i = 0; i < count; i++)
    {
        if (s[i].roll == roll)
        {
            for (int j = i; j < count - 1; j++)
            {
                s[j] = s[j + 1];
            }

            count--;

            saveToFile();

            cout << "Student Deleted!\n";
            return;
        }
    }

    cout << "Student not found!\n";
}

int main()
{
    loadFromFile();

    int choice;

    while (1)
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
        {
            addStudent();
        }
        else if (choice == 2)
        {
            displayStudents();
        }
        else if (choice == 3)
        {
            updateStudent();
        }
        else if (choice == 4)
        {
            deleteStudent();
        }
        else if (choice == 5)
        {
            cout << "Exiting...\n";
            break;
        }
        else
        {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}
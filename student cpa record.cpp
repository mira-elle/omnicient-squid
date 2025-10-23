#include <iostream>
#include <string>
using namespace std;

const int MAX_STUDENTS = 10;
const int MAX_SUBJECTS = 5;

struct Subject {
    string subjectName;
    int credit;
    double mark;
    char grade;
};

struct Student {
    string name;
    int age;
    int numSubjects;
    Subject subjects[MAX_SUBJECTS];
    double cpa;
};

void inputStudent(Student &student);
void inputSubject(Subject &subject);
char calculateGrade(double mark);
double calculateCPA(Student student);
void displayStudents(Student students[], int count);

int main() {
    Student students[MAX_STUDENTS];
    int studentCount = 0;
    char choice;

    do {
        cout << "\n===== Student Record System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(); 

        switch (choice) {
            case '1':
                if (studentCount < MAX_STUDENTS) {
                    inputStudent(students[studentCount]);
                    studentCount++;
                } else {
                    cout << "Maximum number of students reached.\n";
                }
                break;
            case '2':
                displayStudents(students, studentCount);
                break;
            case '3':
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != '3');

    return 0;
}

void inputStudent(Student &student) {
    cout << "\nEnter student name: ";
    getline(cin, student.name);
    cout << "Enter age: ";
    cin >> student.age;
    cout << "Enter number of subjects (max " << MAX_SUBJECTS << "): ";
    cin >> student.numSubjects;

    while (student.numSubjects < 1 || student.numSubjects > MAX_SUBJECTS) {
        cout << "Invalid number! Please enter between 1 and " << MAX_SUBJECTS << ": ";
        cin >> student.numSubjects;
    }

    for (int i = 0; i < student.numSubjects; i++) {
        cout << "\n--- Enter details for Subject " << i + 1 << " ---\n";
        inputSubject(student.subjects[i]);
    }

    student.cpa = calculateCPA(student);
}

void inputSubject(Subject &subject) {
    cin.ignore();
    cout << "Enter subject name: ";
    getline(cin, subject.subjectName);
    cout << "Enter credit hours: ";
    cin >> subject.credit;
    cout << "Enter mark (0–100): ";
    cin >> subject.mark;

    while (subject.mark < 0 || subject.mark > 100) {
        cout << "Invalid mark! Enter again (0–100): ";
        cin >> subject.mark;
    }

    subject.grade = calculateGrade(subject.mark);
}

char calculateGrade(double mark) {
    if (mark >= 90) return 'A';
    else if (mark >= 80) return 'B';
    else if (mark >= 70) return 'C';
    else if (mark >= 60) return 'D';
    else return 'F';
}

double calculateCPA(Student student) {
    double total = 0;
    for (int i = 0; i < student.numSubjects; i++) {
        total += student.subjects[i].mark;
    }
    return total / student.numSubjects;
}

void displayStudents(Student students[], int count) {
    if (count == 0) {
        cout << "\nNo students to display.\n";
        return;
    }

    cout << "\n===== Student List =====\n";
    for (int i = 0; i < count; i++) {
        cout << "\nStudent " << i + 1 << ":\n";
        cout << "Name: " << students[i].name << "\n";
        cout << "Age: " << students[i].age << "\n";
        cout << "CPA: " << students[i].cpa << "\n";
        cout << "Subjects:\n";

        for (int j = 0; j < students[i].numSubjects; j++) {
            cout << "  - " << students[i].subjects[j].subjectName
                 << " | Credit: " << students[i].subjects[j].credit
                 << " | Mark: " << students[i].subjects[j].mark
                 << " | Grade: " << students[i].subjects[j].grade << "\n";
        }
    }
}

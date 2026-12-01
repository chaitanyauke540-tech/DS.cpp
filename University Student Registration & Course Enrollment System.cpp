#include <iostream>
#include <string>
using namespace std;

// Structure for course enrollment linked list
struct Course {
    string courseID;
    string courseName;
    Course* next;
};

// Structure for student linked list
struct Student {
    int rollNo;
    string name;
    string department;
    int semester;
    Course* courses;
    Student* next;
};

// Hash table size
const int SIZE = 10;

// Hash Table using Separate Chaining
Student* hashTable[SIZE] = {NULL};

// Hash function (Division Method)
int hashFunction(int rollNo) {
    return rollNo % SIZE;
}

// Search student using Roll Number
Student* searchStudent(int rollNo) {
    int index = hashFunction(rollNo);
    Student* temp = hashTable[index];

    while (temp != NULL) {
        if (temp->rollNo == rollNo)
            return temp;

        temp = temp->next;
    }

    return NULL;
}

// 1. Register new student
void registerStudent() {
    int rollNo, semester;
    string name, department;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    if (searchStudent(rollNo) != NULL) {
        cout << "Roll Number already exists!\n";
        return;
    }

    cout << "Enter Student Name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter Department: ";
    getline(cin, department);

    cout << "Enter Semester: ";
    cin >> semester;

    Student* newStudent = new Student;
    newStudent->rollNo = rollNo;
    newStudent->name = name;
    newStudent->department = department;
    newStudent->semester = semester;
    newStudent->courses = NULL;

    int index = hashFunction(rollNo);

    // Insert at beginning of bucket (Chaining)
    newStudent->next = hashTable[index];
    hashTable[index] = newStudent;

    cout << "Student registered successfully!\n";
}

// 2. Update student information
void updateStudent() {
    int rollNo;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* student = searchStudent(rollNo);

    if (student == NULL) {
        cout << "Student not found!\n";
        return;
    }

    cout << "Enter New Name: ";
    cin.ignore();
    getline(cin, student->name);

    cout << "Enter New Department: ";
    getline(cin, student->department);

    cout << "Enter New Semester: ";
    cin >> student->semester;

    cout << "Student information updated successfully!\n";
}

// 3. Enroll student in a course
void enrollCourse() {
    int rollNo;
    string courseID, courseName;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* student = searchStudent(rollNo);

    if (student == NULL) {
        cout << "Student not found!\n";
        return;
    }

    cout << "Enter Course ID: ";
    cin >> courseID;

    Course* temp = student->courses;

    while (temp != NULL) {
        if (temp->courseID == courseID) {
            cout << "Already enrolled in this course!\n";
            return;
        }
        temp = temp->next;
    }

    cout << "Enter Course Name: ";
    cin.ignore();
    getline(cin, courseName);

    Course* newCourse = new Course;
    newCourse->courseID = courseID;
    newCourse->courseName = courseName;

    newCourse->next = student->courses;
    student->courses = newCourse;

    cout << "Course enrollment successful!\n";
}

// 4. Withdraw student from a course
void withdrawCourse() {
    int rollNo;
    string courseID;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* student = searchStudent(rollNo);

    if (student == NULL) {
        cout << "Student not found!\n";
        return;
    }

    cout << "Enter Course ID to withdraw: ";
    cin >> courseID;

    Course* temp = student->courses;
    Course* prev = NULL;

    while (temp != NULL) {
        if (temp->courseID == courseID) {
            if (prev == NULL)
                student->courses = temp->next;
            else
                prev->next = temp->next;

            delete temp;
            cout << "Course withdrawn successfully!\n";
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Course not found!\n";
}

// 5. Display student details
void displayStudent() {
    int rollNo;

    cout << "Enter Roll Number: ";
    cin >> rollNo;

    Student* student = searchStudent(rollNo);

    if (student == NULL) {
        cout << "Student not found!\n";
        return;
    }

    cout << "\n--- Student Details ---\n";
    cout << "Roll Number: " << student->rollNo << endl;
    cout << "Name: " << student->name << endl;
    cout << "Department: " << student->department << endl;
    cout << "Semester: " << student->semester << endl;

    cout << "\nEnrolled Courses:\n";
    Course* temp = student->courses;

    if (temp == NULL)
        cout << "No courses enrolled.\n";

    while (temp != NULL) {
        cout << temp->courseID << " - "
             << temp->courseName << endl;
        temp = temp->next;
    }
}

// 6. Display all students
void displayAllStudents() {
    cout << "\n--- All Registered Students ---\n";
    bool hasStudents = false;

    for (int i = 0; i < SIZE; i++) {
        Student* temp = hashTable[i];

        while (temp != NULL) {
            hasStudents = true;
            cout << "Roll No: " << temp->rollNo
                 << " | Name: " << temp->name
                 << " | Department: " << temp->department
                 << " | Semester: " << temp->semester
                 << endl;
            temp = temp->next;
        }
    }

    if (!hasStudents)
        cout << "No students registered yet.\n";
}

// 7. Remove student record
void removeStudent() {
    int rollNo;

    cout << "Enter Roll Number to remove: ";
    cin >> rollNo;

    int index = hashFunction(rollNo);
    Student* temp = hashTable[index];
    Student* prev = NULL;

    while (temp != NULL) {
        if (temp->rollNo == rollNo) {
            if (prev == NULL)
                hashTable[index] = temp->next;
            else
                prev->next = temp->next;

            // Delete all enrolled courses
            Course* course = temp->courses;
            while (course != NULL) {
                Course* del = course;
                course = course->next;
                delete del;
            }

            delete temp;
            cout << "Student record removed successfully!\n";
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Student not found!\n";
}

// Free all allocated memory on exit
void freeAllMemory() {
    for (int i = 0; i < SIZE; i++) {
        Student* temp = hashTable[i];
        while (temp != NULL) {
            Course* c = temp->courses;
            while (c != NULL) {
                Course* delC = c;
                c = c->next;
                delete delC;
            }
            Student* delS = temp;
            temp = temp->next;
            delete delS;
        }
        hashTable[i] = NULL;
    }
}

// Main function
int main() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << " UNIVERSITY STUDENT REGISTRATION\

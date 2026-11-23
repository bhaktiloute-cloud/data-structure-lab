
#include<iostream>
#include<string>
#include<limits>
using namespace std;

// Course linked list
struct Course
{
    string courseName;
    Course* next;
};

// Student structure
struct Student
{
    int rollNo;
    string name;
    string department;
    Course* courses;

    Student* next;
    Student* hashNext;
};

Student* head = NULL;

const int SIZE = 10;
Student* hashTable[SIZE] = {NULL};

// Function declaration
Student* searchStudent(int rollNo);

// Hash function
int hashFunction(int rollNo)
{
    return rollNo % SIZE;
}

// Add student
void addStudent()
{
    Student* p = new Student;

    cout << "Enter student roll number: ";
    cin >> p->rollNo;

    // Check duplicate roll number
    if(searchStudent(p->rollNo) != NULL)
    {
        cout << "Roll number already exists!\n";
        delete p;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter student name: ";
    getline(cin, p->name);

    cout << "Enter department: ";
    getline(cin, p->department);

    p->courses = NULL;

    // Insert into main linked list
    p->next = head;
    head = p;

    // Insert into hash table
    int index = hashFunction(p->rollNo);

    p->hashNext = hashTable[index];
    hashTable[index] = p;

    cout << "New student added successfully!\n";
}

// Search student
Student* searchStudent(int rollNo)
{
    int index = hashFunction(rollNo);

    Student* temp = hashTable[index];

    while(temp != NULL)
    {
        if(temp->rollNo == rollNo)
            return temp;

        temp = temp->hashNext;
    }

    return NULL;
}

// Display all students
void displayStudent()
{
    Student* temp = head;

    if(temp == NULL)
    {
        cout << "No student records available!\n";
        return;
    }

    cout << "\n--- All Student Records ---\n";

    while(temp != NULL)
    {
        cout << "\nRoll Number: " << temp->rollNo << endl;
        cout << "Name: " << temp->name << endl;
        cout << "Department: " << temp->department << endl;

        cout << "Courses: ";

        Course* c = temp->courses;

        if(c == NULL)
            cout << "No courses enrolled";

        while(c != NULL)
        {
            cout << c->courseName;

            if(c->next != NULL)
                cout << ", ";

            c = c->next;
        }

        cout << endl;

        temp = temp->next;
    }
}

// Update student
void updateStudent()
{
    int rollNo;

    cout << "Enter roll number to update: ";
    cin >> rollNo;

    Student* p = searchStudent(rollNo);

    if(p == NULL)
    {
        cout << "Student not found!\n";
        return;
    }

    cout << "Enter new student name: ";
    cin >> ws;
    getline(cin, p->name);

    cout << "Enter new department: ";
    getline(cin, p->department);

    cout << "Student updated successfully!\n";
}

// Enroll student in course
void enrollCourse()
{
    int rollNo;

    cout << "Enter student roll number: ";
    cin >> rollNo;

    Student* p = searchStudent(rollNo);

    if(p == NULL)
    {
        cout << "Student not found!\n";
        return;
    }

    string courseName;

    cout << "Enter course name: ";
    cin >> ws;
    getline(cin, courseName);

    // Check duplicate course
    Course* temp = p->courses;

    while(temp != NULL)
    {
        if(temp->courseName == courseName)
        {
            cout << "Already enrolled in this course!\n";
            return;
        }

        temp = temp->next;
    }

    // Create new course node
    Course* c = new Course;

    c->courseName = courseName;
    c->next = p->courses;
    p->courses = c;

    cout << "Course enrolled successfully!\n";
}

// Withdraw student from course
void withdrawCourse()
{
    int rollNo;

    cout << "Enter student roll number: ";
    cin >> rollNo;

    Student* p = searchStudent(rollNo);

    if(p == NULL)
    {
        cout << "Student not found!\n";
        return;
    }

    string courseName;

    cout << "Enter course name to withdraw: ";
    cin >> ws;
    getline(cin, courseName);

    Course* temp = p->courses;
    Course* prev = NULL;

    while(temp != NULL)
    {
        if(temp->courseName == courseName)
        {
            if(prev == NULL)
                p->courses = temp->next;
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

// Remove student from hash table
void removeFromHash(int rollNo)
{
    int index = hashFunction(rollNo);

    Student* temp = hashTable[index];
    Student* prev = NULL;

    while(temp != NULL)
    {
        if(temp->rollNo == rollNo)
        {
            if(prev == NULL)
                hashTable[index] = temp->hashNext;
            else
                prev->hashNext = temp->hashNext;

            return;
        }

        prev = temp;
        temp = temp->hashNext;
    }
}

// Delete student record
void deleteStudent()
{
    int rollNo;

    cout << "Enter roll number to delete: ";
    cin >> rollNo;

    Student* temp = head;
    Student* prev = NULL;

    while(temp != NULL)
    {
        if(temp->rollNo == rollNo)
        {
            // Remove from main linked list
            if(prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            // Remove from hash table
            removeFromHash(rollNo);

            // Delete enrolled courses
            Course* c = temp->courses;

            while(c != NULL)
            {
                Course* del = c;
                c = c->next;
                delete del;
            }

            delete temp;

            cout << "Student record deleted successfully!\n";
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Student not found!\n";
}

// Main function
int main()
{
    int choice;

    do
    {
        cout << "\n===== UNIVERSITY STUDENT SYSTEM =====\n";
        cout << "1. ADD STUDENT\n";
        cout << "2. UPDATE STUDENT\n";
        cout << "3. ENROLL IN COURSE\n";
        cout << "4. WITHDRAW FROM COURSE\n";
        cout << "5. SEARCH STUDENT\n";
        cout << "6. DISPLAY ALL STUDENTS\n";
        cout << "7. DELETE STUDENT\n";
        cout << "8. EXIT\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                updateStudent();
                break;

            case 3:
                enrollCourse();
                break;

            case 4:
                withdrawCourse();
                break;

            case 5:
            {
                int rollNo;

                cout << "Enter roll number: ";
                cin >> rollNo;

                Student* p = searchStudent(rollNo);

                if(p != NULL)
                {
                    cout << "\nSTUDENT FOUND!\n";
                    cout << "Roll Number: " << p->rollNo << endl;
                    cout << "Name: " << p->name << endl;
                    cout << "Department: " << p->department << endl;

                    cout << "Courses: ";

                    Course* c = p->courses;

                    if(c == NULL)
                        cout << "No courses enrolled";

                    while(c != NULL)
                    {
                        cout << c->courseName;

                        if(c->next != NULL)
                            cout << ", ";

                        c = c->next;
                    }

                    cout << endl;
                }
                else
                    cout << "Student not found!\n";

                break;
            }

            case 6:
                displayStudent();
                break;

            case 7:
                deleteStudent();
                break;

            case 8:
                cout << "Exiting system...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while(choice != 8);

    // Free all allocated memory
    Student* temp = head;

    while(temp != NULL)
    {
        Student* del = temp;
        temp = temp->next;

        Course* c = del->courses;

        while(c != NULL)
        {
            Course* delCourse = c;
            c = c->next;
            delete delCourse;
        }

        delete del;
    }

    return 0;
}

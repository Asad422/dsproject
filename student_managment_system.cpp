#include <iostream>
#include <string>
#include <limits>

using namespace std;

class Queue;

// =====================================================
// PARTICIPANT 1 — STUDENT MANAGEMENT
// =====================================================

class Student {
private:
    string name;
    string id;

public:
    Student() : name(""), id("") {}
    Student(string studentName, string studentId)
        : name(studentName), id(studentId) {}

    string getName() { return name; }
    string getId() { return id; }
    void setName(string studentName) { name = studentName; }
};

template <typename T>
class LinkedList {
public:
    struct Node {
        T data;
        Node* next;
        Node(T value) : data(value), next(nullptr) {}
    };

private:
    Node* head;

public:
    LinkedList() : head(nullptr) {}

    ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void add(T value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
            return;
        }
        Node* current = head;
        while (current->next != nullptr) current = current->next;
        current->next = newNode;
    }

    void remove(string id) {
        while (head != nullptr && head->data.getId() == id) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* current = head;
        while (current != nullptr && current->next != nullptr) {
            if (current->next->data.getId() == id) {
                Node* temp = current->next;
                current->next = temp->next;
                delete temp;
                return;
            }
            current = current->next;
        }
    }

    Node* getHead() { return head; }
    bool isEmpty() { return head == nullptr; }

    int size() {
        int count = 0;
        Node* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }
};

// =====================================================
// PARTICIPANT 3 — QUEUE
// =====================================================

class Queue {
private:
    string* arr;
    int capacity;
    int currentSize;
    int frontIndex;
    int rearIndex;

public:
    Queue(int queueCapacity = 100)
        : capacity(queueCapacity), currentSize(0), frontIndex(0), rearIndex(-1) {
        arr = new string[capacity];
    }

    ~Queue() { delete[] arr; }

    void enqueue(string studentId) {
        if (isFull()) return;
        rearIndex = (rearIndex + 1) % capacity;
        arr[rearIndex] = studentId;
        currentSize++;
    }

    void dequeue() {
        if (isEmpty()) return;
        frontIndex = (frontIndex + 1) % capacity;
        currentSize--;
    }

    string front() {
        if (isEmpty()) return "";
        return arr[frontIndex];
    }

    bool isEmpty() { return currentSize == 0; }
    bool isFull() { return currentSize == capacity; }
    int size() { return currentSize; }

    void clear() {
        currentSize = 0;
        frontIndex = 0;
        rearIndex = -1;
    }
};

struct RegistrationAction {
    string studentId;
    string courseId;
};

class Stack {
private:
    RegistrationAction* arr;
    int capacity;
    int topIndex;

public:
    Stack(int stackCapacity = 100)
        : capacity(stackCapacity), topIndex(-1) {
        arr = new RegistrationAction[capacity];
    }

    ~Stack() { delete[] arr; }

    void push(RegistrationAction action) {
        if (!isFull()) arr[++topIndex] = action;
    }

    void pop() {
        if (!isEmpty()) topIndex--;
    }

    RegistrationAction top() {
        if (isEmpty()) return {"", ""};
        return arr[topIndex];
    }

    bool isEmpty() { return topIndex == -1; }
    bool isFull() { return topIndex == capacity - 1; }
};

// =====================================================
// PARTICIPANT 2 — COURSE & REGISTRATION
// =====================================================

class Course {
private:
    string name;
    string id;
    static const int MAX_STUDENTS = 5;
    string registeredStudentIds[MAX_STUDENTS];
    int registeredCount;
    Queue* waitingQueue;

public:
    Course() : name(""), id(""), registeredCount(0), waitingQueue(new Queue()) {}
    Course(string courseName, string courseId)
        : name(courseName), id(courseId), registeredCount(0), waitingQueue(new Queue()) {}

    // Deep copy is needed because Course owns its queue.
    Course(const Course& other)
        : name(other.name), id(other.id), registeredCount(other.registeredCount),
          waitingQueue(new Queue()) {
        for (int i = 0; i < registeredCount; i++)
            registeredStudentIds[i] = other.registeredStudentIds[i];
    }

    Course& operator=(const Course& other) {
        if (this != &other) {
            name = other.name;
            id = other.id;
            registeredCount = other.registeredCount;
            for (int i = 0; i < registeredCount; i++)
                registeredStudentIds[i] = other.registeredStudentIds[i];
            waitingQueue->clear();
        }
        return *this;
    }

    ~Course() { delete waitingQueue; }

    string getName() { return name; }
    string getId() { return id; }
    int getRegisteredCount() { return registeredCount; }
    int getMaxStudents() { return MAX_STUDENTS; }
    bool isFull() { return registeredCount >= MAX_STUDENTS; }

    bool hasStudent(string studentId) {
        for (int i = 0; i < registeredCount; i++)
            if (registeredStudentIds[i] == studentId) return true;
        return false;
    }

    bool addStudent(string studentId) {
        if (hasStudent(studentId) || isFull()) return false;
        registeredStudentIds[registeredCount++] = studentId;
        return true;
    }

    void removeStudent(string studentId) {
        for (int i = 0; i < registeredCount; i++) {
            if (registeredStudentIds[i] == studentId) {
                for (int j = i; j < registeredCount - 1; j++)
                    registeredStudentIds[j] = registeredStudentIds[j + 1];
                registeredCount--;
                return;
            }
        }
    }

    void addToWaitingQueue(string studentId) { waitingQueue->enqueue(studentId); }

    string getNextWaitingStudent() {
        if (waitingQueue->isEmpty()) return "";
        string nextId = waitingQueue->front();
        waitingQueue->dequeue();
        return nextId;
    }
};

// =====================================================
// COMMON CLASS — STUDENT MANAGEMENT SYSTEM
// =====================================================

class StudentManagementSystem {
private:
    LinkedList<Student> students;
    LinkedList<Course> courses;
    Stack undoStack;

public:
    StudentManagementSystem() : undoStack(100) {}

    // Participant 1
    void addStudent();
    void deleteStudent(string studentId);

    // Participant 2
    void addCourse();
    void deleteCourse(string courseId);
    void registerStudent(string studentId, string courseId);
    void cancelRegistration(string studentId, string courseId);

    // Participant 3
    void undo();

    // Participant 4
    Student* searchStudentById(string studentId);
    void searchStudentsByCourse(string courseId);
    void sortStudentsByName();
    void sortStudentsById();
    void displayMenu();
};

// =====================================================
// PARTICIPANT 1 — IMPLEMENTATION
// =====================================================

void StudentManagementSystem::addStudent() {
    string name, id;
    cout << "Enter student name: ";
    getline(cin >> ws, name);
    cout << "Enter student ID: ";
    cin >> id;

    if (searchStudentById(id) != nullptr) {
        cout << "A student with this ID already exists.\n";
        return;
    }
    students.add(Student(name, id));
    cout << "Student added successfully.\n";
}

void StudentManagementSystem::deleteStudent(string studentId) {
    if (searchStudentById(studentId) == nullptr) {
        cout << "Student not found.\n";
        return;
    }
    auto* courseNode = courses.getHead();
    while (courseNode != nullptr) {
        courseNode->data.removeStudent(studentId);
        courseNode = courseNode->next;
    }
    students.remove(studentId);
    cout << "Student deleted.\n";
}

// =====================================================
// PARTICIPANT 2 — IMPLEMENTATION
// =====================================================

void StudentManagementSystem::addCourse() {
    string name, id;
    cout << "Enter course name: ";
    getline(cin >> ws, name);
    cout << "Enter course ID: ";
    cin >> id;

    auto* current = courses.getHead();
    while (current != nullptr) {
        if (current->data.getId() == id) {
            cout << "A course with this ID already exists.\n";
            return;
        }
        current = current->next;
    }
    courses.add(Course(name, id));
    cout << "Course added successfully.\n";
}

void StudentManagementSystem::deleteCourse(string courseId) {
    auto* current = courses.getHead();
    while (current != nullptr && current->data.getId() != courseId)
        current = current->next;
    if (current == nullptr) {
        cout << "Course not found.\n";
        return;
    }
    courses.remove(courseId);
    cout << "Course deleted.\n";
}

void StudentManagementSystem::registerStudent(string studentId, string courseId) {
    if (searchStudentById(studentId) == nullptr) {
        cout << "Student not found.\n";
        return;
    }

    auto* current = courses.getHead();
    while (current != nullptr && current->data.getId() != courseId)
        current = current->next;
    if (current == nullptr) {
        cout << "Course not found.\n";
        return;
    }

    if (current->data.hasStudent(studentId)) {
        cout << "Student is already registered in this course.\n";
        return;
    }

    if (current->data.addStudent(studentId)) {
        undoStack.push({studentId, courseId});
        cout << "Registration completed.\n";
    } else {
        current->data.addToWaitingQueue(studentId);
        cout << "Course is full. Student added to the waiting list.\n";
    }
}

void StudentManagementSystem::cancelRegistration(string studentId, string courseId) {
    auto* current = courses.getHead();
    while (current != nullptr && current->data.getId() != courseId)
        current = current->next;
    if (current == nullptr) {
        cout << "Course not found.\n";
        return;
    }
    if (!current->data.hasStudent(studentId)) {
        cout << "This student is not registered in the course.\n";
        return;
    }

    current->data.removeStudent(studentId);
    string nextId = current->data.getNextWaitingStudent();
    if (!nextId.empty() && searchStudentById(nextId) != nullptr)
        current->data.addStudent(nextId);
    cout << "Registration cancelled.\n";
}

// =====================================================
// PARTICIPANT 3 — UNDO
// =====================================================

void StudentManagementSystem::undo() {
    if (undoStack.isEmpty()) {
        cout << "There is no action to undo.\n";
        return;
    }

    RegistrationAction action = undoStack.top();
    undoStack.pop();

    auto* current = courses.getHead();
    while (current != nullptr && current->data.getId() != action.courseId)
        current = current->next;

    if (current != nullptr && current->data.hasStudent(action.studentId)) {
        current->data.removeStudent(action.studentId);
        cout << "Last registration action was undone.\n";
    } else {
        cout << "The registration could not be undone.\n";
    }
}

// =====================================================
// PARTICIPANT 4 — SEARCH
// =====================================================

Student* StudentManagementSystem::searchStudentById(string studentId) {
    auto* current = students.getHead();
    while (current != nullptr) {
        if (current->data.getId() == studentId)
            return &(current->data);
        current = current->next;
    }
    return nullptr;
}

void StudentManagementSystem::searchStudentsByCourse(string courseId) {
    auto* courseNode = courses.getHead();
    while (courseNode != nullptr && courseNode->data.getId() != courseId)
        courseNode = courseNode->next;

    if (courseNode == nullptr) {
        cout << "Course not found.\n";
        return;
    }

    cout << "\nStudents registered in " << courseNode->data.getName() << ":\n";
    bool found = false;
    auto* studentNode = students.getHead();
    while (studentNode != nullptr) {
        if (courseNode->data.hasStudent(studentNode->data.getId())) {
            cout << "Name: " << studentNode->data.getName()
                 << " | ID: " << studentNode->data.getId() << '\n';
            found = true;
        }
        studentNode = studentNode->next;
    }
    if (!found) cout << "No students are registered in this course.\n";
}

// =====================================================
// PARTICIPANT 4 — SORTING
// =====================================================

void StudentManagementSystem::sortStudentsByName() {
    if (students.size() < 2) {
        cout << "There are not enough students to sort.\n";
        return;
    }

    for (int i = 0; i < students.size() - 1; i++) {
        auto* current = students.getHead();
        while (current != nullptr && current->next != nullptr) {
            if (current->data.getName() > current->next->data.getName()) {
                Student temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
            }
            current = current->next;
        }
    }
    cout << "Students sorted by name.\n";
}

void StudentManagementSystem::sortStudentsById() {
    if (students.size() < 2) {
        cout << "There are not enough students to sort.\n";
        return;
    }

    for (int i = 0; i < students.size() - 1; i++) {
        auto* current = students.getHead();
        while (current != nullptr && current->next != nullptr) {
            if (current->data.getId() > current->next->data.getId()) {
                Student temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
            }
            current = current->next;
        }
    }
    cout << "Students sorted by ID.\n";
}

// =====================================================
// PARTICIPANT 4 — MENU
// =====================================================

void StudentManagementSystem::displayMenu() {
    int choice = -1;

    do {
        cout << "\n STUDENT MANAGEMENT SYSTEM \n";
        cout << "1. Add student\n";
        cout << "2. Delete student\n";
        cout << "3. Add course\n";
        cout << "4. Delete course\n";
        cout << "5. Register student in course\n";
        cout << "6. Cancel registration\n";
        cout << "7. Search student by ID\n";
        cout << "8. Show students by course\n";
        cout << "9. Sort students by name\n";
        cout << "10. Sort students by ID\n";
        cout << "11. Undo last registration action\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid number.\n";
            continue;
        }

        string studentId, courseId;
        switch (choice) {
        case 1:
            addStudent();
            break;
        case 2:
            cout << "Enter student ID: ";
            cin >> studentId;
            deleteStudent(studentId);
            break;
        case 3:
            addCourse();
            break;
        case 4:
            cout << "Enter course ID: ";
            cin >> courseId;
            deleteCourse(courseId);
            break;
        case 5:
            cout << "Enter student ID: ";
            cin >> studentId;
            cout << "Enter course ID: ";
            cin >> courseId;
            registerStudent(studentId, courseId);
            break;
        case 6:
            cout << "Enter student ID: ";
            cin >> studentId;
            cout << "Enter course ID: ";
            cin >> courseId;
            cancelRegistration(studentId, courseId);
            break;
        case 7: {
            cout << "Enter student ID: ";
            cin >> studentId;
            Student* student = searchStudentById(studentId);
            if (student != nullptr) {
                cout << "Student found.\nName: " << student->getName()
                     << "\nID: " << student->getId() << '\n';
            } else {
                cout << "Student not found.\n";
            }
            break;
        }
        case 8:
            cout << "Enter course ID: ";
            cin >> courseId;
            searchStudentsByCourse(courseId);
            break;
        case 9:
            sortStudentsByName();
            break;
        case 10:
            sortStudentsById();
            break;
        case 11:
            undo();
            break;
        case 0:
            cout << "Program closed.\n";
            break;
        default:
            cout << "Invalid option. Try again.\n";
        }
    } while (choice != 0);
}

int main() {
    StudentManagementSystem system;
    system.displayMenu();
    return 0;
}

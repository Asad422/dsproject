#include <iostream>
#include <string>
#include <limits>
using namespace std;

// 1 - Шариф
// 2 - Асад
// 3 - Саид
// 4 - Шаха

// =====================================================
//  1 — STUDENT MANAGEMENT
// =====================================================

class Student {
private:
  string name;
  string id;

public:
  Student();
  Student(string name, string id);

  string getName();
  string getId();

  void setName(string name);
};

template <typename T> class LinkedList {
public:
  struct Node {
    T data;
    Node *next;

    Node(T value) : data(value), next(nullptr) {}
  };

private:
  Node *head;

public:
  LinkedList();
  ~LinkedList();

  void add(T value);
  void remove(string id);

  Node *getHead();

  bool isEmpty();
  int size();
};

// Student

Student::Student() : name(""), id("") {}

Student::Student(string name, string id) : name(name), id(id) {}

string Student::getName() { return name; }

string Student::getId() { return id; }

void Student::setName(string name) { this->name = name; }

// LinkedList

template <typename T> LinkedList<T>::LinkedList() : head(nullptr) {}

template <typename T> LinkedList<T>::~LinkedList() {
  // Free every node
  while (head != nullptr) {
    Node *tmp = head;
    head = head->next;
    delete tmp;
  }
}

template <typename T> void LinkedList<T>::add(T value) {
  // Append to the tail, O(n)
  Node *newNode = new Node(value);
  if (head == nullptr) {
    head = newNode;
    return;
  }
  Node *cur = head;
  while (cur->next != nullptr)
    cur = cur->next;
  cur->next = newNode;
}

template <typename T> void LinkedList<T>::remove(string id) {
  // Remove the first node whose data has this ID, O(n)
  Node *cur = head;
  Node *prev = nullptr;
  while (cur != nullptr) {
    if (cur->data.getId() == id) {
      if (prev == nullptr)
        head = cur->next;
      else
        prev->next = cur->next;
      delete cur;
      return;
    }
    prev = cur;
    cur = cur->next;
  }
}

template <typename T> typename LinkedList<T>::Node *LinkedList<T>::getHead() {
  return head;
}

template <typename T> bool LinkedList<T>::isEmpty() { return head == nullptr; }

template <typename T> int LinkedList<T>::size() {
  int count = 0;
  for (Node *cur = head; cur != nullptr; cur = cur->next)
    count++;
  return count;
}

// =====================================================
// PARTICIPANT 3 — DATA STRUCTURES & UNDO
// =====================================================

// FIFO Queue

class Queue {
private:
  string *arr;
  int capacity;
  int currentSize;
  int frontIndex;
  int rearIndex;

public:
  Queue(int capacity = 100);
  ~Queue();

  void enqueue(string studentId);
  void dequeue();

  string front();

  bool isEmpty();
  bool isFull();

  int size();
  void clear();
};

Queue::Queue(int capacity) {
  // Create an empty queue with the given capacity
  if (capacity <= 0) {
    cout << "Invalid capacity, using 100." << endl;
    capacity = 100;
  }
  this->capacity = capacity;
  this->currentSize = 0;
  this->frontIndex = 0;
  this->rearIndex = -1;
  this->arr = new string[capacity];
}
Queue::~Queue() {
  // Free the memory of the array
  delete[] this->arr;
}

// methods for enqueue, dequeue, front, isEmpty, isFull, size, and clear
bool Queue::isEmpty() {
  return currentSize == 0; // Check if the queue is empty
}
bool Queue::isFull() {
  return currentSize == capacity; // Check if the queue is full
}
int Queue::size() {
  return currentSize; // Return the current size of the queue
}
void Queue::enqueue(string studentId) { // Add a student ID to the queue O(1)
  if (isFull()) {                       // Check if the queue is full
    cout << "Queue is full. Cannot enqueue." << endl;
    return;
  }
  rearIndex =
      (rearIndex + 1) %
      capacity; // Move the rear index to the next position in a circular manner
  arr[rearIndex] = studentId; // Store the student ID at the rear index
  currentSize++;              // Increment the current size of the queue
}
void Queue::dequeue() { // Remove a student ID from the queue O(1)
  if (isEmpty()) {      // Check if the queue is empty
    cout << "Queue is empty. Cannot dequeue." << endl;
    return;
  }
  frontIndex = (frontIndex + 1) % capacity; // Move the front index to the next
                                            // position in a circular manner
  currentSize--; // Decrement the current size of the queue
}
string Queue::front() { // Get the student ID at the front of the queue O(1)
  if (isEmpty()) {
    return ""; // Return an error value

  } else {
    return arr[frontIndex]; // Return the student ID at the front index
  }
}
void Queue::clear() {
  // clear the queue by resetting the indices and size
  frontIndex = 0;
  rearIndex = -1;
  currentSize = 0;
}

// Stack for Undo

struct RegistrationAction {
  string studentId;
  string courseId;
};

class Stack {
private:
  RegistrationAction *arr;
  int capacity;
  int topIndex;

public:
  Stack(int capacity = 100);
  ~Stack();

  void push(RegistrationAction action);
  void pop();

  RegistrationAction top();

  bool isEmpty();
  bool isFull();
};

Stack::Stack(int capacity) {
  // Create an empty stack with the given capacity
  if (capacity <= 0) {
    cout << "Invalid capacity, using 100." << endl;
    capacity = 100;
  }
  this->capacity = capacity;
  this->topIndex = -1;
  this->arr = new RegistrationAction[capacity];
}
Stack::~Stack() {
  // free the memmory of the array
  delete[] this->arr;
}
bool Stack::isEmpty() {
  return topIndex == -1; // Check if the stack is empty
}
bool Stack::isFull() {
  return topIndex == capacity - 1; // Check if the stack is full
}
void Stack::push(
    RegistrationAction action) { // Add a registration action to the stack O(1)
  if (isFull()) {                // Check if the stack is full
    cout << "Stack is full. Cannot push." << endl;
    return;
  }
  arr[++topIndex] =
      action; // Increment the top index and store the action at the top index
}
void Stack::pop() { // Remove a registration action from the stack O(1)
  if (isEmpty()) {  // Check if the stack is empty
    cout << "Stack is empty. Cannot pop." << endl;
    return;
  }
  topIndex--; // Decrement the top index
}
RegistrationAction
Stack::top() {     // Get the registration action at the top of the stack O(1)
  if (isEmpty()) { // Check if the stack is empty
    cout << "Stack is empty. Cannot get top." << endl;
    return RegistrationAction(); // Return an error value
  }
  return arr[topIndex]; // Return the action at the top index
}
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

  Queue *waitingQueue = nullptr;

public:
  Course();
  Course(string name, string id){
    this->registeredCount = 0;
    this->name = name;
    this->id = id;
  };

  string getName(){
    return this->name;
  };
  string getId(){
    return this->id;
  };

  int getRegisteredCount(){
    return registeredCount;
  };
  int getMaxStudents(){
    return MAX_STUDENTS;
  };

  bool isFull(){
    if (registeredCount >= MAX_STUDENTS){
        return true;
    }else{
        return false;
    }
  };

  void addStudent(string studentId){
    if(isFull()){
        addToWaitingQueue(studentId);
    }
    else{
        registeredStudentIds[registeredCount] = studentId;
        registeredCount++;
    }
  };
  void removeStudent(string studentId){
    int index = -1;
    for (int i = 0; i < registeredCount; i++) {
        if (registeredStudentIds[i] == studentId) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        return;
    }

    // Shift elements to the left

    for (int i = index; i < registeredCount - 1; i++) {
        registeredStudentIds[i] = registeredStudentIds[i + 1];
    }

    registeredCount--;
  };

  void addToWaitingQueue(string studentId);
  string getNextWaitingStudent();
  bool isStudentRegistered(string studentId);
  bool isStudentInWaitingList(string studentId);
  void removeFromWaitingQueue(string studentId);

  
};
void Course::addToWaitingQueue(
    string studentId) { // Add a student ID to the waiting queue
  if (waitingQueue ==
      nullptr) { // If the waiting queue is not initialized, create a new queue
    waitingQueue = new Queue(); // Create a new queue for the waiting list
  }
  waitingQueue->enqueue(studentId); // Add the student ID to the waiting queue
}
string Course::getNextWaitingStudent() { // Get the next student ID from the
                                         // waiting queue
  if (waitingQueue == nullptr ||
      waitingQueue->isEmpty()) { // If the waiting queue is not initialized or
                                 // empty, return an empty string
    return "";
  } else {
    string waitingStudentId =
        waitingQueue
            ->front(); // Get the student ID at the front of the waiting queue
    waitingQueue->dequeue(); // Remove the student ID from the waiting queue
    return waitingStudentId; // Return the student ID
  }
}

// =====================================================
// COMMON CLASS — STUDENT MANAGEMENT SYSTEM
// =====================================================

class StudentManagementSystem {

private:
  LinkedList<Student> students;
  LinkedList<Course> courses;

  Stack undoStack;
  Course *findCourseById(
      string courseId); // Find a course by its ID in the courses linked list

public:
  StudentManagementSystem();

  // PARTICIPANT 1 — Student Management

  void addStudent();
  void deleteStudent(string studentId);

  // PARTICIPANT 2 — Course & Registration

  void addCourse(){
     string courseId;
     string courseName;
     cout << "Enter course ID" << endl;
     cin >> courseId;

     // Check if course already exists

    if (findCourseById(courseId) != nullptr) {

        cout << "Course already exists!" << endl;

        return;

    }

    cout << "Enter course name: ";

    cin.ignore();

    getline(cin, courseName);

    Course newCourse(courseName, courseId);

    courses.add(newCourse);

    cout << "Course added successfully!" << endl;

     
  };

  void deleteCourse(string courseId) {

    Course* course = findCourseById(courseId);

    if (course == nullptr) {

        cout << "Course not found!" << endl;

        return;

    }

    courses.remove(courseId);

    cout << "Course deleted successfully!" << endl;

};
  void registerStudent(string studentId, string courseId) {

    Course* course = findCourseById(courseId);

    if (course == nullptr) {
        cout << "Course not found!" << endl;
        return;
    }

    // Check if student exists
    Student* student = searchStudentById(studentId);

    if (student == nullptr) {
        cout << "Student not found!" << endl;
        return;
    }

    // Check if student is already registered
    if (course->isStudentRegistered(studentId)) {
        cout << "Student is already registered for this course!" << endl;
        return;
    }

    // Check if course is full
    if (course->isFull()) {
        if (course->isStudentInWaitingList(studentId)) {
            cout << "Student is already in the waiting list!" << endl;
            return;
        }
        course->addStudent(studentId);
        cout << "Course is full, added to waiting list!" << endl;
        return;
    }

    course->addStudent(studentId);

    cout << "Student registered successfully!" << endl;
}
  void cancelRegistration(string studentId, string courseId);

  // PARTICIPANT 3 — Undo

  void undo();

  // PARTICIPANT 4 — Search

  Student *searchStudentById(string studentId);

  void searchStudentsByCourse(string courseId);

  // PARTICIPANT 4 — Sorting

  void sortStudentsByName();
  void sortStudentsById();

  // PARTICIPANT 4 — Interface

  void displayMenu();
};
Course *StudentManagementSystem::findCourseById(
    string courseId) { // Find a course by its ID in the courses linked list
  LinkedList<Course>::Node *current =
      courses.getHead();       // Get the head of the courses linked list
  while (current != nullptr) { // While the current node is not null the
                               // complexity is O(1) best case O(n) worst case
    if (current->data.getId() ==
        courseId) { // If the current course ID matches the given course ID
      return &(current->data); // Return a pointer to the current course
    }
    current = current->next; // Move to the next node in the linked list
  }
  return nullptr; // If no course is found, return nullptr
}
void StudentManagementSystem::cancelRegistration(string studentId,
                                                 string courseId) {
  Course *course = findCourseById(courseId);
  if (course == nullptr) { // Check if the course exists
    cout << "Course not found." << endl;
    return;
  }
  int count = course->getRegisteredCount();
  course->removeStudent(studentId); // Remove the student from the course
  if (count ==
      course
          ->getRegisteredCount()) { // If the student was not registered, return
    cout << "Student was not registered in this course." << endl;
    return;
  }
  undoStack.push(
      {studentId,
       courseId}); // Push the registration action onto the undo stack
  cout << "Registration cancelled successfully." << endl;

  string nextStudent =
      course->getNextWaitingStudent(); // Get the next student from the waiting
                                       // queue
  if (!nextStudent.empty()) {
    course->addStudent(
        nextStudent); // Register the next student from the waiting queue
    cout << "Student " << nextStudent
         << " has been registered from the waiting list." << endl;
  }
}
// Undo the last registration cancellation: put the student back into the course.
// Stack (LIFO) gives the most recent cancellation first. O(n) because of the course search.
void StudentManagementSystem::undo() {

  if (undoStack.isEmpty()) { // Check if the undo stack is empty
    cout << "Nothing to undo." << endl;
    return;
  }
  RegistrationAction last = undoStack.top(); // Most recent cancellation
  undoStack.pop();                           // Remove it from the stack
  Course *course = findCourseById(last.courseId); // Find the course of that cancellation
  if (course == nullptr) { // Course was deleted after the cancellation
    cout << "Course not found. Undo not possible." << endl;
    return;
  }
  if (course->isFull()) { // Seat was already given to a student from the waiting list
    cout << "Course is full. Undo not possible." << endl;
    return;
  } else {
    course->addStudent(last.studentId); // Register the student back
    cout << "Undo successful. Student " << last.studentId
         << " re-registered in course " << last.courseId << "." << endl;
  }
}

// Is the student in this course's registered list? Linear search, O(n).
bool Course::isStudentRegistered(string studentId) {
  for (int i = 0; i < registeredCount; i++) {
    if (registeredStudentIds[i] == studentId) {
      return true;
    }
  }
  return false;
}

// Is the student in the waiting queue? Rotate the queue once: O(n).
bool Course::isStudentInWaitingList(string studentId) {
  if (waitingQueue == nullptr) {
    return false;
  }
  bool found = false;
  int n = waitingQueue->size();
  for (int i = 0; i < n; i++) {
    string id = waitingQueue->front();
    waitingQueue->dequeue();
    if (id == studentId) {
      found = true;
    }
    waitingQueue->enqueue(id); // put it back, order stays the same
  }
  return found;
}

// Remove a student from the waiting queue, keeping the order of the others. O(n).
void Course::removeFromWaitingQueue(string studentId) {
  if (waitingQueue == nullptr) {
    return;
  }
  int n = waitingQueue->size();
  for (int i = 0; i < n; i++) {
    string id = waitingQueue->front();
    waitingQueue->dequeue();
    if (id != studentId) {
      waitingQueue->enqueue(id);
    }
  }
}

// =====================================================
// PARTICIPANT 1 — IMPLEMENTATION
// =====================================================

StudentManagementSystem::StudentManagementSystem() {}

void StudentManagementSystem::addStudent() {
  string name, id;
  cout << "Enter student name: ";
  getline(cin >> ws, name);
  cout << "Enter student ID: ";
  cin >> id;

  if (searchStudentById(id) != nullptr) {
    cout << "A student with this ID already exists." << endl;
    return;
  }
  students.add(Student(name, id));
  cout << "Student added successfully." << endl;
}

// Delete a student and remove them from every course and waiting list.
// A freed seat goes to the next student in that course's waiting list.
void StudentManagementSystem::deleteStudent(string studentId) {
  if (searchStudentById(studentId) == nullptr) {
    cout << "Student not found." << endl;
    return;
  }
  LinkedList<Course>::Node *current = courses.getHead();
  while (current != nullptr) {
    Course &course = current->data;
    course.removeFromWaitingQueue(studentId);
    if (course.isStudentRegistered(studentId)) {
      course.removeStudent(studentId);
      string nextStudent = course.getNextWaitingStudent();
      if (!nextStudent.empty()) {
        course.addStudent(nextStudent);
        cout << "Student " << nextStudent << " has been registered in "
             << course.getId() << " from the waiting list." << endl;
      }
    }
    current = current->next;
  }
  students.remove(studentId);
  cout << "Student deleted." << endl;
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
        if (courseNode->data.isStudentRegistered(studentNode->data.getId())) {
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
        cout << "11. Undo last cancellation\n";
        cout << "0. Exit\n";
        cout << "Choose an option: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid number.\n";
            choice = -1; // failed read sets choice to 0, which would exit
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

// =====================================================
// MAIN
// =====================================================


int main() {

  StudentManagementSystem system;

  system.displayMenu();

  return 0;
}
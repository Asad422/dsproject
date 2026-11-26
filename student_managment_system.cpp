#include <iostream>

using namespace std;


int main(){
    
}

struct Student{
    private:
    string name;
    string id;
    Student();

};

struct Course{
    private:
    string name;
    Student registeredStudents[5];   
};


class StudentManagmentSystem{
    
};

// Stuctures

class Queue {
private:
    int* arr;
    int capacity;
    int currentSize = 0;
    int frontIndex = -1;
    int rearIndex =  -1;

public:
    Queue(int capacity){
        this->capacity = capacity;
        this->arr = new int[capacity];
    };
    ~Queue(){
        delete[] arr;
    };
    void enqueue(int value){
    if (currentSize == capacity) {
        cout << "Overflow";
        return;
    }
    if (currentSize == 0) {
        frontIndex = 0;
    }
       rearIndex++;
       arr[rearIndex] = value;
       currentSize++;  
    }
    void dequeue(){
        if(currentSize == 0){
             cout << "Queue is empty" << endl;
             return;
        }
        if (currentSize == 1) {
            frontIndex = -1;
            rearIndex = -1;
        } else {
            frontIndex++;
        }
    currentSize--;
    };

    int front(){
        return arr[frontIndex];
    };        
    int rear(){
        return arr[rearIndex];
    };

    bool isEmpty(){
       return currentSize == 0;
    };
    bool isFull(){
        return capacity == currentSize;
    };

    int size(){
        return currentSize;
    };
    void clear(){
       
    };
};

class LinkedList{
    Node *head;
    LinkedList() : head(nullptr){}
};

struct Node{
    Course data;
    Node *next;
};
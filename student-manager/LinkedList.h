#pragma once
#include <string>
using namespace std;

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
    LinkedList();
    ~LinkedList();

    void add(T value);
    void remove(string id);

    Node* getHead();

    bool isEmpty();
    int size();
};

template <typename T>
LinkedList<T>::LinkedList() : head(nullptr) {}

template <typename T>
LinkedList<T>::~LinkedList() {
    while (head != nullptr) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

template <typename T>
void LinkedList<T>::add(T value) {
    Node* newNode = new Node(value);
    if (head == nullptr) {
        head = newNode;
        return;
    }
    Node* cur = head;
    while (cur->next != nullptr) cur = cur->next;
    cur->next = newNode;
}

template <typename T>
void LinkedList<T>::remove(string id) {
    Node* cur = head;
    Node* prev = nullptr;
    while (cur != nullptr) {
        if (cur->data.getId() == id) {
            if (prev == nullptr) head = cur->next;
            else prev->next = cur->next;
            delete cur;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

template <typename T>
typename LinkedList<T>::Node* LinkedList<T>::getHead() { return head; }

template <typename T>
bool LinkedList<T>::isEmpty() { return head == nullptr; }

template <typename T>
int LinkedList<T>::size() {
    int count = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) count++;
    return count;
}
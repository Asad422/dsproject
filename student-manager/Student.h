#pragma once
#include <string>
using namespace std;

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
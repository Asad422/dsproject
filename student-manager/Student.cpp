#include "Student.h"

Student::Student() : name(""), id("") {}

Student::Student(string name, string id) : name(name), id(id) {}

string Student::getName() { return name; }

string Student::getId() { return id; }

void Student::setName(string name) { this->name = name; }
#include <iostream>
#include "models.h"

using namespace std;

void myString::assignText(const char* str) {
    if (!str) return;

    _length = strlen(str);

    if (_length >= _capacity) {
        _capacity = _length + 1;
    }

    delete[] _text;
    _text = new char[_capacity];

    strcpy_s(_text, _capacity, str);
}

size_t myString::length() const {
    return _length;
}

size_t myString::getCapacity() const {
    return _capacity;
}

const char* myString::c_str() const {
    return _text;
}

myString::myString() {
    _text = new char[_capacity];
    _text[0] = '\0';
    _length = 0;
}

myString::myString(const char* str) {
    assignText(str);
}

myString::myString(const myString& other) {
    _capacity = other._capacity;
    assignText(other._text);
}

myString::~myString() {
    delete[] _text;
}

myString& myString::operator=(const myString& other) {
    if (this != &other) {
        _capacity = other._capacity;
        assignText(other._text);
    }
    return *this;
}

char& myString::getChar(size_t idx) {
    assert(idx < _length && "Index out of range!");
    return _text[idx];
}

void myString::reset() {
    _length = 0;
    if (_text) _text[0] = '\0';
}

void myString::expand(size_t cap) {
    if (cap <= _capacity) return;

    char* newArr = new char[cap];

    if (_text) {
        strcpy_s(newArr, cap, _text);
        delete[] _text;
    }

    _text = newArr;
    _capacity = cap;
}

myString& myString::add(const char* str) {
    if (!str) return *this;

    size_t len = strlen(str);
    size_t total = _length + len;

    if (total >= _capacity) {
        expand(total + 1);
    }

    for (size_t i = 0; i < len; i++) {
        _text[_length + i] = str[i];
    }

    _length = total;
    _text[_length] = '\0';

    return *this;
}

int main() {
    myString text("Who");
    text.add(" care");

    cout << "Yazi: " << text.c_str() << endl;
    cout << "Uzunluq: " << text.length()
        << " | Capacity: " << text.getCapacity() << endl;

    text.getChar(0) = 'w';
    cout << "Sonra: " << text.c_str() << endl;

    return 0;
}
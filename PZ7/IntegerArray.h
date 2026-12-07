#pragma once

#include <iostream>
#include <string>

using namespace std;

class bad_range {
private:
    string m_message;

public:
    bad_range(const string& message = "Ошибка: выход за границы контейнера!");
    const char* what() const;
};

class bad_length {
private:
    string m_message;

public:
    bad_length(const string& message = "Ошибка: некорректная длина контейнера!");
    const char* what() const;
};

class IntegerArray {
private:
    int m_length;
    int* m_data;

public:
    IntegerArray();
    IntegerArray(int length);
    IntegerArray(const int* arr, int length);
    IntegerArray(const IntegerArray& other);
    ~IntegerArray();

    IntegerArray& operator=(const IntegerArray& other);
    int& operator[](int index);
    const int& operator[](int index) const;

    void erase();
    void reallocate(int newLength);
    void resize(int newLength);

    void insertBefore(int value, int index);
    void insertAtBeginning(int value);
    void insertAtEnd(int value);
    void remove(int index);

    int find(int value) const;
    int find(int value, int startIndex) const;

    int getLength() const;

    friend ostream& operator<<(ostream& out, const IntegerArray& arr);
};
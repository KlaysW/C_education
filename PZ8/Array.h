#pragma once
#include <iostream>
#include "Exceptions.h"

using namespace std;

template <typename T>
class Array
{
private:
    int m_length;
    T* m_data;

public:
    Array();
    Array(int length);
    Array(const Array& other);
    ~Array();

    Array& operator=(const Array& other);
    T& operator[](int index);
    const T& operator[](int index) const;

    int getLength() const;
    void erase();
    void reallocate(int newLength);
    void resize(int newLength);
    void insertBefore(const T& value, int index);
    void remove(int index);

    void insertAtBeginning(const T& value);
    void insertAtEnd(const T& value);
    int find(const T& value) const;

    friend ostream& operator<<(ostream& out, const Array<T>& arr)
    {
        out << "[";
        for (int i = 0; i < arr.m_length; ++i)
        {
            out << arr.m_data[i];
            if (i + 1 < arr.m_length)
                out << ", ";
        }
        out << "]";
        return out;
    }
};

template <typename T>
Array<T>::Array() : m_length(0), m_data(nullptr) {}

template <typename T>
Array<T>::Array(int length)
{
    if (length < 0)
        throw bad_length("Ошибка: длина не может быть отрицательной.");

    m_length = length;
    m_data = (m_length > 0) ? new T[m_length]{} : nullptr;
}

template <typename T>
Array<T>::Array(const Array& other)
{
    if (other.m_length < 0)
        throw bad_length("Ошибка: некорректная длина при копировании.");

    m_length = other.m_length;
    if (m_length > 0)
    {
        m_data = new T[m_length];
        for (int i = 0; i < m_length; ++i)
            m_data[i] = other.m_data[i];
    }
    else
    {
        m_data = nullptr;
    }
}

template <typename T>
Array<T>::~Array()
{
    delete[] m_data;
}

template <typename T>
Array<T>& Array<T>::operator=(const Array& other)
{
    if (this == &other)
        return *this;
    if (other.m_length < 0)
        throw bad_length("Ошибка: некорректная длина при присваивании.");

    T* newData = (other.m_length > 0) ? new T[other.m_length] : nullptr;
    try
    {
        for (int i = 0; i < other.m_length; ++i)
            newData[i] = other.m_data[i];
    }
    catch (...)
    {
        delete[] newData;
        throw;
    }

    delete[] m_data;
    m_data = newData;
    m_length = other.m_length;
    return *this;
}

template <typename T>
T& Array<T>::operator[](int index)
{
    if (index < 0 || index >= m_length)
        throw bad_range("Ошибка: индекс выходит за пределы массива.");
    return m_data[index];
}

template <typename T>
const T& Array<T>::operator[](int index) const
{
    if (index < 0 || index >= m_length)
        throw bad_range("Ошибка: индекс выходит за пределы массива.");
    return m_data[index];
}

template <typename T>
int Array<T>::getLength() const
{
    return m_length;
}

template <typename T>
void Array<T>::erase()
{
    delete[] m_data;
    m_data = nullptr;
    m_length = 0;
}

template <typename T>
void Array<T>::reallocate(int newLength)
{
    if (newLength < 0)
        throw bad_length("Ошибка: отрицательная длина в reallocate().");

    erase();
    if (newLength > 0)
    {
        m_data = new T[newLength]{};
        m_length = newLength;
    }
}

template <typename T>
void Array<T>::resize(int newLength)
{
    if (newLength < 0)
        throw bad_length("Ошибка: отрицательная длина в resize().");
    if (newLength == m_length)
        return;
    if (newLength == 0)
    {
        erase();
        return;
    }

    T* newData = new T[newLength]{};
    int count = (newLength > m_length) ? m_length : newLength;
    for (int i = 0; i < count; ++i)
        newData[i] = m_data[i];

    delete[] m_data;
    m_data = newData;
    m_length = newLength;
}

template <typename T>
void Array<T>::insertBefore(const T& value, int index)
{
    if (index < 0 || index > m_length)
        throw bad_range("Ошибка: недопустимый индекс для вставки.");

    T* newData = new T[m_length + 1];
    for (int i = 0; i < index; ++i)
        newData[i] = m_data[i];
    newData[index] = value;
    for (int i = index; i < m_length; ++i)
        newData[i + 1] = m_data[i];

    delete[] m_data;
    m_data = newData;
    ++m_length;
}

template <typename T>
void Array<T>::remove(int index)
{
    if (index < 0 || index >= m_length)
        throw bad_range("Ошибка: недопустимый индекс для удаления.");
    if (m_length == 1)
    {
        erase();
        return;
    }

    T* newData = new T[m_length - 1];
    for (int i = 0; i < index; ++i)
        newData[i] = m_data[i];
    for (int i = index + 1; i < m_length; ++i)
        newData[i - 1] = m_data[i];

    delete[] m_data;
    m_data = newData;
    --m_length;
}

template <typename T>
void Array<T>::insertAtBeginning(const T& value)
{
    insertBefore(value, 0);
}

template <typename T>
void Array<T>::insertAtEnd(const T& value)
{
    insertBefore(value, m_length);
}

template <typename T>
int Array<T>::find(const T& value) const
{
    for (int i = 0; i < m_length; ++i)
    {
        if (m_data[i] == value)
            return i;
    }
    return -1;
}
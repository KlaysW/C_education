#include "IntegerArray.h"

bad_range::bad_range(const string& message) : m_message(message) {}

const char* bad_range::what() const {
    return m_message.c_str();
}

bad_length::bad_length(const string& message) : m_message(message) {}

const char* bad_length::what() const {
    return m_message.c_str();
}

IntegerArray::IntegerArray() : m_length(0), m_data(nullptr) {}

IntegerArray::IntegerArray(int length) : m_length(0), m_data(nullptr) {
    if (length < 0)
        throw bad_length("Ошибка создания: длина контейнера не может быть отрицательной!");

    if (length > 0) {
        m_data = new int[length]{};
        m_length = length;
    }
}

IntegerArray::IntegerArray(const int* arr, int length) : m_length(0), m_data(nullptr) {
    if (length < 0 || (length > 0 && arr == nullptr))
        throw bad_length("Ошибка копирования: некорректная длина или пустой указатель!");

    if (length > 0) {
        m_data = new int[length];
        m_length = length;
        for (int i = 0; i < m_length; ++i)
            m_data[i] = arr[i];
    }
}

IntegerArray::IntegerArray(const IntegerArray& other) : m_length(other.m_length), m_data(nullptr) {
    if (m_length > 0) {
        m_data = new int[m_length];
        for (int i = 0; i < m_length; ++i)
            m_data[i] = other.m_data[i];
    }
}

IntegerArray::~IntegerArray() {
    delete[] m_data;
}

IntegerArray& IntegerArray::operator=(const IntegerArray& other) {
    if (&other == this)
        return *this;

    int* newData = (other.m_length > 0) ? new int[other.m_length] : nullptr;
    for (int i = 0; i < other.m_length; ++i)
        newData[i] = other.m_data[i];

    delete[] m_data;
    m_data = newData;
    m_length = other.m_length;

    return *this;
}

int& IntegerArray::operator[](int index) {
    if (index < 0 || index >= m_length)
        throw bad_range("Ошибка доступа: индекс выходит за границы контейнера!");
    return m_data[index];
}

const int& IntegerArray::operator[](int index) const {
    if (index < 0 || index >= m_length)
        throw bad_range("Ошибка доступа (const): индекс выходит за границы контейнера!");
    return m_data[index];
}

void IntegerArray::erase() {
    delete[] m_data;
    m_data = nullptr;
    m_length = 0;
}

void IntegerArray::reallocate(int newLength) {
    if (newLength < 0)
        throw bad_length("Ошибка перевыделения: длина не может быть отрицательной!");

    erase();
    if (newLength > 0) {
        m_data = new int[newLength]{};
        m_length = newLength;
    }
}

void IntegerArray::resize(int newLength) {
    if (newLength < 0)
        throw bad_length("Ошибка изменения размера: длина не может быть отрицательной!");
    if (newLength == m_length)
        return;
    if (newLength == 0) {
        erase();
        return;
    }

    int* data = new int[newLength]{};
    int elementsToCopy = (newLength > m_length) ? m_length : newLength;
    for (int i = 0; i < elementsToCopy; ++i)
        data[i] = m_data[i];

    delete[] m_data;
    m_data = data;
    m_length = newLength;
}

void IntegerArray::insertBefore(int value, int index) {
    if (index < 0 || index > m_length)
        throw bad_range("Ошибка вставки: индекс выходит за границы контейнера!");

    int* data = new int[m_length + 1];
    for (int i = 0; i < index; ++i)
        data[i] = m_data[i];

    data[index] = value;

    for (int i = index; i < m_length; ++i)
        data[i + 1] = m_data[i];

    delete[] m_data;
    m_data = data;
    ++m_length;
}

void IntegerArray::insertAtBeginning(int value) {
    insertBefore(value, 0);
}

void IntegerArray::insertAtEnd(int value) {
    insertBefore(value, m_length);
}

void IntegerArray::remove(int index) {
    if (index < 0 || index >= m_length)
        throw bad_range("Ошибка удаления: индекс выходит за границы контейнера!");

    if (m_length == 1) {
        erase();
        return;
    }

    int* data = new int[m_length - 1];
    for (int i = 0; i < index; ++i)
        data[i] = m_data[i];
    for (int i = index + 1; i < m_length; ++i)
        data[i - 1] = m_data[i];

    delete[] m_data;
    m_data = data;
    --m_length;
}

int IntegerArray::find(int value) const {
    return find(value, 0);
}

int IntegerArray::find(int value, int startIndex) const {
    if (startIndex < 0)
        throw bad_range("Ошибка поиска: начальный индекс не может быть отрицательным!");

    for (int i = startIndex; i < m_length; ++i) {
        if (m_data[i] == value)
            return i;
    }
    return -1;
}

int IntegerArray::getLength() const {
    return m_length;
}

ostream& operator<<(ostream& out, const IntegerArray& arr) {
    out << "[";
    for (int i = 0; i < arr.m_length; ++i) {
        out << arr.m_data[i];
        if (i < arr.m_length - 1)
            out << ", ";
    }
    out << "]";
    return out;
}
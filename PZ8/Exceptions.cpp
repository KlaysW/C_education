#include "Exceptions.h"

bad_range::bad_range(const char* message) : m_message(message) {}

const char* bad_range::what() const
{
    return m_message;
}

bad_length::bad_length(const char* message) : m_message(message) {}

const char* bad_length::what() const
{
    return m_message;
}
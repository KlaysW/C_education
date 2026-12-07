#pragma once

class bad_range
{
private:
    const char* m_message;

public:
    bad_range(const char* message = "Ошибка: выход за границы контейнера");
    const char* what() const;
};

class bad_length
{
private:
    const char* m_message;

public:
    bad_length(const char* message = "Ошибка: некорректная длина контейнера");
    const char* what() const;
};
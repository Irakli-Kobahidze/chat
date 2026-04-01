#pragma once
#include "sha1.h"
#include <cstring>

#define TABLE_SIZE 127          // простое число
#define LOGINLENGTH 10
#define C1 1                    // коэффициенты квадратичного пробирования
#define C2 1

// Одна запись хеш-таблицы
struct Entry {
    char login[LOGINLENGTH] = "";
    uint* hash = nullptr;
    bool used = false;
    bool deleted = false;
};

class Chat {
public:
    Chat() = default;
    ~Chat();

    void reg(char _login[LOGINLENGTH], char _pass[], int pass_len);
    bool login(char _login[LOGINLENGTH], char _pass[], int pass_len);

private:
    Entry table[TABLE_SIZE] = {};

    // хеш-функция методом умножения
    unsigned int hashKey(const char* key);
    // квадратичное пробирование
    int probe(unsigned int base, int i);
    // поиск ячейки по логину
    Entry* find(const char* login);
};
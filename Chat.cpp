#define _CRT_SECURE_NO_WARNINGS
#include "chat.h"
#include <cmath>
    
// Константа для метода умножения: (√5 - 1) / 2
static const double A = 0.6180339887;

Chat::~Chat() {
    for (auto& e : table)
        if (e.used && !e.deleted && e.hash)
            delete[] e.hash;
}

// Преобразование строки в число для хеширования
unsigned int Chat::hashKey(const char* key) {
    unsigned int k = 0;
    while (*key) k = k * 31 + *key++;

    // Метод умножения: h(k) = floor(m * frac(k * A))
    double frac = k * A - (unsigned long long)(k * A);
    return (unsigned int)(TABLE_SIZE * frac);
}

int Chat::probe(unsigned int base, int i) {
    return (base + C1 * i + C2 * i * i) % TABLE_SIZE;
}

Entry* Chat::find(const char* login) {
    unsigned int base = hashKey(login);

    for (int i = 0; i < TABLE_SIZE; ++i) {
        int idx = probe(base, i);
        Entry& e = table[idx];

        if (!e.used) return nullptr;          // ключа точно нет
        if (e.deleted) continue;              // пропускаем удалённые
        if (strcmp(e.login, login) == 0) return &e;
    }
    return nullptr;
}

void Chat::reg(char _login[LOGINLENGTH], char _pass[], int pass_len) {
    uint* h = sha1(_pass, pass_len);
    if (!h) return;

    unsigned int base = hashKey(_login);

    for (int i = 0; i < TABLE_SIZE; ++i) {
        int idx = probe(base, i);
        Entry& e = table[idx];

        // Обновление существующего пользователя
        if (e.used && !e.deleted && strcmp(e.login, _login) == 0) {
            memcpy(e.hash, h, SHA1HASHLENGTHBYTES);
            delete[] h;
            return;
        }

        // Вставка в свободную ячейку
        if (!e.used || e.deleted) {
            if (e.hash) delete[] e.hash;

            strncpy(e.login, _login, LOGINLENGTH - 1);
            e.login[LOGINLENGTH - 1] = '\0';
            e.hash = new uint[SHA1HASHLENGTHUINTS];
            memcpy(e.hash, h, SHA1HASHLENGTHBYTES);
            e.used = true;
            e.deleted = false;

            delete[] h;
            return;
        }
    }
    delete[] h; // таблица переполнена (маловероятно)
}

bool Chat::login(char _login[LOGINLENGTH], char _pass[], int pass_len) {
    Entry* e = find(_login);
    if (!e) return false;

    uint* h = sha1(_pass, pass_len);
    if (!h) return false;

    bool ok = (memcmp(e->hash, h, SHA1HASHLENGTHBYTES) == 0);
    delete[] h;
    return ok;
}
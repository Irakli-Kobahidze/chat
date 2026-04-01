#include "chat.h"
#include <iostream>
#include <cstring>

int main() {
    setlocale(LC_ALL, "Russian");
    Chat c;
    int choice;

    while (true) {
        std::cout << "\n=== ЧАТ ===\n";
        std::cout << "1. Регистрация\n";
        std::cout << "2. Вход\n";
        std::cout << "3. Выход\n";
        std::cout << "Выбор: ";
        std::cin >> choice;

        if (choice == 3) break;

        char login[LOGINLENGTH];
        char pass[100];

        std::cout << "Логин: ";
        std::cin >> login;
        std::cout << "Пароль: ";
        std::cin >> pass;

        if (choice == 1) {
            c.reg(login, pass, strlen(pass));
            std::cout << "✓ Зарегистрирован\n";
        }
        else if (choice == 2) {
            if (c.login(login, pass, strlen(pass)))
                std::cout << "✓ Вход успешен!\n";
            else
                std::cout << "✗ Неверный логин или пароль\n";
        }
    }

    return 0;
}
#include <iostream>
#include <string>
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, "ru_RU.UTF-8");
    // Строка для хранения ввода
    std::string input;

    // Вводим строку с использованием std::cin
    std::getline(std::cin, input);

    // Определяем размер буфера для строки std::wstring
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, input.c_str(), (int)input.size(), NULL, 0);

    // Создаем std::wstring и переводим из UTF-8
    std::wstring name(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, input.c_str(), (int)input.size(), &name[0], size_needed);

    // Выводим результат
    std::wcout << L"Введенная строка в wstring: " << name << std::endl;

    return 0;
}

#include "stdafx.h"
namespace lab9 {
    struct Agent {
        int length;
        int weight;
        int* chromosome;

        // Конструкторы
        Agent();
        Agent(int len, int randParm);

        // Конструктор копирования
        Agent(const Agent& other);

        // Оператор присваивания
        Agent& operator=(const Agent& other);

        // Метод вычисления веса
        int getWeight(const std::vector<std::vector<int>>& matrix);

        // Метод для печати хромосомы
        void print() const;

        // Деструктор
        ~Agent();
    };

    // Функция для мутации
    int* mutation(int xr[8], int perc);

    // Функция для создания потомка
    int* createChild(int xrP[8], int xrM[8], int bord);
}
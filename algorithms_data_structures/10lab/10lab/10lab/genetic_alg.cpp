#include"stdafx.h"
namespace lab9 {
    struct Agent {
        int length;
        int weight = 0;
        int* chromosome;

        // Конструктор базовый
        Agent() {
            length = 0;
            chromosome = nullptr;
        }

        // Конструктор
        Agent(int len, int randParm) : length(len) {
            chromosome = new int[length];

            srand(static_cast<unsigned int>(time(0) + randParm));

            std::unordered_set<int> seen;
            for (int i = 0; i < length; i++) {
                int gene = rand() % length;
                while (seen.find(gene) != seen.end()) {
                    gene = rand() % length;
                }
                chromosome[i] = gene;
                seen.insert(gene);
            }
        }

        // Конструктор копирования
        Agent(const Agent& other) : length(other.length) {
            chromosome = new int[length];
            for (int i = 0; i < length; ++i) {
                chromosome[i] = other.chromosome[i];
            }
            weight = other.weight;
        }

        // Оператор присваивания
        Agent& operator=(const Agent& other) {
            if (this == &other) {
                return *this; // предотвращаем самоприсваивание
            }

            delete[] chromosome; // освобождаем старую память

            length = other.length;
            chromosome = new int[length];
            for (int i = 0; i < length; ++i) {
                chromosome[i] = other.chromosome[i];
            }
            weight = other.weight;

            return *this;
        }

        int getWeight(const std::vector<std::vector<int>>& matrix) {
            int sum = 0;
            int prev = chromosome[0], next = chromosome[1];
            for (int i = 1; i < length; ++i) {
                if (i != 1) prev = next;
                next = chromosome[i];
                sum += matrix[prev][next];
            }
            sum += matrix[next][chromosome[0]];
            return sum;
        }


        ~Agent() {
            delete[] chromosome;
        }

        void print() const {
            for (int i = 0; i < length; ++i) {
                std::cout << chromosome[i] << " ";
            }
            std::cout << std::endl;
        }
    };

    int* mutation(int xr[8], int perc) {
        static int xrResult[8];

        for (int i = 0; i < 8; ++i) {
            xrResult[i] = xr[i];
        }

        srand(static_cast<unsigned int>(time(0)));
        int randomChance = rand() % 100;

        if (randomChance < perc) {
            int index1 = rand() % 8;
            int index2 = rand() % 8;

            while (index1 == index2) {
                index2 = rand() % 8;
            }

            int temp = xrResult[index1];
            xrResult[index1] = xrResult[index2];
            xrResult[index2] = temp;
        }

        return xrResult;
    }

    int* createChild(int xrP[8], int xrM[8], int bord) {
        static int xrResult[8];
        std::unordered_set<int> seen;

        for (int i = 0; i < bord; ++i) {
            xrResult[i] = xrP[i];
            seen.insert(xrResult[i]);
        }

        for (int i = bord; i < 8; ++i) {
            int val = xrM[i];

            if (seen.find(val) != seen.end()) {
                int j = 0;
                while (seen.find(xrM[j]) != seen.end() && j < 8) {
                    j++;
                }
                val = xrM[j];
            }

            xrResult[i] = val;
            seen.insert(xrResult[i]);
        }

        return xrResult;
    }
}
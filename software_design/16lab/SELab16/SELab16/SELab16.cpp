#include <iostream>
#include "FST.h"

using namespace std;

// Функция для выполнения и вывода промежуточных шагов автомата
void executeAndPrint(FST::FST& fst) {
    cout << "Проверяем цепочку: " << fst.string << endl;
    if (FST::execute(fst)) {
        cout << "Цепочка распознана." << endl;
    }
    else {
        cout << "Цепочка не распознана." << endl;
    }
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "rus");
    // Определение автомата для регулярного выражения abc*((d|e)b)+c*fb
    /*    
    return; calc; + end; → abcdbcfb
    return; print; + end; → abcdbcfb
    return;calc;+end; → abebcfb
    return; calc; + end; → abcebcfb
    return; print; + end; → abcdbcccfb
    return; print; + end; → abcdbcfb
    return; calc; + end; → abebcccfb
    */
    // Переходы для состояния 9 (конечное состояние)
    FST::NODE nodes[] = {
        FST::NODE(1, FST::RELATION('a', 1)),  // Состояние 0 (ожидание 'r' или пробелы)
        FST::NODE(1, FST::RELATION('b', 2)),  // Состояние 1 (ожидание ';' или пробелы)
        FST::NODE(3, FST::RELATION('c', 3), FST::RELATION('d', 4), FST::RELATION('e', 5)),  // Состояние 2 (ожидание 'c', 'p', или пробелы)
        FST::NODE(3, FST::RELATION('c', 3), FST::RELATION('d', 4), FST::RELATION('e', 5)),  // Состояние 3 (ожидание ';' после 'c')
        FST::NODE(1, FST::RELATION('b', 6)),  // Состояние 4 (ожидание '+' или пробелы)
        FST::NODE(1, FST::RELATION('b', 6)),  // Состояние 5 (ожидание ';' после 'p')
        FST::NODE(4, FST::RELATION('c', 7), FST::RELATION('d', 4), FST::RELATION('e', 5), FST::RELATION('f', 8)), // Состояние 6 (пропускаем для симметрии)
        FST::NODE(2, FST::RELATION('c', 7), FST::RELATION('f', 8)),  // Состояние 7 (ожидание 'e' или пробелы)
        FST::NODE(1, FST::RELATION('b', 9)),  // Состояние 8 (ожидание ';' или пробелы)
        FST::NODE()  // Конечное состояние 9
    };

    FST::FST fst1("abdbfb", 10, nodes);
    executeAndPrint(fst1);

    FST::FST fst2("abebfb", 10, nodes);
    executeAndPrint(fst2);

    FST::FST fst3("abccebcfb", 10, nodes);
    executeAndPrint(fst3);

    FST::FST fst4("abdbdbebcfb", 10, nodes);
    executeAndPrint(fst4);

    FST::FST fst5("abebccfb", 10, nodes);
    executeAndPrint(fst5);

    FST::FST fst6("abdbcccfb", 10, nodes);
    executeAndPrint(fst6);

    FST::FST fst7("abebdbebdbdbebcfb", 10, nodes);
    executeAndPrint(fst7);
            
    return 0;
}

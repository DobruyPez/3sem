#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdint>

//Устанавливает выравнивание на 1 байт, убирая дополнительные байты выравнивания.
#pragma pack(push, 1) // Упаковать структуру без выравнивания
struct MetaData {
    char type[10];     // Тип данных
    uint32_t size;     // Размер данных в байтах
    char data[20];     // Сериализованные данные
};
//Возвращает настройки выравнивания к значениям, которые были до вызова push.
#pragma pack(pop)

int main() {
    setlocale(LC_ALL, "ru");

    // Исходные данные
    char hello1[]{ 'h', 'e', 'l', 'l', 'o' }; // Пример массива символов har (1 байт)
    bool bool1 = true;                        // Булевый литерал (1 байт)

    // Открытие файла для записи
    std::ofstream outFile("serialized_data.bin", std::ios::binary);
    if (!outFile) {
        std::cerr << "Ошибка открытия файла для записи.\n";
        return 1;
    }

    // Сериализация wchar_t
    MetaData wcharMeta;
    strcpy_s(wcharMeta.type, "char_arr");
    wcharMeta.size = sizeof(hello1);
    std::memcpy(wcharMeta.data, &hello1, sizeof(hello1));
    outFile.write(reinterpret_cast<char*>(&wcharMeta), sizeof(wcharMeta));

    // Сериализация int32_t
    MetaData intMeta;
    strcpy_s(intMeta.type, "bool");
    intMeta.size = sizeof(bool1);
    std::memcpy(intMeta.data, &bool1, sizeof(bool1));
    outFile.write(reinterpret_cast<char*>(&intMeta), sizeof(intMeta));

    outFile.close();
    std::cout << "Сериализация завершена. Данные сохранены в serialized_data.bin\n";
    return 0;
}

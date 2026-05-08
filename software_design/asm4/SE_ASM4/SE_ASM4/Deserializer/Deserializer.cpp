#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <cstring>

#pragma pack(push, 1)
struct MetaData {
    char type[10];
    uint32_t size;
    char data[20];
};
#pragma pack(pop)

int main() {
    setlocale(LC_ALL, "ru");

    // Открытие файла для чтения
    std::ifstream inFile("D:\\laby\\3_sem\\software_design\\asm4\\SE_ASM4\\SE_ASM4\\Serializer\\serialized_data.bin", std::ios::binary);
    if (!inFile) {
        std::cerr << "Ошибка открытия файла для чтения.\n";
        return 1;
    }

    // Открытие файла для записи ассемблерного кода
    std::ofstream asmFile("deserialized_data.asm");
    if (!asmFile) {
        std::cerr << "Ошибка открытия файла для записи ассемблерного кода.\n";
        return 1;
    }

    asmFile << ".586\n"; 
    asmFile << ".model flat,stdcall\n"; 
    asmFile << "includelib kernel32.lib\n\n"; 
    asmFile << "ExitProcess PROTO : DWORD\n"; 
    asmFile << "MessageBoxA PROTO : DWORD, : DWORD, : DWORD, : DWORD\n\n"; 
    asmFile << ".stack 4096\n"; 
    asmFile << ".const\n"; 
    asmFile << ".data\n\n";  // Начало секции данных 
    asmFile << "MB_OK	EQU 0 \n\n"; 
    asmFile << "STR1	DB \"Дрозд Станислав Викторович 2 курс 9 группа\", 0\n"; 
    asmFile << "HW		DD ? \n\n\n"; 

    MetaData meta; 
    while (inFile.read(reinterpret_cast<char*>(&meta), sizeof(meta))) {
        asmFile << "; Тип данных: " << meta.type << "\n";
        if (strcmp(meta.type, "char_arr") == 0) {
            char arrMem;
            asmFile << "chaArr BYTE ";
            for (char ch : meta.data) {
                if (ch != 'М') {
                    arrMem = ch; // Простое присваивание вместо std::memcpy
                    asmFile << std::hex << static_cast<int>(arrMem) << "h, ";
                }
            }
            asmFile << "\n";
        }
        else if (strcmp(meta.type, "bool") == 0) {
            bool boolean;
            std::memcpy(&boolean, meta.data, sizeof(bool));
            asmFile << "bool BYTE " << boolean << "\n";
        }
    } // Конец секции данных

    asmFile << ".code\n"; 
    asmFile << ".main PROC\n\n"; 
    asmFile << "    ; Загрузка и проверка значений\n"; 
    asmFile << "    mov ax, chaArr\n"; 
    asmFile << "    mov ebx, bool\n"; 
    asmFile << "    ; Здесь можно добавить дополнительный функционал\n\n\n\n"; 
    asmFile << "	push 0\n"; 
    asmFile << "	CALL ExitProcess \n\n"; 
    asmFile << "main ENDP\n"; 
    asmFile << "end main  \n"; 


    asmFile.close();
    inFile.close();
    std::cout << "Десериализация завершена. Ассемблерный код сохранён в deserialized_data.asm\n";
    return 0;
}

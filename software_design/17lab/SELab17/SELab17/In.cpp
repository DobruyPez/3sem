#include "stdafx.h"
using namespace std;

namespace In
{
    int removeExtraSpaces(std::string& input)// Удаляем лишние пробелы из текущей строки.
    {
        int lol = 0;
        bool insideQuotes = false; // Переменная для отслеживания, находимся ли мы внутри кавычек.

        for (size_t i = 0; i < input.length(); ++i)
        {
            if (input[i] == '\'')
            {
                insideQuotes = !insideQuotes;
            }
            if (!insideQuotes && input[i] == ' ')
            {
                if (i == 0 || i == input.length() - 1)
                {
                    input.erase(i, 1); // Удаляем пробел, если он в начале или в конце строки.
                    lol++;
                }
                size_t spacesToRemove = 0; // Счётчик последовательных пробелов.
                while (i + spacesToRemove < input.length() && input[i + spacesToRemove] == ' ')
                {
                    ++spacesToRemove; // Подсчет количества последовательных пробелов после текущего символа.
                    if (i + 1 < input.length() && input[i + spacesToRemove] == ' ') // Если следующий символ после текущего тоже пробел.
                    {
                        lol++; // Увеличиваем счётчик при обнаружении дополнительного пробела.
                    }
                }
                if (spacesToRemove > 1)
                {
                    input.erase(i + 1, spacesToRemove - 1); // Удаляем все лишние пробелы, кроме одного.
                }
            }
        }
        return lol;
    }

    void removeSpacesAroundOperators(std::string& input)// Удаляем пробелы вокруг операторов из текущей строки.
    {
        const std::string operators = ";,}{()=+-/*";

        for (size_t i = 0; i < input.length(); ++i)
        {
            if (operators.find(input[i]) != std::string::npos) // Если текущий символ является оператором.
            {
                // Удаляем пробелы перед символом
                while (i > 0 && std::isspace(input[i - 1]))
                {
                    input.erase(i - 1, 1); // Удаляем пробел перед оператором.
                    --i;
                }

                // Удаляем пробелы после символа
                while (i + 1 < input.length() && std::isspace(input[i + 1]))
                {
                    input.erase(i + 1, 1); // Удаляем пробел после оператора.
                }
            }
        }
    }

    IN getin(wchar_t infile[]) // Функция для чтения данных из файла и их обработки.
    {
        ifstream fin;
        char* outFile = new char[wcslen(infile) + 1]; // Создаем буфер для имени файла в формате char.
        wcstombs_s(NULL, outFile, wcslen(infile) + 1, infile, wcslen(infile) + 1); // Преобразуем имя файла из wchar_t в char.
        fin.open(infile);
        if (fin.bad()) // Проверяем, не произошло ли ошибки при открытии файла.
        {
            throw ERROR_THROW(116);
        }
        if (!fin.is_open())
        {
            throw ERROR_THROW(110);
        }

        IN resultIn; // Создаем структуру для хранения данных из файла.
        resultIn.size = 0; //начальный размер текста.
        resultIn.lines = 0; //количество строк.
        int position = 0;
        int ch; // Переменная для хранения текущего символа.
        std::string currentLine; // Строка для накопления символов.
        std::string buffer; // Буфер для считывания строк из файла.

        while (std::getline(fin, buffer)) // Считываем строку из файла.
        {
            resultIn.lines++;
            for (int i = 0; i < buffer.length(); i++)
            {
                ch = buffer[i]; // Получаем текущий символ.

                if (ch == fin.eof())
                {
                    break;
                }
                switch (resultIn.code[(unsigned char)ch])
                {
                case IN::F: // Если символ является буквой, цифрой или знаком подчеркивания, то это идентификатор.
                {
                    resultIn.text.push_back(currentLine); // Добавляем текущую строку в результат.
                    throw ERROR_THROW_IN(111, resultIn.lines, ++position, buffer, resultIn.text); // Выбрасываем исключение при ошибке.
                    break;
                }
                case IN::I:
                {
                    resultIn.ignor++;
                    position++;
                    break;
                }
                case IN::T: // Если символ является текстовым символом.
                {
                    currentLine += ch; // Добавляем символ к текущей строке.
                    position++;
                    resultIn.size++;
                    break;
                }
                default:
                {
                    currentLine += resultIn.code[(unsigned char)ch]; // Добавляем специальный символ.
                    resultIn.size++;
                    position++;
                    break;
                }
                }
            }

            if (!currentLine.empty())
            {
                resultIn.size++;
                position++;
                position = 0; // Сбрасываем позицию после окончания строки.
                currentLine += resultIn.code[IN_CODE_ENDL]; // Добавляем символ конца строки.
                int pobeda = removeExtraSpaces(currentLine); // Удаляем лишние пробелы в строке.
                removeSpacesAroundOperators(currentLine); // Удаляем пробелы вокруг операторов.
                resultIn.text.push_back(currentLine); // Добавляем текущую строку в результат.
                currentLine.clear(); // Очищаем строку для следующей итерации.

                resultIn.ignor += pobeda;
            }
        }

        fin.close();

        return resultIn;
    }
}
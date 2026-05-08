#pragma once
#define ID_MAXSIZE 5
#define TI_MAXSIZE 4096
#define TI_INT_DEFAULT 0
#define TI_STR_DEFAULT ""
#define TI_NULLIDX 0xffffffff
#define TI_STR_MAXSIZE 255
namespace IT
{
    enum IDDATATYPE { INT = 1, STR = 2 }; // Ïåðå÷èñëåíèå äëÿ òèïîâ äàííûõ: INT (öåëîå ÷èñëî) è STR (ñòðîêà)
    enum IDTYPE { V = 1, F = 2, P = 3, L = 4 }; // Ïåðå÷èñëåíèå äëÿ òèïîâ èäåíòèôèêàòîðîâ: V (ïåðåìåííàÿ), F (ôóíêöèÿ), P (ïàðàìåòð), L (ëîêàëüíàÿ ïåðåìåííàÿ)

    struct Entry // Ñòðóêòóðà äëÿ ïðåäñòàâëåíèÿ çàïèñè â òàáëèöå èäåíòèôèêàòîðîâ
    {
        int idxfirstLE; // Èíäåêñ ïåðâîé çàïèñè â òàáëèöå ëåêñåì, ñâÿçàííîé ñ ýòèì èäåíòèôèêàòîðîì
        std::string id; // Èäåíòèôèêàòîð (îãðàíè÷åííûé ïî ðàçìåðó)
        std::string fun; // Íàçâàíèå ôóíêöèè, ê êîòîðîé îòíîñèòñÿ èäåíòèôèêàòîð (îãðàíè÷åííîå ïî ðàçìåðó)
        IDDATATYPE iddatatype; // Òèï äàííûõ èäåíòèôèêàòîðà (INT èëè STR)
        IDTYPE idtype; // Òèï èäåíòèôèêàòîðà (ïåðåìåííàÿ, ôóíêöèÿ, ïàðàìåòð, ëîêàëüíàÿ ïåðåìåííàÿ)
        std::string functionname; // Íàçâàíèå ôóíêöèè (îãðàíè÷åííîå ïî ðàçìåðó)
        char operation[256]; // Îïåðàöèÿ (íàïðèìåð, "+", "-" äëÿ ïàðàìåòðîâ ôóíêöèé)
        struct
        {
            int vint;
            std::string vstr;
            int len;

            void setInteger(int value) {
                vint = value;
            }

            void setString(std::string value) {
                vstr = value;
                len = value.length();
            }
        }value;
    };

    struct IdTable
    {
        int maxsize; // Ìàêñèìàëüíûé ðàçìåð òàáëèöû
        int size; // Òåêóùèé ðàçìåð òàáëèöû
        Entry* table; // Ìàññèâ çàïèñåé òàáëèöû èäåíòèôèêàòîðîâ
    };

    IdTable Create(int size); // Ñîçäàòü òàáëèöó èäåíòèôèêàòîðîâ
    void Add(IdTable& idtable, Entry entry); // Äîáàâèòü çàïèñü â òàáëèöó èäåíòèôèêàòîðîâ
    Entry GetEntry(IdTable& idtable, int n); // Ïîëó÷èòü çàïèñü èç òàáëèöû èäåíòèôèêàòîðîâ ïî èíäåêñó
    int IsId(IdTable& idtable, std::string word, std::string functionName, std::string function); // Ïðîâåðèòü, ÿâëÿåòñÿ ëè èäåíòèôèêàòîð ÷àñòüþ òàáëèöû
    void Delete(IdTable& idtable); // Óäàëèòü òàáëèöó èäåíòèôèêàòîðîâ
    int findLexInteger(IdTable& idtable, int word);
    int findLexStr(IdTable& idtable, std::string word);
};
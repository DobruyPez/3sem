#include <iostream>
#include <unordered_map>
#include <queue>
#include <string>
#include <vector>
#include <iomanip>
#include <windows.h>
#include <locale>

struct HuffmanNode {
    wchar_t ch;
    int freq;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(wchar_t ch, int freq, HuffmanNode* left = nullptr, HuffmanNode* right = nullptr)
        : ch(ch), freq(freq), left(left), right(right) {}
};

struct Compare {
    bool operator()(HuffmanNode* l, HuffmanNode* r) {
        return l->freq > r->freq;
    }
};

void getHuffmanCodes(HuffmanNode* root, const std::wstring& str, std::unordered_map<wchar_t, std::wstring>& huffmanCodes) {
    if (!root)
        return;

    if (!root->left && !root->right) {
        huffmanCodes[root->ch] = str;
    }

    getHuffmanCodes(root->left, str + L"0", huffmanCodes);
    getHuffmanCodes(root->right, str + L"1", huffmanCodes);
}

HuffmanNode* buildHuffmanTree(const std::wstring& text, std::unordered_map<wchar_t, std::wstring>& huffmanCodes) {
    std::unordered_map<wchar_t, int> freq;

    for (wchar_t ch : text) {
        freq[ch]++;
    }

    std::priority_queue<HuffmanNode*, std::vector<HuffmanNode*>, Compare> pq;

    for (auto pair : freq) {
        pq.push(new HuffmanNode(pair.first, pair.second));
    }

    while (pq.size() > 1) {
        HuffmanNode* left = pq.top();
        pq.pop();
        HuffmanNode* right = pq.top();
        pq.pop();

        int sum = left->freq + right->freq;
        pq.push(new HuffmanNode(L'\0', sum, left, right));
    }

    HuffmanNode* root = pq.top();
    getHuffmanCodes(root, L"", huffmanCodes);
    return root;
}

void printFrequencyTable(const std::unordered_map<wchar_t, int>& freq, int totalChars) {
    std::wcout << L"\nТаблица встречаемости символов:\n";
    for (const auto& pair : freq) {
        double percentage = (double)pair.second / totalChars * 100;
        std::wcout << L"'" << pair.first << L"' : " << pair.second << L" раз(а) ("
            << std::fixed << std::setprecision(2) << percentage << L"%)\n";
    }
}

std::wstring encodeMessage(const std::wstring& text, const std::unordered_map<wchar_t, std::wstring>& huffmanCodes) {
    std::wstring encodedString;
    for (wchar_t ch : text) {
        encodedString += huffmanCodes.at(ch);
    }
    return encodedString;
}

std::wstring encodeMessageWithSpaces(const std::wstring& text, const std::unordered_map<wchar_t, std::wstring>& huffmanCodes) {
    std::wstring encodedString;
    for (wchar_t ch : text) {
        encodedString += huffmanCodes.at(ch);
        encodedString += L' ';
    }
    return encodedString;
}

std::wstring decodeMessage(const std::wstring& encodedString, HuffmanNode* root) {
    std::wstring decodedString;
    HuffmanNode* currentNode = root;

    for (wchar_t bit : encodedString) {
        if (bit == L'0') {
            currentNode = currentNode->left;
        }
        else {
            currentNode = currentNode->right;
        }

        if (!currentNode->left && !currentNode->right) {
            decodedString += currentNode->ch;
            currentNode = root;
        }
    }

    return decodedString;
}

void printTree(HuffmanNode* root, const std::wstring& prefix = L"", bool isLeft = true) {
    if (root != nullptr) {
        std::wcout << prefix;
        std::wcout << (isLeft ? L"│   " : L"    ") << L"(" << root->freq << L")\n";

        std::wcout << prefix;
        std::wcout << (isLeft ? L"├──" : L"└──");
        if (root->ch != L'\0') {
            std::wcout << L"'" << root->ch << L"'\n";
        }
        else {
            std::wcout << L"*\n";
        }

        printTree(root->left, prefix + (isLeft ? L"│   " : L"    "), true);
        printTree(root->right, prefix + (isLeft ? L"│   " : L"    "), false);
    }
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    std::locale::global(std::locale("rus"));

    std::wstring text;
    std::wcout << L"Введите строку: ";
    std::getline(std::wcin, text);

    std::unordered_map<wchar_t, int> freq;
    for (wchar_t ch : text) {
        freq[ch]++;
    }

    std::unordered_map<wchar_t, std::wstring> huffmanCodes;
    HuffmanNode* root = buildHuffmanTree(text, huffmanCodes);

    printFrequencyTable(freq, text.length());

    std::wcout << L"\nТаблица соответствия символов и кодовых последовательностей (коды Хаффмана):\n";
    for (const auto& pair : huffmanCodes) {
        std::wcout << L"'" << pair.first << L"' : " << pair.second << L"\n";
    }

    std::wstring encodedMessage = encodeMessage(text, huffmanCodes);
    std::wstring encodedMessageWithSpaces = encodeMessageWithSpaces(text, huffmanCodes);
    std::wcout << L"\nЗакодированное сообщение:\n" << encodedMessage << L"\n";
    std::wcout << L"\nЗакодированное сообщение с пробелами между символами для удобства:\n" << encodedMessageWithSpaces << L"\n";

    // Декодирование сообщения
    std::wstring decodedMessage = decodeMessage(encodedMessage, root);
    std::wcout << L"\nДекодированное сообщение:\n" << decodedMessage << L"\n";

    // Вывод графа дерева
    std::wcout << L"\nГраф дерева Хаффмана:\n";
    printTree(root);

    return 0;
}

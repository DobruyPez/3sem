#include <iostream>
#include <cstring>
#include <iomanip>
#include <locale>
#include <string> 
#include <vector> 
#include <windows.h> 
#include <chrono>
const int MAXN = 1000;


struct Product {
    std::wstring name;
    int weight;
    int price;

    Product() : name(L""), weight(0), price(0) {}

    Product(const std::wstring& itemName, int itemWeight, int itemPrice)
        : name(itemName), weight(itemWeight), price(itemPrice) {}

    void display() const {
        std::wcout << L"Название: " << name << L"\nВес: " << weight << L"\nЦена: " << price << '\n';
    }
};

Product* findByPrice(Product* items, int size, int targetPrice) {
    for (int i = 0; i < size; ++i) {
        if (items[i].price == targetPrice) {
            return &items[i];
        }
    }
    return nullptr;
}

struct Backpack {
    int maxWeight;
    int productsNum;
    int** prices;
    std::wstring** products;
    int** weights;

    Backpack(int maxW, int num) : maxWeight(maxW), productsNum(num) {
        prices = new int* [productsNum];
        products = new std::wstring * [productsNum];
        weights = new int* [productsNum];

        for (int i = 0; i < productsNum; ++i) {
            prices[i] = new int[maxWeight + 1] {};  // +1 для нулевого веса
            weights[i] = new int[maxWeight + 1] {};
            products[i] = new std::wstring[maxWeight + 1];
            for (int j = 0; j <= maxWeight; ++j) {  // <= maxWeight
                products[i][j] = L"NULL";
            }
        }
    }

    ~Backpack() {
        for (int i = 0; i < productsNum; ++i) {
            delete[] prices[i];
            delete[] products[i];
            delete[] weights[i];
        }
        delete[] prices;
        delete[] products;
        delete[] weights;
    }

    void displayPrices() const {
        std::cout << "Матрица цен:\n";
        for (int i = 0; i < productsNum; ++i) {
            for (int j = 1; j <= maxWeight; ++j) {  
                std::cout << prices[i][j] << std::setw(9) << " ";
            }
            std::cout << std::endl;
        }
    }

    void displayProducts() const {
        std::wcout << L"Матрица продуктов:\n";
        for (int i = 0; i < productsNum; ++i) {
            for (int j = 1; j <= maxWeight; ++j) {  
                std::wcout << products[i][j] << std::setw(15) << L" ";
            }
            std::wcout << std::endl;
        }
    }

    void displayMaxNumProducts() const {
        int maxPrice = 0;
        std::wstring maxProducts = L"";

        for (int j = 0; j <= maxWeight; ++j) {
            if (prices[productsNum - 1][j] > maxPrice) {
                maxPrice = prices[productsNum - 1][j];
                maxProducts = products[productsNum - 1][j];
            }
        }

        std::wcout << L"Максимальная стоимость: " << maxPrice << L"\nПродукты: " << maxProducts << std::endl;
    }
};

int main() {
    SetConsoleCP(1251); 
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "ru_RU.UTF-8");

    int numProducts;
    std::wcout << L"Введите количество продуктов: ";
    //std::wcin >> numProducts;
    while (!(std::wcin >> numProducts) || numProducts < 0 || numProducts >= MAXN) {
        std::wcin.clear();
        std::wcin.ignore(32767, L'\n');
        std::wcout << L"Введите корректное число для количества продуктов: ";
    }

    std::vector<Product> items;
    for (int i = 0; i < numProducts; ++i) {
        std::string input;
        //std::wstring name;
        int weight, price;

        std::wcout << L"Введите название продукта " << i + 1 << L": ";
        std::wcin.ignore(32767, L'\n');

        std::getline(std::cin, input);

        int size_needed = MultiByteToWideChar(CP_UTF8, 0, input.c_str(), (int)input.size(), NULL, 0);

        std::wstring name(size_needed, 0);
        MultiByteToWideChar(CP_UTF8, 0, input.c_str(), (int)input.size(), &name[0], size_needed);

        std::wcout << L"Введите вес продукта " << i + 1 << L": ";
        while (!(std::wcin >> weight) || weight < 0 || weight >= MAXN) {
            std::wcin.clear(); 
            std::wcin.ignore(32767, L'\n'); 
            std::wcout << L"Введите корректное число для веса: ";
        }

        std::wcout << L"Введите цену продукта " << i + 1 << L": ";
        while (!(std::wcin >> price) || price < 0 /*|| price >= MAXN*/) {
            std::wcin.clear(); 
            std::wcin.ignore(32767, L'\n'); 
            std::wcout << L"Введите корректное число для цены: ";
        }

        items.emplace_back(name, weight, price);
    }

    int maxWeight;
    std::wcout << L"Введите максимальный вес рюкзака: ";
    while (!(std::wcin >> maxWeight)) {
        std::wcin.clear();
        std::wcin.ignore(32767, L'\n');
        std::wcout << L"Введите корректное число для вес рюкзака: ";
    }
   /* Product items[] = {
        Product(L"Гитара", 1, 1500),
        Product(L"Патифон", 1, 1000),
        Product(L"Магнитофон", 4, 3000),
        Product(L"Ноутбук", 2, 2000)
    };
    int numProducts = sizeof(items) / sizeof(items[0]);
    int maxWeight = 4;*/

    Backpack myBackpack(maxWeight, numProducts);

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < myBackpack.productsNum; i++) {
        for (int j = 1; j <= myBackpack.maxWeight; j++) {  // Смещение индексации на 1
            int itemPrice = items[i].price;
            int itemWeight = items[i].weight;
            std::wstring itemName = items[i].name;

            if (i == 0) {
                if (itemWeight <= j) {
                    myBackpack.prices[i][j] = itemPrice;
                    myBackpack.products[i][j] = itemName;
                    myBackpack.weights[i][j] = itemWeight;
                }
            }
            else {
                if (j - itemWeight >= 1) {  // Учет смещения индекса
                    itemPrice += myBackpack.prices[i - 1][j - itemWeight];
                    if (myBackpack.products[i - 1][j - itemWeight] != L"NULL")
                        itemName += L" " + myBackpack.products[i - 1][j - itemWeight];
                    itemWeight += myBackpack.weights[i - 1][j - itemWeight];
                }

                if (myBackpack.prices[i - 1][j] < itemPrice && itemWeight <= j) {
                    myBackpack.prices[i][j] = itemPrice;
                    myBackpack.products[i][j] = itemName;
                    myBackpack.weights[i][j] = itemWeight;
                }
                else {
                    myBackpack.prices[i][j] = myBackpack.prices[i - 1][j];
                    myBackpack.products[i][j] = myBackpack.products[i - 1][j];
                    myBackpack.weights[i][j] = myBackpack.weights[i - 1][j];
                }
            }
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = (std::chrono::duration_cast<std::chrono::microseconds>(end - start)).count();


    myBackpack.displayPrices();
    myBackpack.displayProducts();
    std::wcout << L"Эти предметы были положены в рюкзак: ";
    myBackpack.displayMaxNumProducts();
    
    std::wcout << L"\nвремя работы алгоритма: " << duration << L" микросекунд\n";
    std::wcout << L"On = weight * productNum = " << myBackpack.productsNum * myBackpack.maxWeight << std::endl;

    return 0;
}

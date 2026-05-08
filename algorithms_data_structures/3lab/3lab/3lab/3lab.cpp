// 3lab.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <chrono>
#include <limits>
#include <queue>

class Graph {
private:
    std::vector<std::vector<int>> adjMatrix;            // Матрица смежности
    int numVertices;                                    // Количество вершин
    const int INF = std::numeric_limits<int>::max();    // Специальное значение для отсутствия ребра

public:
    // Конструктор графа
    Graph(int vertices) : numVertices(vertices) {
        adjMatrix.resize(vertices, std::vector<int>(vertices, INF));  // Используем INF для отсутствующих рёбер
        for (int i = 0; i < vertices; ++i) {
            adjMatrix[i][i] = 0;  // Рёбра к самим себе имеют вес 0
        }
    }

    // Добавление взвешенного ребра
    void addEdge(int u, int v, int weight) {
        adjMatrix[u][v] = weight;  
        adjMatrix[v][u] = weight;  
    }

    // Удаление ребра
    void removeEdge(int u, int v) {
        adjMatrix[u][v] = INF;
        adjMatrix[v][u] = INF;
    }

    // Получение веса ребра (возвращает вес, если ребро существует, иначе INF)
    int getEdge(int u, int v) const {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            return adjMatrix[u][v];
        }
        return INF;  
    }

    // Получение всех связанных вершин для вершины u
    std::vector<int> getConnectedVertices(int u) const {
        std::vector<int> connectedVertices;
        if (u >= 0 && u < numVertices) {
            for (int v = 0; v < numVertices; ++v) {
                if (adjMatrix[u][v] != INF && u != v) {  
                    connectedVertices.push_back(v);
                }
            }
        }
        return connectedVertices;
    }

    // Функция для подсчета количества рёбер
    int countEdges() const {
        int edgeCount = 0;

        // Пройти только по верхней половине матрицы, чтобы избежать дублирования
        for (int i = 0; i < numVertices; ++i) {
            for (int j = i + 1; j < numVertices; ++j) {
                if (adjMatrix[i][j] != INF) {
                    ++edgeCount;
                }
            }
        }
        return edgeCount;
    }

    // Алгоритм Дейкстры для нахождения кратчайших путей от заданной вершины
    std::vector<int> dijkstra(int start) {
        std::vector<int> dist(numVertices, INF);        // Массив для хранения минимальных расстояний
        std::vector<bool> visited(numVertices, false);  // Массив для отслеживания посещённых вершин
        dist[start] = 0;                                // Расстояние до стартовой вершины равно 0

        // Используем приоритетную очередь для выбора вершины с наименьшим расстоянием
        using Pair = std::pair<int, int>;  // (расстояние, вершина)
        std::priority_queue<Pair, std::vector<Pair>, std::greater<Pair>> pq;
        pq.push({ 0, start });

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (visited[u]) continue;
            visited[u] = true;

            //std::cout << std::endl << "u: " << u << ' ';

            // Рассматриваем всех соседей вершины u
            for (int v = 0; v < numVertices; ++v) {
                if (adjMatrix[u][v] != INF && !visited[v]) {  // Если есть ребро и вершина ещё не посещена
                    //std::cout << "v: " << v << ' ';
                    int newDist = dist[u] + adjMatrix[u][v];
                    if (newDist < dist[v]) {
                        dist[v] = newDist;
                        pq.push({ newDist, v });
                    }
                }
            }
        }

        return dist;
    }

    // Геттер для числа вершин
    int getNumVertices() const {
        return numVertices;
    }

    // Геттер для значения INF
    int getINF() const {
        return INF;
    }

    // Вывод матрицы смежности
    void printMatrix() const {
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (adjMatrix[i][j] == INF) {
                    std::cout << "INF ";
                }
                else {
                    std::cout << adjMatrix[i][j] << " ";
                }
            }
            std::cout << std::endl;
        }
    }

    // Вывод списка смежности
    void printList() const {
        for (int i = 0; i < numVertices; ++i) {
            std::cout << i << " -> " << '{';
            std::vector<int> connectedvertices = getConnectedVertices(i);
            for (int k : connectedvertices) {
                std::cout << k << "(" << adjMatrix[i][k] << "), ";
            }
            std::cout << '}' << std::endl;
        }
    }

    // Вывод списка рёбер
    void printEdges() const {
        std::cout << "Список рёбер графа:" << std::endl;
        for (int i = 0; i < numVertices; ++i) {
            for (int j = i + 1; j < numVertices; ++j) {  // Начинаем с i + 1 для избегания дублирования
                if (adjMatrix[i][j] != INF) {
                    std::cout << "(" << i << ", " << j << ") вес: " << adjMatrix[i][j] << std::endl;
                }
            }
        }
    }
};


int main()
{
    setlocale(LC_ALL, "russian");

    int vertices = 10;
    Graph graph(vertices);

    char alpha[10] = { ' ', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I' };

    graph.addEdge(1, 2, 7);
    graph.addEdge(1, 3, 10);
    graph.addEdge(2, 7, 27);
    graph.addEdge(2, 6, 9);
    graph.addEdge(3, 5, 31);
    graph.addEdge(3, 6, 8);
    graph.addEdge(4, 8, 17);
    graph.addEdge(4, 5, 32);
    graph.addEdge(4, 9, 21);
    graph.addEdge(6, 8, 11);
    graph.addEdge(8, 9, 15);
    graph.addEdge(9, 7, 15);
    //graph.addEdge(6, 8, 11);

    std::cout << "Список смежности графа:" << std::endl;
    graph.printList(); 
    
    std::cout << "Матрица смежности графа:" << std::endl;
    graph.printMatrix();

    std::cout << "Список ребер графа:" << std::endl;
    graph.printEdges();

    char knotALPH;
    int knot;
    while (true) {
        std::cout << "Введите вершину для поиска:" << std::endl;
        std::cin >> knotALPH;
        for (int alp = 0; alp < 10; alp++) {
            if (alpha[alp] == knotALPH) knot = alp;
        }
        if (knot < 0 || knot >= vertices) {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }
        if (std::cin.get() != (int)'\n') {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }
        else {
            std::cout << "Алгоритм Дейкстры для вершины " << knot << ':' << std::endl;
            auto start = std::chrono::high_resolution_clock::now();
            std::vector<int> dist = graph.dijkstra(knot);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            std::cout << "Кратчайшие расстояния от вершины " << knot << ":" << std::endl;
            for (int i = 0; i < graph.getNumVertices(); ++i) {
                if (dist[i] == graph.getINF()) {
                    std::cout << alpha[i] << ": недостижимо" << std::endl;
                }
                else {
                    std::cout << alpha[i] << ": " << dist[i] << std::endl;
                }
            }
            std::cout << "время работы алгоритма " << duration.count() << " микросекунд" << std::endl;
        }
    }
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.

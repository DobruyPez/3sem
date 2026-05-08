#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <chrono>
#include <iomanip>
#include <tuple> 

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
            adjMatrix[i][i] = 0;                        // Рёбра к самим себе имеют вес 0
        }
    }

    void setAdjMatrixNotWeighted(const std::vector<std::vector<int>>& matrix) {
        if (matrix.size() != numVertices) {
            std::cerr << "Ошибка: размерность переданной матрицы не соответствует числу вершин графа." << std::endl;
            return;
        }

        adjMatrix = matrix;

        // Преобразуем все пустые рёбра в INF (если их нет) и рёбра для самой себя в 0
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (adjMatrix[i][j] == 0) {
                    adjMatrix[i][j] = INF;  // Обозначаем отсутствующие рёбра как INF
                }
                if (i == j) {
                    adjMatrix[i][j] = 0;  // Рёбра от вершины к самой себе должны быть 0
                }
            }
        }
    }

    // Геттер для числа вершин
    int getNumVertices() const {
        return numVertices;
    }

    // Геттер для значения INF
    int getINF() const {
        return INF;
    }

    // Добавление невзвешенного ребра для не орграфа 
    void addEdgeNotWeight(int u, int v) {
        adjMatrix[u][v] = 1;
        adjMatrix[v][u] = 1;
    }

    // Добавление невзвешенного ребра для орграфа 
    void addEdgeDirNotWeight(int u, int v) {
        adjMatrix[u][v] = 1;
    }

    // Добавление взвешенного ребра для не орграфа 
    void addEdgeWeight(int u, int v, int weight) {
        adjMatrix[u][v] = weight;
        adjMatrix[v][u] = weight;
    }

    // Добавление взвешенного ребра для орграфа
    void addEdgeDirWeight(int u, int v, int weight) {
        adjMatrix[u][v] = weight;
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

    // Вывод матрицы смежности
    void printMatrix() const {
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (adjMatrix[i][j] == INF) {
                    std::cout << "INF ";
                }
                else {
                    std::cout << std::left << std::setw(3) << adjMatrix[i][j] << " ";
                }
            }
            std::cout << std::endl;
        }
    }

    // Вывод списка смежности
    void printList() const {
        for (int i = 0; i < numVertices; ++i) {
            std::cout << i + 1 << " -> " << '{';
            std::vector<int> connectedvertices = getConnectedVertices(i);
            for (int k : connectedvertices) {
                std::cout << k + 1 << "(" << adjMatrix[i][k] << "), ";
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
                    std::cout << "(" << i + 1 << ", " << j + 1 << ") вес: " << adjMatrix[i][j] << std::endl;
                }
            }
        }
    }

    // Получение всех рёбер графа
    std::vector<std::tuple<int, int, int>> getEdges() const {
        std::vector<std::tuple<int, int, int>> edges; // (вес, вершина1, вершина2)
        for (int i = 0; i < numVertices; ++i) {
            for (int j = i + 1; j < numVertices; ++j) {
                if (adjMatrix[i][j] != INF) {
                    edges.emplace_back(adjMatrix[i][j], i, j);
                }
            }
        }
        return edges;
    }
};

// Структура для представления множества рёбер
class DisjointSet {
private:
    std::vector<int> parent, rank;

public:
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; ++i) {
            parent[i] = i; // Инициализируем каждую вершину как своего собственного родителя
        }
    }

    int find(int u) {
        if (parent[u] != u) {
            parent[u] = find(parent[u]); 
        }
        return parent[u];
    }

    void unionSets(int u, int v) {
        int rootU = find(u);
        int rootV = find(v);

        if (rootU != rootV) {
            // Объединение по рангу
            if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            }
            else if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            }
            else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
        }
    }
};

// Функция для поиска минимального остовного дерева с использованием алгоритма Краскала
std::vector<std::vector<int>> kruskalMST(Graph& graph) {
    int V = graph.getNumVertices();
    DisjointSet ds(V);

    auto edges = graph.getEdges();

    std::sort(edges.begin(), edges.end());

    std::vector<std::vector<int>> mstMatrix(V, std::vector<int>(V, graph.getINF()));

    for (const auto& edge : edges) {
        int weight = std::get<0>(edge);
        int u = std::get<1>(edge);
        int v = std::get<2>(edge);

        if (ds.find(u) != ds.find(v)) {
            ds.unionSets(u, v);
            mstMatrix[u][v] = weight;
            mstMatrix[v][u] = weight; 
        }
    }

    return mstMatrix;
}

std::vector<std::vector<int>> primMST(Graph& graph, int startKnot = 0) {
    int V = graph.getNumVertices();
    std::vector<bool> inMST(V, false);              
    std::vector<std::vector<int>> mstMatrix(V, std::vector<int>(V, graph.getINF())); 

    if (startKnot < 0 || startKnot >= V) {
        startKnot = 0; 
    }

    inMST[startKnot] = true;

    int edgesCount = 0;

    while (edgesCount < V - 1) { 
        int minWeight = graph.getINF(); 
        int nextVertex = -1; 

        for (int u = 0; u < V; ++u) {
            if (inMST[u]) { 
                std::vector<int> connectedVertices = graph.getConnectedVertices(u);
                for (int v : connectedVertices) {
                    if (!inMST[v]) { 
                        int weight = graph.getEdge(u, v);
                        if (weight < minWeight) { 
                            minWeight = weight;
                            nextVertex = v;
                        }
                    }
                }
            }
        }

        if (nextVertex != -1) {
            int parentVertex = -1;
            for (int u = 0; u < V; ++u) {
                if (inMST[u] && graph.getEdge(u, nextVertex) == minWeight) {
                    parentVertex = u;
                    break;
                }
            }
            mstMatrix[parentVertex][nextVertex] = minWeight; 
            mstMatrix[nextVertex][parentVertex] = minWeight; 
            inMST[nextVertex] = true; 
            edgesCount++; 
        }
        else {
            std::cout << "Граф состоит из нескольких компонент связности. Не все вершины включены в остовное дерево." << std::endl;
            break; 
        }
    }

    return mstMatrix;
}

// Функция генерации .dot файла для MST
void generateDotFile(const std::vector<std::vector<int>>& mstMatrix, const std::string& filename) {
    std::ofstream dotFile(filename);

    if (!dotFile.is_open()) {
        std::cerr << "Не удалось открыть файл для записи!" << std::endl;
        return;
    }

    dotFile << "graph MST {" << std::endl;

    for (int i = 0; i < mstMatrix.size(); ++i) {
        for (int j = i + 1; j < mstMatrix.size(); ++j) { 
            if (mstMatrix[i][j] != std::numeric_limits<int>::max()) { 
                dotFile << "    " << i + 1 << " -- " << j + 1 << " [label=" << mstMatrix[i][j] << "];" << std::endl;
            }
        }
    }

    dotFile << "}" << std::endl;

    dotFile.close();
    //std::cout << "Файл " << filename << " успешно создан!" << std::endl;
}

int main() {
    setlocale(LC_ALL, "rus");
    const char* commandPrim = "\"D:\\Graphviz\\bin\\dot.exe\" -Tpng D:\\graphPrim.dot -o D:\\graphPrim.png";
    const char* commandKrusk = "\"D:\\Graphviz\\bin\\dot.exe\" -Tpng D:\\graphKrusk.dot -o D:\\graphKrusk.png";

    Graph graph(8);

    graph.addEdgeWeight(0, 1, 2);
    graph.addEdgeWeight(0, 3, 8);
    graph.addEdgeWeight(0, 4, 2);
    graph.addEdgeWeight(1, 3, 10);
    graph.addEdgeWeight(1, 2, 3);
    graph.addEdgeWeight(1, 4, 5);
    graph.addEdgeWeight(2, 7, 7);
    graph.addEdgeWeight(2, 4, 12);
    graph.addEdgeWeight(3, 4, 14);
    graph.addEdgeWeight(3, 5, 3);
    graph.addEdgeWeight(3, 6, 1);
    graph.addEdgeWeight(4, 5, 11);
    graph.addEdgeWeight(4, 6, 4);
    graph.addEdgeWeight(4, 7, 8);
    graph.addEdgeWeight(5, 6, 6);
    graph.addEdgeWeight(6, 7, 9);

    std::cout << "Матрица смежности графа:" << std::endl;
    graph.printMatrix();
    graph.printList();
    std::cout << std::endl;

    std::cout << "Минимальное остовное дерево (алгоритм Краскала):" << std::endl;
    auto startKrusk = std::chrono::high_resolution_clock::now();
    auto mstKruskal = kruskalMST(graph);
    auto endKrusk = std::chrono::high_resolution_clock::now();
    auto durationKrusk = std::chrono::duration_cast<std::chrono::microseconds>(endKrusk - startKrusk);
    for (const auto& row : mstKruskal) {
        for (const auto& val : row) {
            if (val == graph.getINF())
                std::cout << "INF ";
            else
                std::cout << std::setw(3) << val << " ";
        }
        std::cout << std::endl;
    }
    std::cout << "Время выполнения: " << durationKrusk.count() << " микросекунд" << std::endl;
    generateDotFile(mstKruskal, "D:/graphKrusk.dot");
    system(commandKrusk);

    std::cout << std::endl;

    std::cout << "Минимальное остовное дерево (алгоритм Прима):" << std::endl;
    int knot;
    while (true) {
        std::cout << "Введите вершину для начала поиска:" << std::endl;
        std::cin >> knot;
        if (knot < 0 || knot >= graph.getNumVertices()) {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }
        else if (std::cin.get() != (int)'\n') {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }
        else {
            auto startPrim = std::chrono::high_resolution_clock::now();
            auto mstPrim = primMST(graph, knot);
            auto endPrim = std::chrono::high_resolution_clock::now();
            auto durationPrim = std::chrono::duration_cast<std::chrono::microseconds>(endPrim - startPrim);
            for (const auto& row : mstPrim) {
                for (const auto& val : row) {
                    if (val == graph.getINF())
                        std::cout << "INF ";
                    else
                        std::cout << std::setw(3) << val << " ";
                }
                std::cout << std::endl;
            }
            generateDotFile(mstPrim, "D:/graphPrim.dot");
            system(commandPrim);
            std::cout << "Время выполнения: " << durationPrim.count() << " микросекунд" << std::endl;
            break;
        }
    }
    std::cout << std::endl;

    int edges = graph.countEdges();
    int vertices = graph.getNumVertices();
    std::cout << "O(V^2): " << vertices * vertices << " алгоритм прима" << std::endl;
    std::cout << "O(ElogE): " << edges * log(edges) << " алгоритм краскала" << std::endl;
    std::cout << "Цикломатическое число " << edges - vertices + 1 << std::endl;

    return 0;
}

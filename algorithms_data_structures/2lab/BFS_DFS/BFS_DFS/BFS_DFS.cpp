#include <iostream>
#include <vector>
#include <queue>
#include <chrono>
#include <unordered_set>

class Graph {
private:
    std::vector<std::vector<int>> adjMatrix;  // Матрица смежности
    int numVertices;  // Количество вершин

public:
    // Конструктор графа
    Graph(int vertices) : numVertices(vertices) {
        adjMatrix.resize(vertices, std::vector<int>(vertices, 0));
    }

    // Добавление ребра
    void addEdge(int u, int v) {
        adjMatrix[u][v] = 1;  // Для ориентированного графа
        adjMatrix[v][u] = 1;  // Для неориентированного графа
    }

    // Удаление ребра
    void removeEdge(int u, int v) {
        adjMatrix[u][v] = 0;
        adjMatrix[v][u] = 0;
    }

    // Получение ребра (возвращает 1, если ребро существует, иначе 0)
    bool getEdge(int u, int v) const {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            return adjMatrix[u][v] == 1;
        }
        return false;
    }

    // Получение всех связанных вершин для вершины u
    std::vector<int> getConnectedVertices(int u) const {
        std::vector<int> connectedVertices;
        if (u >= 0 && u < numVertices) {
            for (int v = 0; v < numVertices; ++v) {
                if (getEdge(u, v)) {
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
                if (adjMatrix[i][j] == 1) {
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
                std::cout << adjMatrix[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }
    
    // Вывод списка смежности
    void printList() const {
        for (int i = 0; i < numVertices; ++i) {
            std::cout << i << " -> " << '{';
            std::vector<int> connectedvertices = getConnectedVertices(i);
            for (int k : connectedvertices)
            {
                std::cout << k << ',';
            }
            std::cout << '}' << std::endl;
        }
    }

    // Вывод списка рёбер
    void printEdges() const {
        for (int i = 0; i < numVertices; ++i) {
            for (int j = i + 1; j < numVertices; ++j) {  // Начинаем с i + 1 для избегания дублирования
                if (adjMatrix[i][j] == 1) {
                    std::cout << "(" << i << ", " << j << ") ";
                    std::cout << "(" << j << ", " << i << ")" << std::endl; 
                }
            }
        }
    }
};

std::queue<int> BFS(Graph graph, int knot, int numVertices) {
    std::queue<int> visited;
    std::queue<int> tovisit;
    std::vector<bool> visitedSet(numVertices, false);

    tovisit.push(knot);
    visitedSet[knot] = true;

    while (!tovisit.empty()) {
        int current = tovisit.front();
        visited.push(current);
        tovisit.pop();
         
        std::vector<int> currentvertices = graph.getConnectedVertices(current);
        for (int i : currentvertices) {
            if (!visitedSet[i]) {  
                tovisit.push(i);
                visitedSet[i] = true;  
            }
        }
    }

    return visited;
}


// Рекурсивная функция DFS
std::vector<int> DFSHelper(Graph graph, int knot, std::unordered_set<int>& visitedSet) {
    std::vector<int> visited;

    // Если вершина уже была посещена, вернуть пустой вектор
    if (visitedSet.find(knot) != visitedSet.end()) {
        return visited;
    }

    // Отметить вершину как посещенную и добавить в вектор
    visitedSet.insert(knot);
    visited.push_back(knot);

    // Получение всех связанных вершин
    std::vector<int> currentvertices = graph.getConnectedVertices(knot);
    for (int i : currentvertices) {
        std::vector<int> result = DFSHelper(graph, i, visitedSet);
        visited.insert(visited.end(), result.begin(), result.end());
    }

    return visited;
}

// Основная функция DFS, которая инициализирует посещенные вершины
std::vector<int> DFS(Graph graph, int start) {
    std::unordered_set<int> visitedSet;
    return DFSHelper(graph, start, visitedSet);
}

int main() {
    setlocale(LC_ALL, "russian");

    int vertices = 11;
    Graph graph(vertices);

    graph.addEdge(1, 5);
    graph.addEdge(1, 2);
    graph.addEdge(2, 7);
    graph.addEdge(2, 8);
    graph.addEdge(8, 3);
    graph.addEdge(5, 6);
    graph.addEdge(4, 6);
    graph.addEdge(9, 6);
    graph.addEdge(9, 4);
    graph.addEdge(9, 10);
    
    /*int edges = graph.countEdges();
    std::cout << "количество ребер: " << edges << std::endl;*/
   
    std::cout << "Матрица смежности графа:" << std::endl;
    graph.printMatrix();
    
    std::cout << "Список смежности графа:" << std::endl;
    graph.printList(); 
    
    std::cout << "Список ребер графа:" << std::endl;
    graph.printEdges();
        
    int knot;
    std::cout << "Поиск в ширину:" << std::endl;
    while (true) {
        std::cout << "Введите вершину для начала поиска:" << std::endl;
        std::cin >> knot;
        if (knot < 0 || knot >= vertices) {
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
            auto start = std::chrono::high_resolution_clock::now();
            std::queue<int> bfs = BFS(graph, knot, vertices);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            while (!bfs.empty()) {
                std::cout << bfs.front() << " ";
                bfs.pop();
            }
            std::cout << std::endl;
            std::cout << "Время выполнения: " << duration.count() << " микросекунд" << std::endl;
            break;
        }
    }        
    std::cout << std::endl;
    std::cout << "Поиск в глубину:" << std::endl;
    while (true) {
        std::cout << "Введите вершину для начала поиска:" << std::endl;
        std::cin >> knot;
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
            auto start = std::chrono::high_resolution_clock::now();
            std::vector<int> dfs = DFS(graph, knot);
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
            for (int i : dfs) {
                std::cout << i << ' ';
            }
            std::cout << std::endl;
            std::cout << "Время выполнения: " << duration.count() << " микросекунд" << std::endl;
            break;
        }
    }
    std::cout << std::endl;
    int edges = graph.countEdges();
    std::cout << "O(|V| + |E|): " << edges + vertices - 1 << " операций для списка смежности" << std::endl;
    std::cout << "O(|V|^2): " << (vertices - 1) * (vertices - 1) << " операций для матрицы смежности" << std::endl;

    return 0;
}

#include "stdafx.h"
#include "genetic_alg.h"

#include <random>

class Graph {
private:
    int numVertices;                                    // Количество вершин
    const int INF = std::numeric_limits<int>::max();    // Специальное значение для отсутствия ребра

public:
    std::vector<std::vector<int>> adjMatrix;            // Матрица смежности
    // Конструктор графа
    Graph(int vertices) : numVertices(vertices) {
        adjMatrix.resize(vertices, std::vector<int>(vertices, INF));  // Используем INF для отсутствующих рёбер

        //for (int i = 0; i < vertices; ++i) {
        //    adjMatrix[i][i] = 0;                        // Рёбра к самим себе имеют вес 0
        //}


        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                adjMatrix[i][j] = INF;
            }
        }
    }

    std::vector<std::vector<int>> getAdjMatrix() const {
        return adjMatrix;
    }

    void setAdjMatrixNotWeighted(const std::vector<std::vector<int>>& matrix) {
        // Если размерность переданной матрицы больше числа вершин графа, выводим ошибку
        if (matrix.size() > numVertices) {
            std::cerr << "Ошибка: размерность переданной матрицы превышает число вершин графа." << std::endl;
            return;
        }
        //printMatrix();
        // Если размерность переданной матрицы меньше, заполняем соответствующую подматрицу
        for (int i = 0; i < matrix.size(); ++i) {
            for (int j = 0; j < matrix[i].size(); ++j) {
                adjMatrix[i][j] = (matrix[i][j] == 0) ? INF : matrix[i][j];
            }
        }
        //printMatrix();

        // Обрабатываем рёбра для самой себя в основной матрице (диагональ = 0)
        for (int i = 0; i < numVertices; ++i) {
            adjMatrix[i][i] = INF;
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
    void addEdgeWeight(int u, int v, int weight = 0) {
        if (weight == 0) weight = this->INF;
        adjMatrix[u][v] = weight;
        adjMatrix[v][u] = weight;
    }

    // Добавление взвешенного ребра для орграфа
    void addEdgeDirWeight(int u, int v, int weight = 0) {
        if (weight == 0) weight = this->INF;
        adjMatrix[u][v] = weight;
    }

    // Удаление ребра симетрично
    void removeEdgeSim(int u, int v) {
        adjMatrix[u][v] = INF;
        adjMatrix[v][u] = INF;
    }

    // Удаление ребра
    void removeEdge(int u, int v) {
        adjMatrix[u][v] = INF;
    }

    // Удаление вершины
    void removeKnot(int knot) {
        if (knot < 0 || knot >= numVertices) {
            std::cerr << "Ошибка: Вершина выходит за пределы допустимого диапазона." << std::endl;
            return;
        }

        for (int i = 0; i < numVertices; ++i) {
            adjMatrix[knot][i] = INF;
            adjMatrix[i][knot] = INF;
        }

        adjMatrix[knot][knot] = INF;
    }

    int getEdge(int u, int v) const {
        if (u >= 0 && u < numVertices && v >= 0 && v < numVertices) {
            return adjMatrix[u][v];
        }
        return INF;
    }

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

    int countEdges() const {
        int edgeCount = 0;

        for (int i = 0; i < numVertices; ++i) {
            for (int j = i + 1; j < numVertices; ++j) {
                if (adjMatrix[i][j] != INF) {
                    ++edgeCount;
                }
            }
        }
        return edgeCount;
    }

    void printMatrix() const {
        std::vector<bool> nonEmptyRows(numVertices, false);
        std::vector<bool> nonEmptyCols(numVertices, false);

        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (adjMatrix[i][j] != INF) {
                    nonEmptyRows[i] = true;
                    nonEmptyCols[j] = true;
                }
            }
        }

        for (int i = 0; i < numVertices; ++i) {
            if (!nonEmptyRows[i]) continue;

            std::cout << i + 1 << ": ";
            for (int j = 0; j < numVertices; ++j) {
                if (nonEmptyCols[j]) {
                    if (adjMatrix[i][j] == INF) {
                        std::cout << "INF ";
                    }
                    else {
                        std::cout << std::setw(3) << adjMatrix[i][j] << " ";
                    }
                }
            }
            std::cout << std::endl;
        }
    }

    void printList() const {
        for (int i = 0; i < numVertices; ++i) {
            std::vector<int> connectedVertices = getConnectedVertices(i);
            if (connectedVertices.empty()) continue; // Пропускаем пустые строки

            std::cout << i + 1 << " -> {";
            for (int v : connectedVertices) {
                std::cout << v + 1 << "(" << adjMatrix[i][v] << "), ";
            }
            std::cout << "}" << std::endl;
        }
    }

    void printEdges() const {
        bool hasEdges = false;
        std::cout << "Список рёбер графа:" << std::endl;
        for (int i = 0; i < numVertices; ++i) {
            for (int j = i + 1; j < numVertices; ++j) {
                if (adjMatrix[i][j] != INF) {
                    std::cout << "(" << i + 1 << ", " << j + 1 << ") вес: " << adjMatrix[i][j] << std::endl;
                    hasEdges = true;
                }
            }
        }
        if (!hasEdges) {
            std::cout << "Граф не содержит рёбер." << std::endl;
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


void updateAdjacencyMatrix(std::vector<std::vector<int>>& matrix) {
    std::unordered_set<int> seen;
    int rows = matrix.size();
    int cols = matrix[0].size();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] != 0) { // Игнорируем нули
                if (seen.find(matrix[i][j]) != seen.end()) {
                    // Если значение уже встречалось, ищем случайное уникальное
                    int randomVal;
                    do {
                        randomVal = std::rand() % 100; // Генерируем случайное число
                    } while (seen.find(randomVal) != seen.end() || randomVal == 0);
                    matrix[i][j] = randomVal; // Обновляем значение
                }
                seen.insert(matrix[i][j]); // Добавляем в множество
            }
        }
    }
}

bool askUser(const std::string& question) {
    char answer;
    while (true) {
        std::cout << question << " (y/n): ";
        std::cin >> answer;
        if (answer == 'y' || answer == 'Y') return true;
        if (answer == 'n' || answer == 'N') return false;
        std::cout << "Некорректный ввод. Попробуйте снова." << std::endl;
        std::cin.clear();
        std::cin.ignore(32767, '\n');
    }
}

void modifyGraph(Graph& graph) {
    int u, v, weight;
    std::cout << "Введите номер начальной вершины: ";
    std::cin >> u;
    std::cout << "Введите номер конечной вершины: ";
    std::cin >> v;
    std::cout << "Введите вес ребра (0 для удаления): ";
    std::cin >> weight;

    if (weight > 0) {
        graph.addEdgeDirWeight(u, v, weight);
        std::cout << "Ребро добавлено." << std::endl;
    }
    else {
        graph.removeEdge(u, v);
        std::cout << "Ребро удалено." << std::endl;
    }
    graph.printMatrix();
}

void removeVertex(Graph& graph) {
    int vertex;
    std::cout << "Введите номер вершины для удаления: ";
    std::cin >> vertex;
    graph.removeKnot(vertex);
    std::cout << "Вершина удалена." << std::endl;
    graph.printMatrix();
}

void fillMatrixByOneFloat(std::vector<std::vector<float>>& matrix, float value) {
    std::unordered_set<int> seen;
    int rows = matrix.size();
    int cols = matrix[0].size();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
                matrix[i][j] = value;
        }
    }
}
void fillMatrixByOneInt(std::vector<std::vector<int>>& matrix, float value) {
    std::unordered_set<int> seen;
    int rows = matrix.size();
    int cols = matrix[0].size();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
                matrix[i][j] = value;
        }
    }
}

std::vector<std::vector<float>> antPath(std::vector<std::vector<float>>& pheromoneMatrix, std::vector<std::vector<float>>& updatedMatrix,
                                           Graph& graph, std::vector<int>& visitedVers, 
                                           int startVert, int numVers, int vert, int alpha, int beta, float q) {
    std::vector<int> closedVers = graph.getConnectedVertices(vert);
    int closedVersSize = closedVers.size();
    closedVers.erase(
        std::remove_if(
            closedVers.begin(),
            closedVers.end(),
            [&visitedVers, startVert](int vertex) {
                return /*vertex != startVert &&*/
                    std::find(visitedVers.begin(), visitedVers.end(), vertex) != visitedVers.end();
            }
        ),
        closedVers.end()
    );

    if (closedVers.size() == 0) {
        return updatedMatrix;
    }

    std::vector<float> wishesList;
    for (int v : closedVers) {
        float pheromone = pheromoneMatrix[vert][v];
        int weight = graph.getEdge(vert, v);
        pheromone = pow(pheromone, alpha);
        weight = pow(weight, alpha);
        float wish = pheromone / weight;
        wishesList.push_back(wish);
    }
    
    float wishSum = 0;
    for (float w : wishesList) {
        wishSum += w;
    }

    for (int wish = 0; wish < wishesList.size(); wish++) {
        wishesList[wish] = wishesList[wish] / wishSum;
        //wish = wish / wishSum;
    }

    int maxwishind = 0;
    for (int prob = 0; prob < wishesList.size(); prob++) {
        if (wishesList[maxwishind] < wishesList[prob]) maxwishind = prob;
    }

    // Поиск выбранной вершины
    int selectedVertex = closedVers[maxwishind];
    /*for (size_t i = 0; i < cumulativeProbabilities.size(); ++i) {
        if (randomValue <= cumulativeProbabilities[i]) {    
            selectedVertex = closedVers[i];
            break;
        }
    }*/

    // Добавляем выбранную вершину в список посещённых
    visitedVers.push_back(selectedVertex);
    int selectedWeight = graph.getEdge(vert, selectedVertex);
    float selectedPheromone = q / selectedWeight;

    updatedMatrix[vert][selectedVertex] += selectedPheromone;
    
    return antPath(pheromoneMatrix, updatedMatrix, graph, visitedVers, startVert, numVers, selectedVertex, alpha, beta, q);
    
}

void operator +(std::vector<std::vector<float>>& matrix1, std::vector<std::vector<float>>& matrix2) {
    if (matrix1.size() != matrix2.size() || matrix1[0].size() != matrix2[0].size()) return;
    for (int i = 0; i < matrix1.size(); i++) {
        for (int j = 0; j < matrix1[0].size(); j++) {
            matrix1[i][j] += matrix2[i][j];
        }
    }

}


int main() {
    setlocale(LC_ALL, "rus");
    Graph graph(8);
    //const int INF = 4096;
    std::vector<std::vector<float>> buferMatrix(8, std::vector<float>(8));
    std::vector<std::vector<float>> pheromoneMatrix(8, std::vector<float>(8));
    std::vector<int> visitedVers;
    std::vector<std::vector<int>> visitedVersAll(8, std::vector<int>(8));

    std::vector<std::vector<int>> adjacencyMatrix = {
        {0,   5,   9,   2,   8,   7,   2,   8},
        {11,  0,   3,   3,   6,   32,  1,   12},
        {5,   13,  0,   5,   7,   3,   9,   1},
        {3,   4,   15,  0,   7,   4,   20,  1},
        {2,   3,   4,   7,   0,   10,  3,   50},
        {5,   16,  14,  8,   32,  0,   46,  2},
        {6,   7,   9,   8,   7,   1,   0,   1},
        {5,   5,   9,   7,   8,   21,  3,   0}
    };

    fillMatrixByOneInt(adjacencyMatrix, 1);
    fillMatrixByOneFloat(pheromoneMatrix, 1);
    updateAdjacencyMatrix(adjacencyMatrix);
    graph.setAdjMatrixNotWeighted(adjacencyMatrix);
    graph.printMatrix();
    std::cout << std::endl;
    std::cout << std::endl;

    char isKnot;
    int first, second, weight = 0;
    //while (true) {
    //    // Блок модификации графа
    //    while (true) {
    //        if (askUser("Хотите добавить или изменить ребро?")) {
    //            modifyGraph(graph);
    //        }

    //        if (askUser("Хотите удалить вершину?")) {
    //            removeVertex(graph);
    //        }

    //        if (!askUser("Хотите продолжить изменения графа?")) {
    //            std::cout << "Завершение изменений графа." << std::endl;
    //            break;
    //        }
    //    }
    //}

    //std::vector<std::vector<float>> antPathMatrix = antPath(pheromoneMatrix, buferMatrix, graph, visitedVers, 0, 8, 0, 1, 1, 100);
    int numIteration = 3;
    int numAntsIteration = 3;
    while (numIteration) {
        std::cout << "before ant path " << std::endl;

        for (int i = 0; i < pheromoneMatrix.size(); i++) {
            for (int j = 0; j < pheromoneMatrix[0].size(); j++) {
                std::cout << std::setw(10) << pheromoneMatrix[i][j];
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;

        numAntsIteration = 3;
        while (numAntsIteration >= 0) {
            for (int i = 0; i < visitedVersAll.size(); i++) {
                std::vector<int> visitedVers1;
                //std::cout << i << std::endl;
                std::vector<std::vector<float>> antPathMatrix = antPath(pheromoneMatrix, buferMatrix, graph, visitedVers1, i, visitedVersAll.size(), i, 2, 3, 48);
                visitedVersAll[i] = visitedVers1;
            }

            //std::cout << numIteration << ': ';
            for (std::vector<int> vertsPath : visitedVersAll) {
                for (int vert : vertsPath) {
                    std::cout << std::setw(3) << vert;
                }
                std::cout << std::endl;
            }
            std::cout << std::endl;
            numAntsIteration--;
        }

        for (int i = 0; i < pheromoneMatrix.size(); i++) {
            for (int j = 0; j < pheromoneMatrix[0].size(); j++) {
                pheromoneMatrix[i][j] *= 0.5;
            }
        }
        pheromoneMatrix + buferMatrix;

        std::cout << "after ant path " << std::endl;
        for (int i = 0; i < pheromoneMatrix.size(); i++) {
            for (int j = 0; j < pheromoneMatrix[0].size(); j++) {
                std::cout << std::setw(10) << pheromoneMatrix[i][j];
            }
            std::cout << std::endl;
        }
        numIteration--;
        std::cout << std::endl;
        std::cout << std::endl;

    }



    //buferMatrix = antPath(pheromoneMatrix, buferMatrix, graph, visitedVers, 0, 8, 0, 1, 1, 100);
    /*for (int i = 0 ; i < buferMatrix.size(); i++) {
        for (int j = 0; j < buferMatrix[0].size(); j++) {
            std::cout << std::setw(10) << buferMatrix[i][j];
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    for (int i = 0 ; i < pheromoneMatrix.size(); i++) {
        for (int j = 0; j < pheromoneMatrix[0].size(); j++) {
            std::cout << std::setw(10) << pheromoneMatrix[i][j];
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;

    pheromoneMatrix + buferMatrix;
    std::cout << std::endl;
    for (int i = 0; i < pheromoneMatrix.size(); i++) {
        for (int j = 0; j < pheromoneMatrix[0].size(); j++) {
            std::cout << std::setw(10) << pheromoneMatrix[i][j];
        }
        std::cout << std::endl;
    }

    for (std::vector<int> vertsPath : visitedVersAll) {
        for (int vert : vertsPath) {
            std::cout << std::setw(3) << vert;
        }
        std::cout << std::endl;
    }*/

    return 0;
}

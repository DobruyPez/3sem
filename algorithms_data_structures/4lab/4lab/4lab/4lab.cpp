

// Метод треугольного оператора
//int* triangleOperator(int start, int end, int rowIndex) {
//    if (start < 0 || end < 0 || start >= numVertices || end >= numVertices ||
//        rowIndex < 0 || rowIndex >= numVertices) {
//        throw std::invalid_argument("Invalid vertex index");
//    }

//    int* results = new int[2];
//    int currentMinDistance = adjMatrix[start][end];
//    int intermediateVertex = -1;  // Изменено на -1 для единообразия с "отсутствием улучшений"

//    // Проверяем, может ли вершина в rowIndex улучшить путь от start к end
//    if (adjMatrix[start][rowIndex] != INF &&
//        adjMatrix[rowIndex][end] != INF) {

//        long long newDistance = static_cast<long long>(adjMatrix[start][rowIndex]) + adjMatrix[rowIndex][end];
//        if (newDistance < currentMinDistance) {
//            currentMinDistance = static_cast<int>(newDistance);
//            intermediateVertex = rowIndex;  // rowIndex используется как промежуточная вершина
//        }
//    }

//    if (intermediateVertex == -1) {
//        results[0] = -1;  // Возвращаем -1 если нет улучшения пути
//        results[1] = INF;
//    }
//    else {
//        results[0] = intermediateVertex;
//        results[1] = currentMinDistance;
//    }

//    return results;
//}

//// Метод для создания подматрицы путём удаления строки и столбца
//std::vector<std::vector<int>> createSubmatrix(int m) {
//    int dim = numVertices - 1;
//    std::vector<std::vector<int>> submatrix(dim, std::vector<int>(dim, INF));

//    // Переписываем элементы, исключая строку и столбец m
//    for (int i = 0, sub_i = 0; i < numVertices; ++i) {
//        if (i == m) continue;  // Пропускаем строку m

//        for (int j = 0, sub_j = 0; j < numVertices; ++j) {
//            if (j == m) continue;  // Пропускаем столбец m

//            // Копируем только значения, которые не равны INF
//            if (adjMatrix[i][j] != INF) {
//                submatrix[sub_i][sub_j] = adjMatrix[i][j];
//            }
//            else {
//                submatrix[sub_i][sub_j] = INF;
//            }
//            ++sub_j; // Увеличиваем индекс столбца подматрицы
//        }
//        ++sub_i; // Увеличиваем индекс строки подматрицы
//    }

//    return submatrix;
//}


//// Алгоритм Флойда-Уоршелла
//void FLAlgorithm1() {
//    FWMatrix = adjMatrix;
//    for (int m = 0; m < numVertices; ++m) {
//        std::vector<std::vector<int>> submatrix = createSubmatrix(m);
//        /*std::cout << "без строки и столбика " << m << std::endl;
//        std::cout << "до алгоритма submatrix:" << std::endl;
//        for (int i = 0; i < numVertices - 1; ++i) {
//            for (int j = 0; j < numVertices - 1; ++j) {
//                if (submatrix[i][j] == INF || submatrix[i][j] == 2147483647) {
//                    std::cout << "INF ";
//                }
//                else {
//                    std::cout << std::left << std::setw(3) << submatrix[i][j] << " ";
//                }
//            }
//            std::cout << std::endl;
//        }            
//        std::cout << "до алгоритма adjMatrix:" << std::endl;
//        for (int i = 0; i < numVertices; ++i) {
//            for (int j = 0; j < numVertices; j++) {
//                if (adjMatrix[i][j] == INF || adjMatrix[i][j] == 2147483647) {
//                    std::cout << "INF ";
//                }
//                else {
//                    std::cout << std::left << std::setw(3) << adjMatrix[i][j] << " ";
//                }
//            }
//            std::cout << std::endl;
//        }*/
//        for (int i = 0; i < numVertices - 1; ++i) {
//            for (int j = 0; j < numVertices - 1; ++j) {
//                // Проверка, что индексы i и j находятся в пределах массива
//                if (i < numVertices - 1 && j < numVertices - 1) {
//                    int* triangleoperator = triangleOperator(i, j, m);
//                    if (triangleoperator[0] != -1) {
//                        // Проверяем, что индексы находятся в пределах для записи
//                        if (i < vertexSequenceMatrix.size() && j < vertexSequenceMatrix[i].size()) {
//                            vertexSequenceMatrix[i][j] = triangleoperator[0];
//                            submatrix[i][j] = triangleoperator[1];
//                        }
//                    }
//                    delete[] triangleoperator;
//                }
//            }
//        }


//        /*std::cout << "после алгоритма submatrix:" << std::endl;
//        for (int i = 0; i < numVertices - 1; ++i) {
//            for (int j = 0; j < numVertices - 1; ++j) {
//                if (submatrix[i][j] == INF || submatrix[i][j] == 2147483647) {
//                    std::cout << "INF ";
//                }
//                else {
//                    std::cout << std::left << std::setw(3) << submatrix[i][j]  << " ";
//                }
//            }
//            std::cout << std::endl;
//        }*/

//        // Обновляем FWMatrix, исключая строку и столбец m
//        for (int i = 0; i < numVertices; ++i) { // Заменил на numVertices
//            for (int j = 0; j < numVertices; ++j) { // Заменил на numVertices
//                // Пропускаем строки и столбцы, индексированные m
//                if (i == m || j == m) {
//                    continue;
//                }
//                // Копируем значение из submatrix в FWMatrix
//                int submatrix_i = (i < m) ? i : (i - 1); // Уменьшаем индекс на 1, если i > m
//                int submatrix_j = (j < m) ? j : (j - 1); // Уменьшаем индекс на 1, если j > m

//                // Проверяем, что submatrix_i и submatrix_j находятся в пределах массива
//                if (submatrix_i >= 0 && submatrix_i < submatrix.size() && submatrix_j >= 0 && submatrix_j < submatrix[submatrix_i].size()) {
//                    FWMatrix[i][j] = submatrix[submatrix_i][submatrix_j];
//                }
//            }
//        }
//    }

//    // После завершения алгоритма выводим обновлённые значения
//    std::cout << "Матрица весов после алгоритма Флойда-Уоршелла я:" << std::endl;
//    printFWMatrix();
//}

#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <limits>
#include <queue>

class Graph {
private:
    std::vector<std::vector<int>> adjMatrix;            // Матрица смежности
    std::vector<std::vector<int>> vertexSequenceMatrix; // Матрица последовательности вершин
    std::vector<std::vector<int>> FWMatrix;             // Матрица для новый путей по алгоритму Флойда-Уоршелла до вершин
    int numVertices;                                    // Количество вершин
    const int INF = std::numeric_limits<int>::max();    // Специальное значение для отсутствия ребра

public:
    // Конструктор графа
    Graph(int vertices) : numVertices(vertices) {
        adjMatrix.resize(vertices, std::vector<int>(vertices, INF));  // Используем INF для отсутствующих рёбер
        vertexSequenceMatrix.resize(vertices, std::vector<int>(vertices));
        FWMatrix.resize(vertices, std::vector<int>(vertices));

        for (int i = 0; i < vertices; ++i) {
            adjMatrix[i][i] = 0;                        // Рёбра к самим себе имеют вес 0
            for (int j = 0; j < vertices; ++j) {
                vertexSequenceMatrix[i][j] = j;         // Инициализация последовательности вершин
            }
            vertexSequenceMatrix[i][i] = 0;             // Рёбра к самим себе имеют вес 0
        }
    }

    // Сеттер для FWMatrix вершин
    void setFWMatrix(int rowIndex, const std::vector<int>& rowData) {
        if (rowIndex < 0 || rowIndex >= numVertices) {
            throw std::out_of_range("Index out of range");
        }

        int colIndex = 0;

        // Populate the row with values from the vector
        for (; colIndex < rowData.size(); ++colIndex) {
            if (colIndex >= numVertices) {
                throw std::out_of_range("Too many columns in row data");
            }
            FWMatrix[rowIndex][colIndex] = rowData[colIndex];
        }

        // Fill the remaining columns with INF if fewer values were provided
        for (; colIndex < numVertices; ++colIndex) {
            FWMatrix[rowIndex][colIndex] = INF;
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

    // Алгоритм Флойда-Уоршелла
    void FLAlgorithm() {
        // Инициализируем матрицу FWMatrix значениями из adjMatrix

        for (int k = 0; k < numVertices; ++k) {
            for (int i = 0; i < numVertices; ++i) {
                for (int j = 0; j < numVertices; ++j) {
                    // Проверяем, что путь через промежуточную вершину k короче
                    if (adjMatrix[i][k] != INF && adjMatrix[k][j] != INF) {
                        int newDistance = adjMatrix[i][k] + adjMatrix[k][j];
                        if (newDistance < adjMatrix[i][j]) {
                            adjMatrix[i][j] = newDistance;
                            vertexSequenceMatrix[i][j] = k; // Обновляем последовательность вершин
                        }
                    }
                }
            }
        }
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

            // Рассматриваем всех соседей вершины u
            for (int v = 0; v < numVertices; ++v) {
                if (adjMatrix[u][v] != INF && !visited[v]) {  // Если есть ребро и вершина ещё не посещена
                    int newDist = dist[u] + adjMatrix[u][v];  // Рассчитываем новое расстояние
                    if (newDist < dist[v]) {                  // Если найденное расстояние меньше текущего
                        dist[v] = newDist;                    // Обновляем расстояние
                        pq.push({ newDist, v });              // Добавляем вершину в очередь
                    }
                }
            }
        }

        return dist;
    }

    // Вывод матрицы последовательности вершин
    void printVertMatrix() const {
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (i != j) {
                    std::cout << std::left << std::setw(3) << vertexSequenceMatrix[i][j] + 1 << " ";
                }
                else {
                    std::cout << std::left << std::setw(3) << vertexSequenceMatrix[i][j] << " ";
                }
            }
            std::cout << std::endl;
        }
    }
    
    // Вывод путя
    void printVertPath(int start, int end) const {
        int m = vertexSequenceMatrix[start][end];
        std::cout << start + 1 << ' ';
        while (m != end) {
            std::cout << m + 1 << ' ';
            m = vertexSequenceMatrix[m][end];
        }
        std::cout << end + 1 << ' ';
        std::cout << std::endl;

    }

    // Вывод матрицы Флойда-Уоршелла
    void printFWMatrix() const {
        for (int i = 0; i < numVertices; ++i) {
            for (int j = 0; j < numVertices; ++j) {
                if (FWMatrix[i][j] == INF) {
                    std::cout << "INF ";
                }
                else {
                    std::cout << std::left << std::setw(3) << FWMatrix[i][j] << " ";
                }
            }
            std::cout << std::endl;
        }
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
};

int main()
{
    setlocale(LC_ALL, "russian");
    // задаю граф
    Graph g(6);  

    g.addEdgeDirWeight(0, 1, 28);
    g.addEdgeDirWeight(0, 2, 21);
    g.addEdgeDirWeight(0, 3, 59);
    g.addEdgeDirWeight(0, 4, 12);
    g.addEdgeDirWeight(0, 5, 27);
    g.addEdgeDirWeight(1, 0, 7);
    g.addEdgeDirWeight(1, 2, 24);
    g.addEdgeDirWeight(1, 4, 21);
    g.addEdgeDirWeight(1, 5, 9);
    g.addEdgeDirWeight(2, 0, 9);
    g.addEdgeDirWeight(2, 1, 32);
    g.addEdgeDirWeight(2, 3, 13);
    g.addEdgeDirWeight(2, 4, 11);
    g.addEdgeDirWeight(3, 0, 8);
    g.addEdgeDirWeight(3, 2, 5);
    g.addEdgeDirWeight(3, 4, 16);
    g.addEdgeDirWeight(4, 0, 14);
    g.addEdgeDirWeight(4, 1, 13);
    g.addEdgeDirWeight(4, 2, 15);
    g.addEdgeDirWeight(4, 3, 10);
    g.addEdgeDirWeight(4, 5, 22);
    g.addEdgeDirWeight(5, 0, 15);
    g.addEdgeDirWeight(5, 1, 18);
    g.addEdgeDirWeight(5, 4, 6);



    std::cout << "Исходная матрица:" << std::endl;
    g.printMatrix();
    g.printList();

    std::cout << "Матрица весов после алгоритма дейкстры только для каждой вершины:" << std::endl;
    auto startDJ = std::chrono::high_resolution_clock::now();
    std::vector<int> dist;
    for (int i = 0; i < g.getNumVertices(); ++i) {
        dist = g.dijkstra(i);
        g.setFWMatrix(i, dist);
    }
    auto endDJ = std::chrono::high_resolution_clock::now();
    auto durationDJ = std::chrono::duration_cast<std::chrono::microseconds>(endDJ - startDJ);
    g.printFWMatrix();
    std::cout << "время работы алгоритма " << durationDJ.count() << " микросекунд" << std::endl;
    std::cout << "O для алгоритма O(V^3) = " << pow(g.getNumVertices(), 3) << " операций" << std::endl;


    auto startFL = std::chrono::high_resolution_clock::now();
    g.FLAlgorithm();
    auto endFL = std::chrono::high_resolution_clock::now();
    auto durationFL = std::chrono::duration_cast<std::chrono::microseconds>(endFL - startFL);
    std::cout << "Матрица весов после алгоритма Флойда-Уоршелла:" << std::endl;
    g.printMatrix();

    std::cout << "Матрица переходов после алгоритма:" << std::endl;
    g.printVertMatrix();
    std::cout << "время работы алгоритма " << durationFL.count() << " микросекунд" << std::endl;
    std::cout << "O для алгоритма O(V^3) = " << pow(g.getNumVertices(), 3) << " операций" << std::endl;

    int start, end;
    while (true) {
        std::cout << "Введите стартовую вершину:" << std::endl;
        std::cin >> start;
        start--;
        if (start < 0 || start >= g.getNumVertices()) {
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
        std::cout << "Введите конечную вершину:" << std::endl;
        std::cin >> end;
        end--;
        if (end < 0 || end >= g.getNumVertices()) {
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
        std::cout << "путь" << std::endl;
        g.printVertPath(start, end);
    }
}

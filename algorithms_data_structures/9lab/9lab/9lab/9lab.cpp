#include <iostream>
#include <unordered_set>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <chrono>

class Graph {
private:
    int numVertices;                                    // Количество вершин
    const int INF = std::numeric_limits<int>::max();    // Специальное значение для отсутствия ребра

public:
    std::vector<std::vector<int>> adjMatrix;            // Матрица смежности
    // Конструктор графа
    Graph(int vertices) : numVertices(vertices) {
        adjMatrix.resize(vertices, std::vector<int>(vertices, INF));  // Используем INF для отсутствующих рёбер

        for (int i = 0; i < vertices; ++i) {
            adjMatrix[i][i] = 0;                        // Рёбра к самим себе имеют вес 0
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

        // Если размерность переданной матрицы меньше, заполняем соответствующую подматрицу
        for (int i = 0; i < matrix.size(); ++i) {
            for (int j = 0; j < matrix[i].size(); ++j) {
                adjMatrix[i][j] = (matrix[i][j] == 0) ? INF : matrix[i][j];
            }
        }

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

    // Удаление ребра
    void removeEdge(int u, int v) {
        adjMatrix[u][v] = INF;
        adjMatrix[v][u] = INF;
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

            std::cout << std::setw(3) << i + 1 << " ";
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

struct Agent {
    int length;
    int weight = 0;
    int* chromosome;

    // Конструктор базовый
    Agent() {
        length = 0;
        chromosome = nullptr;
    }

    // Конструктор
    Agent(int len, int randParm) : length(len) {
        chromosome = new int[length];

        srand(static_cast<unsigned int>(time(0) + randParm));

        std::unordered_set<int> seen;
        for (int i = 0; i < length; i++) {
            int gene = rand() % length;
            while (seen.find(gene) != seen.end()) {
                gene = rand() % length;
            }
            chromosome[i] = gene;
            seen.insert(gene);
        }
    }

    // Конструктор копирования
    Agent(const Agent& other) : length(other.length) {
        chromosome = new int[length];
        for (int i = 0; i < length; ++i) {
            chromosome[i] = other.chromosome[i];
        }
        weight = other.weight;
    }

    // Оператор присваивания
    Agent& operator=(const Agent& other) {
        if (this == &other) {
            return *this; // предотвращаем самоприсваивание
        }

        delete[] chromosome; // освобождаем старую память

        length = other.length;
        chromosome = new int[length];
        for (int i = 0; i < length; ++i) {
            chromosome[i] = other.chromosome[i];
        }
        weight = other.weight;

        return *this;
    }

    int getWeight(const std::vector<std::vector<int>>& matrix) {
        int sum = 0;
        int prev = chromosome[0], next = chromosome[1];
        for (int i = 1; i < length; ++i) {
            if(i != 1) prev = next;
            next = chromosome[i];
            sum += matrix[prev][next];
        }
        //sum += matrix[next][chromosome[0]];
        return sum;
    }


    ~Agent() {
        delete[] chromosome;
    }

    void print() const {
        for (int i = 0; i < length; ++i) {
            std::cout << chromosome[i] << " ";
        }
        std::cout << std::endl;
    }
};

int* mutation(int xr[8], int perc) {
    static int xrResult[8];

    for (int i = 0; i < 8; ++i) {
        xrResult[i] = xr[i];
    }

    srand(static_cast<unsigned int>(time(0)));
    int randomChance = rand() % 100;

    if (randomChance < perc) {
        int index1 = rand() % 8;
        int index2 = rand() % 8;

        while (index1 == index2) {
            index2 = rand() % 8;
        }

        int temp = xrResult[index1];
        xrResult[index1] = xrResult[index2];
        xrResult[index2] = temp;
    }

    return xrResult;
}

int* createChild(int xrP[8], int xrM[8], int bord) {
    static int xrResult[8];
    std::unordered_set<int> seen;

    for (int i = 0; i < bord; ++i) {
        xrResult[i] = xrP[i];
        seen.insert(xrResult[i]);
    }

    for (int i = bord; i < 8; ++i) {
        int val = xrM[i];

        if (seen.find(val) != seen.end()) {
            int j = 0;
            while (seen.find(xrM[j]) != seen.end() && j < 8) {
                j++;
            }
            val = xrM[j];
        }

        xrResult[i] = val;
        seen.insert(xrResult[i]);
    }

    return xrResult;
}

void updateAdjacencyMatrix(std::vector<std::vector<int>>& matrix) {
    std::unordered_set<int> seen;
    int nextUnique = 1;

    int rows = matrix.size();
    int cols = matrix[0].size();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (seen.find(matrix[i][j]) != seen.end() && matrix[i][j] != 0) {
                while (seen.find(nextUnique) != seen.end()) {
                    ++nextUnique;
                }
                matrix[i][j] = nextUnique;
                seen.insert(nextUnique);
            }
            else {
                seen.insert(matrix[i][j]);
            }
        }
    }
}


int main() {
    setlocale(LC_ALL, "rus");
    Graph graph(1000);
    const int INF = 4096;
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

    //updateAdjacencyMatrix(adjacencyMatrix);
    graph.setAdjMatrixNotWeighted(adjacencyMatrix);
    graph.printMatrix();

    std::vector<Agent> agents;
    int populationSize = 10; 
    int generations = 100;   
    int mutationChance = 30; 

    char isKnot;
    int first, second, weight = 0;
    while (true) {
        // Блок модификации графа
        while (true) {
            std::cout << "Хотите добавить/изменить вершину?(y|n)" << std::endl;
            std::cin >> isKnot;
            if (isKnot == 'y' || isKnot == 'Y') {
                std::cout << "Введите номер начальной вершины" << std::endl;
                std::cin >> first;
                std::cout << "Введите номер конечной вершины" << std::endl;
                std::cin >> second;
                std::cout << "Введите вес вершины. Учтите, что при игнорировании или введении 0 путь не будет создан или пропадет" << std::endl;
                std::cin >> weight;

                graph.addEdgeDirWeight(first, second, weight);
                graph.printMatrix();
            }
            else if (isKnot == 'n' || isKnot == 'N') std::cout << "ok:)\n";
            else {
                std::cout << "Вы ввели не ту букву:\\ \n" << std::endl;
            }
            std::cin.clear(); 
            std::cin.ignore(32767, '\n'); 

            std::cout << "Хотите удалить вершину?(y|n)" << std::endl;
            std::cin >> isKnot;
            if (isKnot == 'y' || isKnot == 'Y') {
                int first, second, weight = 0;
                std::cout << "Введите номер вершины для удаления" << std::endl;
                std::cin >> first;
                graph.removeKnot(first);
                graph.printMatrix();
                            }
            else if (isKnot == 'n' || isKnot == 'N') std::cout << "ok:)\n";
            else {
                std::cout << "Вы ввели не ту букву:\\ \n" << std::endl;
            }
            std::cin.clear(); 
            std::cin.ignore(32767, '\n'); 


            std::cout << "Хотите продолжить изменине графа?(y|n)" << std::endl;
            std::cin >> isKnot;
            if(isKnot == 'y' || isKnot == 'Y') {
                std::cout << "ok:)\n";
                continue;
            }
            else if (isKnot == 'n' || isKnot == 'N') {
                std::cout << "ok:)\n";
                break;
            }
            else {
                std::cout << "Вы ввели не ту букву:\\ \n" << std::endl;
            }
        }

        std::cout << "Введите размер популяции:" << std::endl;
        std::cin >> populationSize;
        if (std::cin.fail() || populationSize < 0 || populationSize > 10000) {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear(); // Сбрасываем флаг ошибки
            std::cin.ignore(32767, '\n'); // Очищаем ввод
            continue;
        }

        std::cout << "Введите количество поколений:" << std::endl;
        std::cin >> generations;
        if (std::cin.fail() || generations < 0 || generations >= 50000) {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }

        std::cout << "Введите вероятность мутации:" << std::endl;
        std::cin >> mutationChance;
        if (std::cin.fail() || mutationChance < 0 || mutationChance > 100) {
            std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
            std::cin.clear();
            std::cin.ignore(32767, '\n');
            continue;
        }

        // Создание начальной популяции агентов
        for (int i = 0; i < populationSize; ++i) {
            Agent agent(8, i);
            agent.weight = agent.getWeight(graph.getAdjMatrix());
            agents.push_back(agent);
        }

        auto start = std::chrono::high_resolution_clock::now();
        for (int generation = 0; generation < generations; ++generation) {
            std::sort(agents.begin(), agents.end(), [](const Agent& a, const Agent& b) {
                return a.weight < b.weight;
                });

            std::cout << "\nPopulation " << generation + 1 << ":\n";
            /*std::cout << "Before mutation" << ":\n";
            std::cout << "Agents " << ":\n";
            for (int i = 0; i < populationSize; i++) {
                std::cout << " agent " << i << ' ' << agents[i].weight << ' ';
                for (int j = 0; j < agents[i].length; j++) {
                    std::cout << agents[i].chromosome[j] << ',';
                }
            }*/

            std::cout << "Minimal tour: ";
            for (int i = 0; i < 8; ++i) {
                std::cout << agents[0].chromosome[i] << " "; 
            }
            std::cout << "\nRoute length: " << agents[0].weight << std::endl;

            std::vector<Agent> newGeneration;
            for (int i = 0; i < populationSize - 1/*/ 2*/; ++i) {
                const Agent& parent1 = agents[i];
                const Agent& parent2 = agents[(i + 1) % populationSize];

                int bord = 4; 
                int* childChromosome = createChild(parent1.chromosome, parent2.chromosome, bord);

                childChromosome = mutation(childChromosome, mutationChance);

                Agent child(8, 0);
                for (int j = 0; j < 8; ++j) {
                    child.chromosome[j] = childChromosome[j];
                }
                child.weight = child.getWeight(graph.getAdjMatrix());

                newGeneration.push_back(child);
            }

            // Обновляем популяцию: оставляем лучших из текущего поколения и добавляем новых
            agents.insert(agents.end(), newGeneration.begin(), newGeneration.end());
            std::sort(agents.begin(), agents.end(), [](const Agent& a, const Agent& b) {
                return a.weight < b.weight;
                });
            agents.resize(populationSize); // Убираем лишних агентов

            //std::cout << "After mutation and sorting and deleting" << ":\n";
            //std::cout << "Agents " << ":\n";
            //for (int i = 0; i < populationSize /*+ 2*/; i++) {
            //    std::cout << " agent " << i << ' ' << agents[i].weight << ' ';
            //    for (int j = 0; j < agents[i].length; j++) {
            //        std::cout << agents[i].chromosome[j] << ',';
            //    }
            //}
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << "Время выполнения: " << duration.count() << " микросекунд" /*<< std::endl*/;
        break;
    }

    std::cout << std::endl;

    return 0;
}

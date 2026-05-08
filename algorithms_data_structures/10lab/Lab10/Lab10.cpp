#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <iomanip>

using namespace std;

struct NODE {
	vector<float> distances;
	vector<float> feramons;
	vector<float> chances;
};

struct Ant {
	vector<int> Path;
	int PathLength;
};

void CalculateChances(vector<NODE>& graph, int n, float alfa, float beta) {
	vector<float> summ;
	summ.resize(n);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			summ[i] += pow(graph[i].distances[j], beta) * pow(graph[i].feramons[j], alfa);
		}
	}
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (i != j) {
				graph[i].chances[j] = (pow(graph[i].distances[j], beta) * pow(graph[i].feramons[j], alfa)) / summ[i];
			}
			else graph[i].chances[j] = 0;
		}
	}
}

void UpdatePheromones(vector<NODE>& graph, vector<Ant>& ants, float evaporationRate, int n, float alfa, float beta) {
	for (auto& node : graph) {
		for (auto& pheromone : node.feramons) {
			pheromone *= (1 - evaporationRate);
		}
	}

	for (const auto& ant : ants) {
		float contribution = 1.0 / ant.PathLength; 
		for (int i = 0; i < ant.Path.size() - 1; i++) {
			int from = ant.Path[i];
			int to = ant.Path[i + 1];
			graph[from].feramons[to] += contribution;
		}
	}
	CalculateChances(graph, n, alfa, beta);
}

void Iteration(vector<NODE>& graph, int n, float alfa, float beta, const vector<vector<int>>& graphDistances) {
	vector<Ant> ants(n);
	float bestPathLength = numeric_limits<float>::max();
	int bestAntIndex = -1;

	for (int k = 0; k < n; k++) {
		ants[k].Path.clear();
		ants[k].PathLength = 0.0;

		int currentCity = k;
		ants[k].Path.push_back(currentCity);

		vector<bool> visited(n, false);
		visited[currentCity] = true;
		float minusrand = 0;

		for (int step = 1; step < n; step++) {
			CalculateChances(graph, n, alfa, beta);
			float randomValue = static_cast<float>(rand()) / RAND_MAX; // Генерация случайного числа от 0 до 1
			float cumulativeChance = 0.0;
			int nextCity = -1;

			// Выбор следующего города
			for (int j = 0; j < n; j++) {
				if (!visited[j]) {
					cumulativeChance += graph[currentCity].chances[j];
					if (cumulativeChance >= randomValue - minusrand) {
						minusrand += cumulativeChance;
						nextCity = j;
						break;
					}
				}
			}

			// Если найден следующий город, добавляем его в путь
			if (nextCity != -1) {
				ants[k].Path.push_back(nextCity);
				ants[k].PathLength += graphDistances[currentCity][nextCity];
				visited[nextCity] = true;
				currentCity = nextCity;
			}
		}

		// Сохранение лучшего пути
		if (ants[k].PathLength < bestPathLength ) {
			bestPathLength = ants[k].PathLength;
			bestAntIndex = k;
		}
	}

	UpdatePheromones(graph, ants, 0.2, n, alfa, beta); // Обновление феромонов после итерации

	cout << "Лучший путь: ";
	for (int city : ants[bestAntIndex].Path) {
		cout << city + 1 << " "; // +1 для удобства вывода
	}
	cout << "Длина пути: " << ants[bestAntIndex].PathLength << endl;
}

int main() {
	setlocale(LC_ALL, "rus");
	int n;
	cout << "Введите количество городов: "; cin >> n;
	vector<vector<int>> graph;
	graph.resize(n);
	for (int i = 0; i < n; i++)
		graph[i].resize(n);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (i != j) {
				cout << "Введите расстояние от города " << i + 1 << " до города " << j + 1 << ": ";
				cin >> graph[i][j];
			}
			else graph[i][j] = INFINITY;
		}
	}

	cout << "Получившейся граф: " << endl;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cout << setw(10) << graph[i][j] << " ";
		};
		cout << endl;
	};

	float startFer;

	float alpha;
	float beta;
	while (true) {
		cout << "Введите начальное количество ферамона на путях(0.0 - 1.0): "; cin >> startFer;
		if (std::cin.fail() || startFer < 0 || startFer > 1) {
			std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
			std::cin.clear(); // Сбрасываем флаг ошибки
			std::cin.ignore(32767, '\n'); // Очищаем ввод
			continue;
		}
		cout << "Введите значение Alfa: "; cin >> alpha;
		if (std::cin.fail() || alpha < 0) {
			std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
			std::cin.clear(); // Сбрасываем флаг ошибки
			std::cin.ignore(32767, '\n'); // Очищаем ввод
			continue;
		}
		cout << "Введите значение Beta: "; cin >> beta;
		if (std::cin.fail() || beta < 0) {
			std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
			std::cin.clear(); // Сбрасываем флаг ошибки
			std::cin.ignore(32767, '\n'); // Очищаем ввод
			continue;
		}
		break;
	}

	vector<NODE> secondGraph;
	secondGraph.resize(n);
	for (int i = 0; i < n; i++) {
		secondGraph[i].feramons.resize(n);
		secondGraph[i].distances.resize(n);
		secondGraph[i].chances.resize(n);
	}

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			secondGraph[i].feramons[j] = startFer;
			if (i != j) {
				secondGraph[i].distances[j] = startFer / graph[i][j];
			}
			else secondGraph[i].distances[j] = 0;
		}
	}
	
	int iteratins;
	while (true) {
		cout << "Введите количество итерайций: "; cin >> iteratins;
		if (std::cin.fail() || iteratins < 0) {
			std::cout << "Данные введены неверно, попробуйте ещё раз\n" << std::endl;
			std::cin.clear(); // Сбрасываем флаг ошибки
			std::cin.ignore(32767, '\n'); // Очищаем ввод
			continue;
		}
		break;
	}

	CalculateChances(secondGraph, n, alpha, beta);
	for (int i = 0; i < iteratins; i++) {
		cout << "Итерация " << i + 1 << ": ";
		Iteration(secondGraph, n, alpha, beta, graph);
	}

	cout << "\nМатрица вероятностей после всех итераций:" << endl;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cout << setw(10) << fixed << setprecision(4) << secondGraph[i].chances[j] << " ";
		}
		cout << endl;
	}

	cout << "\nМатрица феромонов после всех итераций:" << endl;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cout << setw(10) << fixed << setprecision(4) << secondGraph[i].feramons[j] << " ";
		}
		cout << endl;
	}

	cout << "\nМатрица расстояний (веса путей):" << endl;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			cout << setw(10) << fixed << setprecision(4) << secondGraph[i].distances[j] << " ";
		}
		cout << endl;
	}

	return 0;
}

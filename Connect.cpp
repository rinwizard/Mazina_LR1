#include "Connect.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include "Pipe.h"
#include "unordered_set"

std::unordered_map<int, std::unordered_set<int>> Connect::matrix = {};


void Connect::topological_sort() {
	std::vector<std::vector<int>> g;     // граф
	std::vector<bool> used;         // флаг посещения
	std::vector<int> order;       // итоговый порядок

	void dfs(int v) {
		used[v] = true;

		for (int to : g[v]) {
			if (!used[to]) {
				dfs(to);
			}
		}
		order.push_back(v);    // добавляем после обработки всех "детей"
	}

	std::vector<int> top_sort(int n) { // n — количество вершин
		used.assign(n, false); // обнуляем массив посещений
		order.clear();

		for (int v = 0; v < n; v++) {   // для каждой вершины
			if (!used[v])               // если ещё не посещена
				dfs(v);                 // запускаем обход в глубину
		}

		reverse(order.begin(), order.end()); // разворачиваем и получаем результат
		return order;
	}
}

void Connect::make_a_connection(int from_id, int to_id, int diameter, std::unordered_map<int, Pipe>& pipes) {
	
	Connect::matrix[from_id].push_back(to_id);
}

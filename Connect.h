#pragma once
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>


class Connect
{
	//std::vector<int> go_out;
	//std::vector<int> go_to;
	static std::unordered_map<int, std::vector<int>> matrix;
public:
	Connect();
	static void topological_sort();
	static bool check_cycle();
	void make_a_connection(int from, int to, int diameter, std::unordered_map<int, Pipe>& pipes);
};
#include "Pipe.h"
#include "utils.h"

#include <cmath>
#include <iostream>
#include <fstream>

int Pipe::MaxID = 0;

Pipe::Pipe() {
	id = ++MaxID;
	name = "";
	length = 0;
	diameter = 0.0; // can be 500, 700, 1000, 1400 meters
	in_repair = false;
	goes_in = -1;
	goes_out = -1;
}


int Pipe::GetMaxId()
{
	return MaxID;
}

void Pipe::SetMaxId(const std::unordered_map<int, Pipe>& pipes)
{
	MaxID = 0;
	for (auto& [id, p] : pipes)
		if (id > MaxID)
			MaxID = id;
}

std::string Pipe::GetName() const {
	return name;
}

int Pipe::GetId() const{
	return id;
}

int Pipe::GetGoesIn() const{
	return goes_in;
}

int Pipe::GetGoesOut() const{
	return goes_out;
}

bool Pipe::GetAvailability() const {
	return goes_in == -1;
}

bool Pipe::GetStatus() const {
	return in_repair;
}

void Pipe::RedactPipe()
{
	in_repair = !in_repair;
}

int Pipe::GetDiameter() const
{
	return diameter;
}

void Pipe::ConnectPipe(int CS_id_IN, int CS_id_OUT)
{
	goes_in = CS_id_IN;
	goes_out = CS_id_OUT;
}

std::istream& operator >> (std::istream& in, Pipe& p)
{
	std::string name = GetString("Enter Pipe's name: ");
	p.name = name;
	p.length = GetCorrectNumber(0, 10000, "Enter Pipe's length: ");

	int diameter = 0;
	while (true)
	{
		std::cout << "Enter diameter (500, 700, 1000, 1400): " << std::endl;
		std::cin >> diameter;
		if (diameter != 500 and diameter != 700 and diameter != 1000 and diameter != 1400)
			std::cout << "Wrong diameter. Try again." << std::endl;
		else { break; }
	}
	std::cerr << diameter;
	p.diameter = diameter;
	p.in_repair = false;
	return in;
}


std::ostream& operator << (std::ostream& out, const Pipe& p)
{
	out << "\nPipe id: " << p.id << "\n"
		<< "Name: " << p.name << '\n'
		<< "Pipe's Length: " << p.length << "\n"
		<< "Pipe's Diameter: " << p.diameter << "\n"
		<< "Pipe's Status (1 - in repair, 0 - not): " << p.in_repair << "\n"
		<< std::endl;
	return out;
}


std::ifstream& operator>>(std::ifstream& fin, Pipe& p)
{
	fin >> p.id;
	fin >> std::ws;
	std::getline(fin, p.name);

	fin >> p.length >> p.diameter >> p.in_repair;
	return fin;
}

std::ofstream& operator<<(std::ofstream& fout, const Pipe& p)
{
	fout << p.id << std::endl 
		<< p.name << std::endl 
		<< p.length << std::endl
		<< p.diameter << std::endl 
		<< p.in_repair << std::endl;
	return fout;
}

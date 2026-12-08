#pragma once
#include "Dog.h"
#include <vector>
#include <string>

class AdoptionList
{
protected:
	std::vector<Dog> dogs;
	std::string filename;

public:
	AdoptionList(std::string filename) : filename(filename) {}

	virtual ~AdoptionList() = default;

	void add(const Dog& d)
	{
		dogs.push_back(d);
		writeToFile();
	}

	std::vector<Dog> getAll() const{
		return dogs;
	}

	virtual void writeToFile() = 0;
	virtual void displayList() = 0;
};

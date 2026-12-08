#pragma once
#include <vector>
#include "Dog.h"
#include <string>

class Repository
{
public:
	virtual ~Repository() = default;
	virtual void add(Dog d) = 0;
	virtual void remove(int index) = 0;
	virtual void update(int index, Dog newDog) = 0;
	virtual std::vector<Dog> getAll() const = 0;
	virtual int findByPhoto(std::string photo) const = 0;

};

#include "Dog.h"
using namespace std;

Dog::Dog(string breed, string name, int age, string photo)
{
	this->breed = breed;
	this->name = name;
	this->age = age;
	this->photograph = photo;
}

string Dog::getBreed() const
{
	return this->breed;
}
string Dog::getName() const
{
	return this->name;
}
int Dog::getAge() const
{
	return this->age;
}
string Dog::getPhotograph() const
{
	return this->photograph;
}

void Dog::setBreed(string newBreed)
{
	this->breed = newBreed;
}
void Dog::setName(string newName)
{
	this->name = newName;
}
void Dog::setAge(int newAge)
{
	this->age = newAge;
}
void Dog::setPhotograph(string newPhoto)
{
	this->photograph = newPhoto;
}

istream& operator>>(istream& in, Dog& d)
{
	string ageStr;
	getline(in, d.breed, ',');
	if (d.breed.empty()) return in;
	getline(in, d.name, ',');
	getline(in, ageStr, ',');
	getline(in, d.photograph, '\n');

	d.age = stoi(ageStr);
	return in;
}
ostream& operator<<(ostream& out, const Dog& d)
{
	out << d.breed << "," << d.name << "," << d.age << "," << d.photograph << "\n";
	return out;
}


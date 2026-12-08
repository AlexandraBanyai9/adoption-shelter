#pragma once
#include <string>
#include <iostream>

class Dog
{
private:
	std::string breed;
	std::string name;
	int age;
	std::string photograph;

public:
	// Default constructor. Creates an empty Dog with empty strings and age 0.
	// Pre: -
	// Post: Dog object created with breed="", name="", age=0, photograph=""
	Dog() : breed(""), name(""), age(0), photograph("") {}
	Dog(std::string breed, std::string name, int age, std::string photo);

	// Returns the breed of the dog.
	// Pre: -
	// Post: returns breed (non-empty string for valid dogs)
	std::string getBreed() const;

	// Returns the name of the dog.
	// Pre: -
	// Post: returns name (non-empty string for valid dogs)
	std::string getName() const;

	// Returns the age of the dog.
	// Pre: -
	// Post: returns age >= 0 for valid dogs
	int getAge() const;

	// Returns the photograph URL of the dog.
	// Pre: -
	// Post: returns photograph (non-empty string for valid dogs)
	std::string getPhotograph() const;

	// Sets the breed of the dog.
	// Pre: -
	// Post: breed is updated to newBreed
	void setBreed(std::string newBreed);
	// Sets the name of the dog.
	// Pre: -
	// Post: name is updated to newName
	void setName(std::string newName);

	// Sets the age of the dog.
	// Pre: -
	// Post: age is updated to newAge
	void setAge(int newAge);

	// Sets the photograph URL of the dog.
	// Pre: -
	// Post: photograph is updated to newPhoto
	void setPhotograph(std::string newPhoto);

	friend std::istream& operator>>(std::istream& in, Dog& d);
	friend std::ostream& operator<<(std::ostream& out, const Dog& d);

};
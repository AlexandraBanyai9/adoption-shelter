#pragma once
#include "Repository.h"
#include "AdoptionList.h"
#include "Action.h"
#include "Observer.h"
#include <stack>

class Service : public Subject
{
private:
	//Repository repo;
	//std::vector<Dog> adoption;

	Repository* repo;
	AdoptionList* adoption;

	std::stack<std::unique_ptr<Action>> undoStack;
	std::stack<std::unique_ptr<Action>> redoStack;

public:
	// Constructor. Initializes the service with 10 predefined dogs.
	// Pre: -
	// Post: repository contains 10 dogs
	Service(Repository* repo, AdoptionList* adoptionList);

	void undo();
	void redo();

	// Adds a new dog to the repository after validation.
	// Pre: breed, name, photo are non-empty strings, age >= 0, photo is unique
	// Post: dog added to repository
	//       throws invalid_argument if any field is invalid
	//       throws invalid_argument if a dog with the same photo already exists
	void add(std::string breed, std::string name, int age, std::string photo);

	// Removes the dog with the given photograph URL.
	// Pre: photo is a non-empty string
	// Post: dog with matching photo removed from repository
	//       throws invalid_argument if no dog with that photo exists
	void remove(std::string photo);

	// Updates the dog with the given photograph URL with new data.
	// Pre: photo identifies an existing dog, new fields are valid
	// Post: dog with matching photo replaced with new data
	//       throws invalid_argument if no dog with that photo exists
	void update(std::string photo, std::string newBreed, std::string newName, int newAge, std::string newPhoto);

	// Returns all dogs in the repository.
	// Pre: -
	// Post: returns a DynamicVector containing all dogs
	std::vector<Dog> getAll() const;

	// Returns all dogs with the given name.
	// Pre: -
	// Post: if name is empty, returns all dogs
	//       otherwise returns only dogs whose name matches exactly
	std::vector<Dog> getByName(std::string name) const;

	// Updates the adoption list .
	// Pre: photo identifies an existing dog
	// Post: dog added to the list   
	void adopt(std::string photo);

	// Returns all dogs that have been adopted.
	// Pre: 
	// Post: 
	std::vector<Dog> getAdoptionList() const;

	// Returns all dogs that have a given breed and an age bellow a given age. 
	// Pre: age non-negative
	// Post: list built   
	std::vector<Dog> getByBreedAndAge(std::string breed, int age) const;

	void openAdoptionFile() const;

	void saveAndOpenCSV();
	void saveAndOpenHTML();
};
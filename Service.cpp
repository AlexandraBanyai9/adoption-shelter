#include "Service.h"
#include "Exceptions.h"
#include "Validator.h"
#include "CSV.h"
#include "HTML.h"
#include <string>
#include <stdexcept>
#include <algorithm>
#include <iterator>
#include "AddAction.h"
#include "UpdateAction.h"
#include "RemoveAction.h"
using namespace std;

Service::Service(Repository* repo, AdoptionList* adoptionList) : repo(repo), adoption(adoptionList)
{
	if (repo->getAll().size() == 0)
	{
		repo->add(Dog("Labrador", "Rex", 3, "https://placedog.net/400/300?id=1"));
		repo->add(Dog("Poodle", "Bella", 2, "https://placedog.net/400/300?id=2"));
		repo->add(Dog("German Shepherd", "Max", 5, "https://placedog.net/400/300?id=3"));
		repo->add(Dog("Labrador", "Bella", 4, "https://placedog.net/400/300?id=4"));
		repo->add(Dog("Beagle", "Charlie", 1, "https://placedog.net/400/300?id=5"));
		repo->add(Dog("Poodle", "Luna", 3, "https://placedog.net/400/300?id=6"));
		repo->add(Dog("Bulldog", "Rex", 6, "https://placedog.net/400/300?id=7"));
		repo->add(Dog("Husky", "Milo", 2, "https://placedog.net/400/300?id=8"));
		repo->add(Dog("Golden Retriever", "Daisy", 4, "https://placedog.net/400/300?id=9"));
		repo->add(Dog("Beagle", "Rocky", 1, "https://placedog.net/400/300?id=10"));
	}
}


void Service::add(string breed, string name, int age, string photo)
{
	Dog newDog(breed, name, age, photo);
	DogValidator::validate(newDog);

	if (repo->findByPhoto(photo) != -1)
		throw ServiceException("Dog already exists!");

	repo->add(newDog);

	undoStack.push(make_unique<AddAction>(repo, newDog));
	while (!redoStack.empty())
		redoStack.pop();
}

void Service::remove(string photo)
{
	int index = repo->findByPhoto(photo);
	if (index == -1)
		throw ServiceException("Dog not found!");

	Dog removedDog = repo->getAll()[index];
	repo->remove(index);

	undoStack.push(make_unique<RemoveAction>(repo, removedDog, index));
	while (!redoStack.empty())
		redoStack.pop();
}

void Service::update(string photo, string newBreed, string newName, int newAge, string newPhoto)
{
	int index = repo->findByPhoto(photo);
	if (index == -1)
		throw ServiceException("Dog not found!");

	Dog newDog(newBreed, newName, newAge, newPhoto);
	DogValidator::validate(newDog);

	Dog oldDog = repo->getAll()[index];
	repo->update(index, newDog);

	undoStack.push(make_unique<UpdateAction>(repo, oldDog, newDog));
	while (!redoStack.empty())
		redoStack.pop();
}

vector<Dog> Service::getAll() const
{
	return repo->getAll();
}

vector<Dog> Service::getByName(std::string name) const
{
	vector<Dog> all = getAll();
	if (name == "")
		return all;

	vector<Dog> result;

	copy_if(all.begin(), all.end(), back_inserter(result), [&](const Dog& d){
		return d.getName() == name;
	});

	return result;
}

void Service::adopt(string photo)
{
	int i = repo->findByPhoto(photo);
	if (i == -1)
		throw ServiceException("Dog doesn't exist!");

	vector<Dog> all = getAll();
	
	vector<Dog> currentAdoptions = adoption->getAll();
	auto it = find_if(currentAdoptions.begin(), currentAdoptions.end(), [&](const Dog& d) {
		return d.getPhotograph() == photo;
	});
	if(it != currentAdoptions.end())
		throw ServiceException("Dog already added to adoption list");

	adoption->add(all[i]);


	this->notify();
}

vector<Dog> Service::getAdoptionList() const
{
	return adoption->getAll();
}

vector<Dog> Service::getByBreedAndAge(string breed, int age) const
{
	if (age < 0) {
		throw ValidationException("Age cannot be negative!");
	}

	vector<Dog> all = getAll();
	vector<Dog> result;
	
	copy_if(all.begin(), all.end(), back_inserter(result), [&](const Dog& d) {
		return (breed == "" || d.getBreed() == breed) && d.getAge() < age;
		});

	return result;
}

void Service::openAdoptionFile() const
{
	adoption->displayList();
}

void Service::saveAndOpenCSV() {
	CSVAdoptionList tempCSV("AdoptionList.csv");

	for (auto& dog : this->adoption->getAll()) {
		tempCSV.add(dog);
	}

	tempCSV.writeToFile(); 
	tempCSV.displayList(); 
}

void Service::saveAndOpenHTML() {
	HTMLAdoptionList tempHTML("AdoptionList.html");

	for (auto& dog : this->adoption->getAll()) {
		tempHTML.add(dog);
	}

	tempHTML.writeToFile();
	tempHTML.displayList(); 
}


void Service::undo()
{
	if (undoStack.empty())
		throw ServiceException("Nothing to undo!");

	auto action = move(undoStack.top());
	undoStack.pop();
	action->executeUndo();
	redoStack.push(move(action));
}

void Service::redo()
{
	if (redoStack.empty())
		throw ServiceException("Nothing to redo!");

	auto action = move(redoStack.top());
	redoStack.pop();
	action->executeRedo();
	undoStack.push(move(action));
}
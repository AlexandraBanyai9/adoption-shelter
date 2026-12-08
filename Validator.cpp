// DogValidator.cpp
#include "Validator.h"
#include "Exceptions.h"
using namespace std;

void DogValidator::validate(const Dog& d) {
    string errors = "";
    if (d.getBreed().empty()) {
        errors += "Breed cannot be empty!\n";
    }
    if (d.getName().empty()) {
        errors += "Name cannot be empty!\n";
    }
    if (d.getAge() < 0) {
        errors += "Age cannot be a negative number!\n";
    }
    if (d.getPhotograph().empty()) {
        errors += "Photograph link cannot be empty!\n";
    }

    if (!errors.empty()) {
        throw ValidationException(errors);
    }
}

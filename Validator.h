// DogValidator.h
#pragma once
#include "Dog.h"

class DogValidator {
public:
    // throw ValidationException if a field is invalid
    static void validate(const Dog& d);
};

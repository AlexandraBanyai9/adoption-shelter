#pragma once
#include "AdoptionList.h"

class HTMLAdoptionList : public AdoptionList {
public:
    HTMLAdoptionList(std::string filename) : AdoptionList(filename) {}

    void writeToFile() override;
    void displayList() override;
};


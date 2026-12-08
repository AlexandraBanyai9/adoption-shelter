#pragma once
#include "AdoptionList.h"

class CSVAdoptionList : public AdoptionList {
public:
    CSVAdoptionList(std::string filename) : AdoptionList(filename) {}

    void writeToFile() override;
    void displayList() override;
};


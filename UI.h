#pragma once
#include "Service.h"

class UI
{
private:
    Service& srv;

public:
    UI(Service& srv);
    void run();

private:
    int readInt(std::string prompt);

    void adminMenu();
    void addDog();
    void removeDog();
    void updateDog();
    void printAllDogs();

    void userMenu();
    void browseDogs(std::vector<Dog> list);
    void displayAdoptions();
};
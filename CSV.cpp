#include "CSV.h"
#include <fstream>
#include <windows.h> 
using namespace std;

void CSVAdoptionList::writeToFile() {
    ofstream f(filename);
    for (const auto& d : dogs) {
        f << d.getBreed() << "," << d.getName() << "," << d.getAge() << "," << d.getPhotograph() << "\n";
    }
}

void CSVAdoptionList::displayList() {
    ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWNORMAL);
}

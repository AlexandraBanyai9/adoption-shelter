#include "HTML.h"
#include <fstream>
#include <windows.h>
using namespace std;

void HTMLAdoptionList::writeToFile() {
    ofstream f(filename);
    f << "<!DOCTYPE html>\n<html>\n<head><title>Adoption List</title></head>\n<body>\n";
    f << "<table border=\"1\">\n";
    f << "<tr><td>Breed</td><td>Name</td><td>Age</td><td>Photograph</td></tr>\n";

    for (const auto& d : dogs) {
        f << "<tr>";
        f << "<td>" << d.getBreed() << "</td>";
        f << "<td>" << d.getName() << "</td>";
        f << "<td>" << d.getAge() << "</td>";
        f << "<td><a href=\"" << d.getPhotograph() << "\">Link</a></td>";
        f << "</tr>\n";
    }

    f << "</table>\n</body>\n</html>\n";
}

void HTMLAdoptionList::displayList() {
    ShellExecuteA(NULL, "open", filename.c_str(), NULL, NULL, SW_SHOWNORMAL);
}

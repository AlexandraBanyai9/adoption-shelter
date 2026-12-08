#include <QApplication>
#include "QtStartWindow.h" 
#include "FileRepository.h"
#include "CSV.h"
#include "HTML.h"
#include "Service.h"

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);

    FileRepository repo("dogs.txt");
    HTMLAdoptionList adoptionList("adoption.html");
    Service service(&repo, &adoptionList);


    QtStartWindow w(service); 
    w.show();

    return a.exec();
}
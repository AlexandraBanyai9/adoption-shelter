#include "QtUserWindow.h"
#include <QMessageBox>
#include <QString>
using namespace std;

QtUserWindow::QtUserWindow(Service& serv, QWidget* parent)
    : QWidget(parent), ui(new Ui::QtUserWindowClass), service(serv)
{
    ui->setupUi(this);

    this->currentDogIndex = 0;
    this->currentDogList = service.getAll();

    connectSignalsAndSlots();
    reloadCurrentDog();
    populateAdoptionList();
}

QtUserWindow::~QtUserWindow()
{
    delete ui;
}

void QtUserWindow::connectSignalsAndSlots() {
    QObject::connect(ui->nextButton, &QPushButton::clicked, this, &QtUserWindow::nextDog);
    QObject::connect(ui->adoptButton, &QPushButton::clicked, this, &QtUserWindow::adoptDog);
    QObject::connect(ui->filterButton, &QPushButton::clicked, this, &QtUserWindow::filterDogs);
    QObject::connect(ui->csvButton, &QPushButton::clicked, this, &QtUserWindow::openCSV);
    QObject::connect(ui->htmlButton, &QPushButton::clicked, this, &QtUserWindow::openHTML);
}

void QtUserWindow::populateAdoptionList() 
{
    vector<Dog> adoptedDogs = service.getAdoptionList();

    if (adoptionModel == nullptr)
    {
        adoptionModel = new DogTableModel(adoptedDogs, this);
        ui->adoptionTableView->setModel(adoptionModel);
        ui->adoptionTableView->horizontalHeader()->setStretchLastSection(true);
    }
    else
        adoptionModel->setDogs(adoptedDogs);
}

void QtUserWindow::reloadCurrentDog() 
{
    if (this->currentDogList.empty())
    {
        ui->dogDetailsLabel->setText("No dogs available.");
        return;
    }

    if (this->currentDogIndex >= this->currentDogList.size()) 
        this->currentDogIndex = 0;

    Dog currentDog = this->currentDogList[this->currentDogIndex];

    QString dogDetails = QString("Breed: %1\nName: %2\nAge: %3\nPhoto: %4")
        .arg(QString::fromStdString(currentDog.getBreed()))
        .arg(QString::fromStdString(currentDog.getName()))
        .arg(QString::number(currentDog.getAge()))
        .arg(QString::fromStdString(currentDog.getPhotograph()));

    ui->dogDetailsLabel->setText(dogDetails);
}

void QtUserWindow::nextDog() {
    if (this->currentDogList.empty()) {
        return; 
    }

    this->currentDogIndex++;
    reloadCurrentDog();
}

void QtUserWindow::adoptDog() {
    if (this->currentDogList.empty()) {
        QMessageBox::warning(this, "Warning", "No dog to adopt!");
        return;
    }

    Dog currentDog = this->currentDogList[this->currentDogIndex];

    try {
        service.adopt(currentDog.getPhotograph());
        populateAdoptionList();

        QMessageBox::information(this, "Success", "Dog adopted successfully!");

        //this->currentDogList = service.getAll();
        //reloadCurrentDog();
    }
    catch (exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void QtUserWindow::filterDogs() 
{
    string breedFilter = ui->breedFilterEdit->text().toStdString();
    QString ageStr = ui->ageFilterEdit->text();

    if (ageStr.isEmpty())
    {
        if (breedFilter.empty())
            currentDogList = service.getAll();
        else
            currentDogList = service.getByBreedAndAge(breedFilter, 100);
    }
    else
    {
        bool ok;
        int age = ageStr.toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "Error", "Age must be a valid number!");
            return;
        }
        currentDogList = service.getByBreedAndAge(breedFilter, age);

    }
        this->currentDogIndex = 0;
        reloadCurrentDog();
}

void QtUserWindow::openCSV() 
{
    try
    {
        service.saveAndOpenCSV();
    }
    catch (std::exception& e)
    {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void QtUserWindow::openHTML()
{
    try 
    {
        service.saveAndOpenHTML();
    }
    catch (std::exception& e) 
    {
        QMessageBox::critical(this, "Error", e.what());
    }
}
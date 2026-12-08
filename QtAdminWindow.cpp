#include "QtAdminWindow.h"
#include "QtChartWindow.h"
#include <QMessageBox>
#include <QShortcut>
#include "Exceptions.h"
using namespace std;

QtAdminWindow::QtAdminWindow(Service& serv, QWidget* parent)
    : QWidget(parent), ui(new Ui::QtAdminWindowClass), service(serv)
{
    ui->setupUi(this);

    QShortcut* undoShortcut = new QShortcut(QKeySequence("Ctrl+Z"), this);
    QShortcut* redoShortcut = new QShortcut(QKeySequence("Ctrl+Y"), this);

    connect(undoShortcut, &QShortcut::activated, this, &QtAdminWindow::undoAction);
    connect(redoShortcut, &QShortcut::activated, this, &QtAdminWindow::redoAction);

    connectSignalsAndSlots();
    populateTable();
}

QtAdminWindow::~QtAdminWindow()
{
    delete ui;
}

void QtAdminWindow::connectSignalsAndSlots()
{
    QObject::connect(ui->addButton, &QPushButton::clicked, this, &QtAdminWindow::addDog);
    QObject::connect(ui->deleteButton, &QPushButton::clicked, this, &QtAdminWindow::deleteDog);
    QObject::connect(ui->updateButton, &QPushButton::clicked, this, &QtAdminWindow::updateDog);
    QObject::connect(ui->dogTable, &QTableWidget::itemSelectionChanged, this, &QtAdminWindow::transferSelectionToForm);
    QObject::connect(ui->chartButton, &QPushButton::clicked, this, &QtAdminWindow::openChart);

    connect(ui->undoButton, &QPushButton::clicked, this, &QtAdminWindow::undoAction);
    connect(ui->redoButton, &QPushButton::clicked, this, &QtAdminWindow::redoAction);
}

void QtAdminWindow::addDog() 
{
    string breed = ui->breedEdit->text().toStdString();
    string name = ui->nameEdit->text().toStdString();
    int age = ui->ageEdit->text().toInt();
    string photo = ui->photoEdit->text().toStdString();

    try 
    {
        service.add(breed, name, age, photo);
        populateTable();
    }
    catch (exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void QtAdminWindow::deleteDog()
{
    int selectedRow = ui->dogTable->currentRow();
    if (selectedRow < 0) {
        QMessageBox::warning(this, "Warning", "Please select a dog from the table to delete!");
        return;
    }

    try {
        string photo = ui->dogTable->item(selectedRow, 3)->text().toStdString();

        service.remove(photo);
        populateTable();
    }
    catch (std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}

void QtAdminWindow::updateDog()
{
    int selectedRow = ui->dogTable->currentRow();
    if (selectedRow < 0) {
        QMessageBox::warning(this, "Warning", "Please select a dog from the table to update!");
        return;
    }

    try {
        string oldPhoto = ui->dogTable->item(selectedRow, 3)->text().toStdString();

        string newBreed = ui->breedEdit->text().toStdString();
        string newName = ui->nameEdit->text().toStdString();
        int newAge = ui->ageEdit->text().toInt();
        string newPhoto = ui->photoEdit->text().toStdString();

        service.update(oldPhoto, newBreed, newName, newAge, newPhoto);
        populateTable();
    }
    catch (std::exception& e) {
        QMessageBox::critical(this, "Error", e.what());
    }
}


void QtAdminWindow::populateTable()
{
    ui->dogTable->clearContents();

    vector<Dog> dogs = service.getAll();
    ui->dogTable->setRowCount(dogs.size());
    ui->dogTable->setColumnCount(4);
    ui->dogTable->setHorizontalHeaderLabels({ "Breed", "Name", "Age", "Photo URL" });

    for (int i = 0; i < dogs.size(); i++)
    {
        ui->dogTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(dogs[i].getBreed())));
        ui->dogTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(dogs[i].getName())));
        ui->dogTable->setItem(i, 2, new QTableWidgetItem(QString::number(dogs[i].getAge())));
        ui->dogTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(dogs[i].getPhotograph())));
    }
}


void QtAdminWindow::transferSelectionToForm() 
{
    int selectedRow = ui->dogTable->currentRow();

    if (selectedRow < 0) {
        return;
    }

    if (ui->dogTable->item(selectedRow, 0))
        ui->breedEdit->setText(ui->dogTable->item(selectedRow, 0)->text());

    if (ui->dogTable->item(selectedRow, 1))
        ui->nameEdit->setText(ui->dogTable->item(selectedRow, 1)->text());

    if (ui->dogTable->item(selectedRow, 2))
        ui->ageEdit->setText(ui->dogTable->item(selectedRow, 2)->text());

    if (ui->dogTable->item(selectedRow, 3))
        ui->photoEdit->setText(ui->dogTable->item(selectedRow, 3)->text());
}


void QtAdminWindow::openChart() {
    QtChartWindow* chart = new QtChartWindow(service);
    chart->show();
}


void QtAdminWindow::undoAction()
{
    try
    {
        service.undo();
        populateTable();
    }
    catch (ServiceException& e)
    {
        QMessageBox::warning(this, "Undo", e.what());
    }
}

void QtAdminWindow::redoAction()
{
    try
    {
        service.redo();
        populateTable();
    }
    catch (ServiceException& e)
    {
        QMessageBox::warning(this, "Redo", e.what());
    }
}

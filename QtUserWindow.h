#pragma once

#include <QWidget>
#include "ui_QtUserWindow.h"
#include "Service.h"

#include "DogTableModel.h"

class QtUserWindow : public QWidget
{
	Q_OBJECT

public:
	QtUserWindow(Service& srv, QWidget *parent = nullptr);
	~QtUserWindow();

private:
    Ui::QtUserWindowClass* ui;
    Service& service;

    DogTableModel* adoptionModel = nullptr;

    std::vector<Dog> currentDogList; 
    int currentDogIndex;             

    void reloadCurrentDog();        
    void connectSignalsAndSlots();
    void populateAdoptionList();

private slots:
    void nextDog();
    void adoptDog();
    void filterDogs();
    void openCSV();
    void openHTML();
};


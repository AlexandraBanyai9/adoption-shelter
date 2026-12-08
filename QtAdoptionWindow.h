#pragma once

#include <QMainWindow>
#include "ui_QtAdoptionWindow.h"
#include <QWidget>
#include "Service.h"
#include <QTableView>
#include "DogTableModel.h"
#include "Observer.h"

class QtAdoptionWindow : public QMainWindow, public Observer
{
	Q_OBJECT

public:
	QtAdoptionWindow(Service& srv, QWidget *parent = nullptr);
	~QtAdoptionWindow();

	void update() override;

private:
	Ui::QtAdoptionWindowClass *ui;

	Service& service;
	DogTableModel* model;
};


#pragma once

#include <QWidget>
#include "ui_QtAdminWindow.h"
#include "Service.h"

class QtAdminWindow : public QWidget
{
	Q_OBJECT

public:
	QtAdminWindow(Service& srv, QWidget *parent = nullptr);
	~QtAdminWindow();

private:
	Ui::QtAdminWindowClass *ui;
	Service& service;

	void populateTable();
	void connectSignalsAndSlots();

private slots:
	void addDog();
	void deleteDog();
	void updateDog();
	void transferSelectionToForm();
	void openChart();

	void undoAction();
	void redoAction();
};


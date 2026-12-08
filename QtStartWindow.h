#pragma once

#include <QWidget>
#include "ui_QtStartWindow.h"
#include "Service.h"

class QtStartWindow : public QWidget
{
	Q_OBJECT

public:
	QtStartWindow(Service& srv, QWidget *parent = nullptr);
	~QtStartWindow();

private:
	Ui::QtStartWindowClass *ui;
	Service& service;

private slots:
	void openAdminMode();
	void openUserMode();
	void openAdoptionList();
};


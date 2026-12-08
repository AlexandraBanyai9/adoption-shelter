#pragma once

#include <QWidget>
#include "ui_QtChartWindow.h"
#include "Service.h"
#include <QPainter>
#include <map>

class QtChartWindow : public QWidget
{
	Q_OBJECT

public:
	QtChartWindow(Service& srv, QWidget *parent = nullptr);
	~QtChartWindow();

protected:
	void paintEvent(QPaintEvent* event) override;

private:
	Ui::QtChartWindowClass *ui;
	Service& service;
};


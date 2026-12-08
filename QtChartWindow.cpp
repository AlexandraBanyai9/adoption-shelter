#include "QtChartWindow.h"
using namespace std;

QtChartWindow::QtChartWindow(Service& srv, QWidget *parent)
	: QWidget(parent), ui(new Ui::QtChartWindowClass), service(srv)
{
	ui->setupUi(this);
	this->setWindowTitle("Dog Breeds Statistics");
	this->resize(600, 400);
}

QtChartWindow::~QtChartWindow()
{
	delete ui;
}

void QtChartWindow::paintEvent(QPaintEvent* event)
{
	QPainter painter(this);

	vector<Dog> dogs = service.getAll();
	map<string, int> breedCounts;

	for (const auto& dog : dogs)
		breedCounts[dog.getBreed()]++;

	if (breedCounts.empty())
		return;

	int maxCount = 0;
	for (const auto& pair : breedCounts)
		if (pair.second > maxCount)
			maxCount = pair.second;

	int barWidth = 50;
	int spaceBetween = 30;
	int startX = 50;

	int windowHeight = this->height();
	int maxBarHeight = windowHeight - 100;

	for (const auto& pair : breedCounts)
	{
		string breed = pair.first;
		int count = pair.second;

		int barHeight = (count * maxBarHeight) / maxCount;

		int y = windowHeight - 50 - barHeight;

		painter.fillRect(startX, y, barWidth, barHeight, QColor("#f06292"));
		painter.drawRect(startX, y, barWidth, barHeight);
		
		//breed
		painter.drawText(startX, windowHeight - 30, QString::fromStdString(breed));
		
		//number
		painter.drawText(startX + 20, y - 10, QString::number(count));
	
		startX += barWidth + spaceBetween;
	}
}


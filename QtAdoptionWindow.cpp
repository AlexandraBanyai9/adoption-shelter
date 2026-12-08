#include "QtAdoptionWindow.h"
#include <QVBoxLayout>
#include "QtAdoptionWindow.h"
using namespace std;

QtAdoptionWindow::QtAdoptionWindow(Service& srv, QWidget *parent)
	: QMainWindow(parent) , service(srv)
{
	ui = new Ui::QtAdoptionWindowClass();
	ui->setupUi(this);

	setAttribute(Qt::WA_DeleteOnClose);

	model = new DogTableModel(service.getAdoptionList(), this);
	ui->adoptionTableView->setModel(model);

	ui->adoptionTableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

	this->service.addObserver(this);
}

QtAdoptionWindow::~QtAdoptionWindow()
{
	this->service.removeObserver(this);
	delete ui;
}

void QtAdoptionWindow::update()
{
	model->setDogs(service.getAdoptionList());
}

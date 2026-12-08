#include "QtStartWindow.h"
#include "QtAdminWindow.h"
#include "QtUserWindow.h"
#include "QtAdoptionWindow.h"

QtStartWindow::QtStartWindow(Service& srv, QWidget* parent)
    : QWidget(parent), ui(new Ui::QtStartWindowClass), service(srv)
{
    ui->setupUi(this);

    QObject::connect(ui->adminButton, &QPushButton::clicked, this, &QtStartWindow::openAdminMode);
    QObject::connect(ui->userButton, &QPushButton::clicked, this, &QtStartWindow::openUserMode);
    connect(ui->adoptionButton, &QPushButton::clicked, this, &QtStartWindow::openAdoptionList);
}

QtStartWindow::~QtStartWindow()
{
    delete ui;
}

void QtStartWindow::openAdminMode() 
{
    QtAdminWindow* adminWindow = new QtAdminWindow(service);
    adminWindow->show();
}

void QtStartWindow::openUserMode() 
{
    QtUserWindow* userWindow = new QtUserWindow(service);
    userWindow->show();
}

void QtStartWindow::openAdoptionList()
{
    QtAdoptionWindow* window = new QtAdoptionWindow(service);
    window->show();
}


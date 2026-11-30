#include <QApplication>

#include "numbersmodel.h"
#include "widget.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    QCoreApplication::setOrganizationName("OOP-Labs");
    QCoreApplication::setApplicationName("Lab3-MVC");

    NumbersModel model;
    Widget w(model);
    w.show();

    return a.exec();
}

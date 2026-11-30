#include <QApplication>

#include "numbersmodel.h"
#include "widget.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // имена нужны QSettings, чтобы знать, где хранить сохранённые значения
    QCoreApplication::setOrganizationName("OOP-Labs");
    QCoreApplication::setApplicationName("Lab3-MVC");

    NumbersModel model;     // модель создаётся отдельно и не зависит от формы
    Widget w(model);
    w.show();

    return a.exec();
}

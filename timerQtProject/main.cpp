#include "widget.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Widget widget;
    widget.resize(960, 600);
    widget.setMinimumSize(QSize(960, 600));
    widget.setMaximumSize(QSize(960, 600));
    widget.show();

    return a.exec();
}

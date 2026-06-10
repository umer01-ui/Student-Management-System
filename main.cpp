#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyle("Fusion");
    QPalette palette;
    palette.setColor(QPalette::Window,          QColor(245, 245, 250));
    palette.setColor(QPalette::WindowText,      QColor(30,  30,  40));
    palette.setColor(QPalette::Base,            QColor(255, 255, 255));
    palette.setColor(QPalette::AlternateBase,   QColor(235, 235, 245));
    palette.setColor(QPalette::Button,          QColor(255, 255, 255));
    palette.setColor(QPalette::ButtonText,      QColor(30,  30,  40));
    palette.setColor(QPalette::Highlight,       QColor(83,  74,  183));
    palette.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    app.setPalette(palette);
    
    MainWindow w;
    w.setWindowTitle("Student Management System");
    w.resize(1100, 680);
    w.show();
    
    return app.exec();
}
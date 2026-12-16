#include <QApplication>
#include <QFont>
#include <QPalette>
#include <QStyleFactory>

#include "MainWindow.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("Tic-Tac-Toe");

    // Fusion + a fixed light palette look the same on every desktop
    // (including WSL), whatever the system theme is.
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    QPalette palette;
    palette.setColor(QPalette::Window, QColor("#EEF2F7"));
    palette.setColor(QPalette::WindowText, QColor("#1F2937"));
    palette.setColor(QPalette::Base, Qt::white);
    palette.setColor(QPalette::Text, QColor("#111827"));
    palette.setColor(QPalette::Button, QColor("#F3F4F6"));
    palette.setColor(QPalette::ButtonText, QColor("#111827"));
    palette.setColor(QPalette::Highlight, QColor("#2563EB"));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    QApplication::setPalette(palette);

    QFont font = QApplication::font();
    font.setPointSize(10);
    QApplication::setFont(font);

    MainWindow window;
    window.show();
    return QApplication::exec();
}

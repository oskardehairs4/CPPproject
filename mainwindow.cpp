#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QLabel>
#include <QPixmap>
#include <QHBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);


    // 1. Maak een container-widget en een layout aan
    QWidget *container = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(container);


    QLabel *icoonL = new QLabel(this);
    QPixmap afbeelding("C:/Users/oskar/Downloads/mainscreen.png");
    icoonL->setPixmap(afbeelding.scaled(96, 96, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    QLabel *tekstL = new QLabel("Weather Q-app", this);
    QFont font = tekstL->font();
    font.setPointSize(16);
    font.setBold(true);
    tekstL->setFont(font);

    // 4. Voeg ze allebei toe aan de layout en centreer het geheel
    layout->addWidget(icoonL);
    layout->addWidget(tekstL);
    layout->setAlignment(Qt::AlignCenter);

    // 5. Zet de container als hoofdinhoud van je venster
    setCentralWidget(container);

}

MainWindow::~MainWindow()
{
    delete ui;
}

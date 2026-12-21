#include "mainwindow.h"
#include "weerscherm.h"
#include "./ui_mainwindow.h"
#include <QLabel>
#include <QPixmap>
#include <QHBoxLayout>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
 /* Vereiste 2: 2. useful and correct abstraction (explain why)
  *
  * Er is duidelijk een opslitsing in mijn main tussen design en implementatie en in dit mainwindow wordt enkel design
  * en vereenvoudiging van de logica zichtbaar.*/

    // QStackedWidget aan als hoofdinhoud
    QStackedWidget *stack = new QStackedWidget(this);

    //  bestaande startscherm
    QWidget *startScherm = new QWidget(stack);
    QVBoxLayout *startHoofdLayout = new QVBoxLayout(startScherm);
/* Vereiste 56: 56. meaningful usage of a GUI (not just a screen that shows some text and a textfield)
    GUI toont verschillende weerstatistieken zoals huidige temperatuur, weeromschrijving en neerslag en
    daarnaast wordt in de klasse temperatuurgrafiek Qpainter gebruikt voor het tekenen van de temperatuurgrafiek. */

    QHBoxLayout *bovenLayout = new QHBoxLayout();
    QLabel *icoonL = new QLabel(startScherm);
    QPixmap afbeelding(":/mainscreen.png");
    icoonL->setPixmap(afbeelding.scaled(96, 96, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    QLabel *tekstL = new QLabel("Weather Q-app", startScherm);
    QFont font = tekstL->font();
    font.setPointSize(16);
    font.setBold(true);
    tekstL->setFont(font);

    bovenLayout->addWidget(icoonL);
    bovenLayout->addWidget(tekstL);
    bovenLayout->setAlignment(Qt::AlignCenter);

    QPushButton *startKnop = new QPushButton("Open weerscherm", startScherm);
    startKnop->setFixedWidth(180);

    startHoofdLayout->addStretch();
    startHoofdLayout->addLayout(bovenLayout);
    startHoofdLayout->addSpacing(20);
    startHoofdLayout->addWidget(startKnop, 0, Qt::AlignHCenter);
    startHoofdLayout->addStretch();

    // nieuwe klasse
    weerscherm *weerScherm = new weerscherm(stack);

    stack->addWidget(startScherm);  // index 0
    stack->addWidget(weerScherm);   // index 1
/* Vereiste 49: 49. useful usage of a lambda function
 De 2 connect callbacks die stack->setCurrenrIndex aanroepen, zijn 2 voorbeelden van lambda functies*/
    connect(startKnop, &QPushButton::clicked, this, [stack]() {
        stack->setCurrentIndex(1);
    });

    connect(weerScherm, &weerscherm::terugGevraagd, this, [stack]() {
        stack->setCurrentIndex(0);
    });

    setCentralWidget(stack);
}
/* Vereiste 24: 24. at least 2 destructors
    de code ~MainWindow() override de constructor en is een destructor, in basisplaats.cpp is er ook een destructor.
*/
MainWindow::~MainWindow()
{
    delete ui;
}

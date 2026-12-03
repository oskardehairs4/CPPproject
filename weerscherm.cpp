
#include "weerscherm.h"
#include "hasselt.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFont>
#include <QTabWidget>

weerscherm::weerscherm(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *hoofdLayout = new QVBoxLayout(this);

    // 1. Initialiseer Basisplaats met dummydata
    Hasselt plaats; // gebruikt de default constructor met dummydata

    // 2. Maak het tabblad-widget en het eerste tabblad aan
    tabWidget = new QTabWidget(this);
    tabWidget->setMaximumWidth(600);

    QWidget *basisTab = new QWidget(tabWidget);
    QVBoxLayout *tabLayout = new QVBoxLayout(basisTab);

    // Let op: 'naam' is nu private; voeg getNaam() toe of toon een vaste dummytekst tot getNaam() bestaat
    naamLabel = new QLabel("Plaats: Hasselt", basisTab);
    tempLabel = new QLabel(QString("Temperatuur: 10 °C").arg(plaats.getTemperatuur()), basisTab);
    datumLabel = new QLabel(QString("Datum: 03 December 2026").arg(QString::fromStdString(plaats.getDatum())), basisTab);

    tabLayout->addWidget(naamLabel);
    tabLayout->addWidget(tempLabel);
    tabLayout->addWidget(datumLabel);
    tabLayout->addStretch();

    tabWidget->addTab(basisTab, "Hasselt");

    // 3. Terugknop onder de tabbladen
    terugKnop = new QPushButton("Terug naar main", this);
    terugKnop->setFixedWidth(180);

    hoofdLayout->addWidget(tabWidget);
    hoofdLayout->addWidget(terugKnop, 0, Qt::AlignHCenter);

    connect(terugKnop, &QPushButton::clicked, this, &weerscherm::terugGevraagd);
}

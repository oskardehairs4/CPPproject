
#include "weerscherm.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFont>

weerscherm::weerscherm(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    titelLabel = new QLabel("weerinfo scherm", this);
    QFont font = titelLabel->font();
    font.setPointSize(14);
    titelLabel->setFont(font);

    terugKnop = new QPushButton("Terug naar main", this);
    terugKnop->setFixedWidth(180);

    layout->addWidget(titelLabel, 0, Qt::AlignHCenter);
    layout->addSpacing(12);
    layout->addWidget(terugKnop, 0, Qt::AlignHCenter);
    layout->setAlignment(Qt::AlignCenter);

    connect(terugKnop, &QPushButton::clicked, this, &weerscherm::terugGevraagd);
}

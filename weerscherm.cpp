
#include "weerscherm.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QTabWidget>
#include <QUrl>
#include <QUrlQuery>
#include <QVBoxLayout>

weerscherm::weerscherm(QWidget *parent)
    : QWidget(parent)
    , netwerkManager(new QNetworkAccessManager(this))
    , apiKey("05585b7d0eedaa00c2196cbf7d2119cd")
{

    /* Vereiste 6: 6. useful and correct object composition (explain why)

    De klasse weerscherm bevat minstens 1 child class van basisplaats (Hasselt) en kan dit object initialiseren
    binnen deze klasse. */

    QVBoxLayout *hoofdLayout = new QVBoxLayout(this);

    tabWidget = new QTabWidget(this);
    tabWidget->setMinimumSize(450, 260);

    // Extra lege tab (zonder data)
    QWidget *legeTab = new QWidget(tabWidget);

    QWidget *hasseltTab = new QWidget(tabWidget);
    QVBoxLayout *tabLayout = new QVBoxLayout(hasseltTab);

    QVBoxLayout *legeLayout = new QVBoxLayout(legeTab);
    legeLayout->addStretch();


    titelLabel = new QLabel("Plaats: Hasselt", hasseltTab);
    tempLabel = new QLabel("Temperatuur: nog niet opgehaald", hasseltTab);
    extraLabel = new QLabel("Status: klik op Verversen", hasseltTab);
    verversKnop = new QPushButton("Verversen via OpenWeather", hasseltTab);

    tabLayout->addWidget(titelLabel);
    tabLayout->addWidget(tempLabel);
    tabLayout->addWidget(extraLabel);
    tabLayout->addWidget(verversKnop);
    tabLayout->addStretch();

    tabWidget->addTab(hasseltTab, "Hasselt");

    tabWidget->addTab(legeTab, "Nieuw tabblad"); // als 2de tab

    terugKnop = new QPushButton("Terug naar main", this);
    terugKnop->setFixedWidth(180);

    hoofdLayout->addStretch();
    hoofdLayout->addWidget(tabWidget, 0, Qt::AlignHCenter);
    hoofdLayout->addSpacing(16);
    hoofdLayout->addWidget(terugKnop, 0, Qt::AlignHCenter);
    hoofdLayout->addStretch();

    connect(verversKnop, &QPushButton::clicked, this, &weerscherm::haalWeerOp);
    connect(netwerkManager, &QNetworkAccessManager::finished, this, &weerscherm::verwerkWeerAntwoord);
    connect(terugKnop, &QPushButton::clicked, this, &weerscherm::terugGevraagd);
}

void weerscherm::haalWeerOp()
{
    QUrl url("https://api.openweathermap.org/data/2.5/weather");
    QUrlQuery query;
    query.addQueryItem("q", "Hasselt,BE");
    query.addQueryItem("units", "metric");
    query.addQueryItem("lang", "nl");
    query.addQueryItem("appid", apiKey);
    url.setQuery(query);

    extraLabel->setText("Data ophalen...");
    netwerkManager->get(QNetworkRequest(url));
}

void weerscherm::verwerkWeerAntwoord(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        extraLabel->setText("Netwerkfout: " + reply->errorString());
        reply->deleteLater();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    reply->deleteLater();

    if (!doc.isObject()) {
        extraLabel->setText("Ongeldige JSON ontvangen.");
        return;
    }

    QJsonObject root = doc.object();
    QJsonObject mainObj = root.value("main").toObject();
    QJsonArray weatherArr = root.value("weather").toArray();

    double temp = mainObj.value("temp").toDouble();
    QString beschrijving = weatherArr.isEmpty()
                               ? "Onbekend"
                               : weatherArr.first().toObject().value("description").toString();

    titelLabel->setText("Plaats: " + root.value("name").toString("Hasselt"));
    tempLabel->setText(QString("Temperatuur: %1 °C").arg(temp, 0, 'f', 1));
    extraLabel->setText("Weer: " + beschrijving);
}

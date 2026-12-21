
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

/* Vereiste 28: 28. useful usage of "this" (if the code does not work without it)
 * Bij de code "new QNetworkAccessManager(this)" is het keyword this noodzakelijk om te verwijzen naar het huidige object.*/
weerscherm::weerscherm(QWidget *parent)
    : QWidget(parent)
    , m_hasselt()
    , netwerkManager(new QNetworkAccessManager(this))
    , apiKey("05585b7d0eedaa00c2196cbf7d2119cd")
{

/* Vereiste 6: 6. useful and correct object composition (explain why)

De klasse weerscherm bevat minstens 1 child class van basisplaats (Hasselt) en kan dit object initialiseren
binnen deze klasse. */

    QVBoxLayout *hoofdLayout = new QVBoxLayout(this);

    tabWidget = new QTabWidget(this);
    tabWidget->setMinimumSize(550, 350);

    // Extra lege tab (zonder data)
    QWidget *legeTab = new QWidget(tabWidget);
    QVBoxLayout *legeLayout = new QVBoxLayout(legeTab);
    legeLayout->addStretch();

    QWidget *hasseltTab = new QWidget(tabWidget);
    QVBoxLayout *tabLayout = new QVBoxLayout(hasseltTab);
    // temperatuurgrafiek
    hasseltGrafiek = new temperatuurGrafiek(hasseltTab);
    hasseltGrafiek->setTemperaturen({4.5, 4.2, 4.0, 3.8, 4.1, 4.6, 5.0, 5.3, 5.5, 5.8, 5.6, 5.7});
    tabLayout->addWidget(hasseltGrafiek);

    // Initiële weergave op basis van de geïnitialiseerde Hasselt-klasse
    titelLabel = new QLabel("Plaats: Hasselt", hasseltTab);
    tempLabel = new QLabel(
        QString("Temperatuur: %1 °C | Datum: %2")
            .arg(m_hasselt.getTemperatuur())
            .arg(QString::fromStdString(m_hasselt.getDatum())),
        hasseltTab
        );
    extraLabel = new QLabel(
        QString("Regen in mm: %1 mm").arg(m_hasselt.getRegenMm1u(), 0, 'f', 1),
        hasseltTab
    );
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
    QJsonObject rainObj = root.value("rain").toObject();

    double temp = mainObj.value("temp").toDouble();
    double regenMm1u = rainObj.value("1h").toDouble(0.0);

    hasseltGrafiek->voegMetingToe(temp);
    QString beschrijving = weatherArr.isEmpty()
                               ? "Onbekend"
                               : weatherArr.first().toObject().value("description").toString();

    // Als je setters op Hasselt/Basisplaats toevoegt, kan dit ook via m_hasselt:
    // m_hasselt.setTemperatuur(qRound(temp));

    titelLabel->setText("Plaats: " + root.value("name").toString("Hasselt"));
    tempLabel->setText(
        QString("Temperatuur: %1 °C | Datum: %2")
            .arg(temp, 0, 'f', 1)
            .arg(QString::fromStdString(m_hasselt.getDatum()))
        );
    extraLabel->setText(
        QString("Weer: %1 | Regen (1u): %2 mm")
            .arg(beschrijving)
            .arg(m_hasselt.getRegenMm1u(), 0, 'f', 1)
        );
}

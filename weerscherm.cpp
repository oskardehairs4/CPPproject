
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

    // Tab Zoutleeuw
    QWidget *zoutleeuwTab = new QWidget(tabWidget);
    QVBoxLayout *zoutleeuwLayout = new QVBoxLayout(zoutleeuwTab);

    zoutleeuwNaamLabel = new QLabel("Plaats: Zoutleeuw", zoutleeuwTab);
    zoutleeuwTempLabel = new QLabel("Temperatuur: nog niet opgehaald", zoutleeuwTab);
    zoutleeuwExtraLabel = new QLabel("Wind: -", zoutleeuwTab);
    zoutleeuwVerversKnop = new QPushButton("Ververs Zoutleeuw", zoutleeuwTab);

    zoutleeuwLayout->addWidget(zoutleeuwNaamLabel);
    zoutleeuwLayout->addWidget(zoutleeuwTempLabel);
    zoutleeuwLayout->addWidget(zoutleeuwExtraLabel);
    zoutleeuwLayout->addWidget(zoutleeuwVerversKnop);
    zoutleeuwLayout->addStretch();

    // Fix voor 3de tab:
    QWidget *legeTab2 = new QWidget(tabWidget);
    QVBoxLayout *legeLayout2 = new QVBoxLayout(legeTab2);
    legeLayout2->addStretch();

    // 1e tab met grafiek en data Hasselt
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

    tabWidget->addTab(zoutleeuwTab, "Zoutleeuw"); // als 2de tab

    tabWidget->addTab(legeTab2, "Nieuwe plaats"); // 3de tab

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
    connect(zoutleeuwVerversKnop, &QPushButton::clicked, this, &weerscherm::haalWeerOpZoutleeuw);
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

    QNetworkReply *reply = netwerkManager->get(QNetworkRequest(url));
    reply->setProperty("plaats", "Hasselt");
}

/* Vereiste 60: 60. a nice extra that you think that should deserve grading (stuff you put time in and is not rewarded by an item above)
    Deze functie/methode haalWeerOp haalt de weerdata op via een API key van openweathermap. Het zorgt ervoor dat mijn data reëel is en
    wordt elke 10 minuten ververst dus vuia het drukken op knop in het tabblad */

void weerscherm::haalWeerOpZoutleeuw()
{
    QUrl url("https://api.openweathermap.org/data/2.5/weather");
    QUrlQuery query;
    query.addQueryItem("q", "Zoutleeuw,BE");
    query.addQueryItem("units", "metric");
    query.addQueryItem("lang", "nl");
    query.addQueryItem("appid", apiKey);
    url.setQuery(query);

    zoutleeuwExtraLabel->setText("Data ophalen...");

    QNetworkRequest request(url);
    QNetworkReply *reply = netwerkManager->get(request);
    reply->setProperty("plaats", "Zoutleeuw");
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
    QString plaats = reply->property("plaats").toString();
    if (plaats.isEmpty()) {
        plaats = root.value("name").toString("Hasselt");
    }

    double temp = mainObj.value("temp").toDouble();
    double regenMm1u = rainObj.value("1h").toDouble(0.0);
    QJsonObject windObj = root.value("wind").toObject();
    double windMs = windObj.value("speed").toDouble();
    double windKmh = windMs * 3.6;

    hasseltGrafiek->voegMetingToe(temp);
    QString beschrijving = weatherArr.isEmpty()
                               ? "Onbekend"
                               : weatherArr.first().toObject().value("description").toString();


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
    if (plaats == "Zoutleeuw") {
        zoutleeuwNaamLabel->setText("Plaats: " + root.value("name").toString("Zoutleeuw"));
        zoutleeuwTempLabel->setText(QString("Temperatuur: %1 °C").arg(temp, 0, 'f', 1));
        zoutleeuwExtraLabel->setText(
            QString("Wind: %1 km/h | Weer: %2")
                .arg(windKmh, 0, 'f', 1)
                .arg(beschrijving)
            );
        return;
    }
}

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QtTest>

#include "basisplaats.h"
#include "hasselt.h"
#include "zoutleeuw.h"

namespace {
double leesRegenMm1u(const QByteArray &payload)
{
    const QJsonDocument doc = QJsonDocument::fromJson(payload);
    if (!doc.isObject()) {
        return 0.0;
    }
    const QJsonObject rainObj = doc.object().value("rain").toObject();
    return rainObj.value("1h").toDouble(0.0);
}


} // namespace

/* Vereiste 53: 53. test-driven development (= written test plan or unit tests)
    De klasse tests_weer bevat 4 unit tests om te kijken of de klasse Hasselt de methodes het correcte gedrag vertonen
    en is ook makkelijk uit te breiden als er nieuwe logica in andere klassen getest zou moeten worden.*/

class TestWeer : public QObject
{
    Q_OBJECT

private slots:
    void jsonZonderRegenGeeftNulMm();
    void hasseltSamenvattingBevatPlaatsEnDatum();
    void windConversieNaarKmh();
    void dynamischPolyformismeWerkt();
};

void TestWeer::jsonZonderRegenGeeftNulMm()
{
    const QByteArray json = R"({
        "name": "Hasselt",
        "main": { "temp": 5.0 },
        "weather": [ { "description": "bewolkt" } ]
    })";

    QCOMPARE(leesRegenMm1u(json), 0.0);
}

void TestWeer::hasseltSamenvattingBevatPlaatsEnDatum()
{
    Hasselt hasselt;
    const QString samenvatting = QString::fromStdString(hasselt.toonWeerSamenvatting());
    const QString datum = QString::fromStdString(hasselt.getDatum());

    QVERIFY(samenvatting.contains("Hasselt"));
    QVERIFY(samenvatting.contains(datum));
}

void TestWeer::windConversieNaarKmh()
{
    QCOMPARE(msNaarKmh(0.0), 0.0);
    QVERIFY(qFuzzyCompare(msNaarKmh(5.0), 18.0));
}
/* Vereiste 5: 5. useful and correct polymorphism (explain why)
Deze functie dynamischPolyformiseWerkt gebruiken we de pointers Basisplaats* naar zowel Hasselt als Zoutleeuw, om een ander gedrag
te vertonen afhankelijk van type childklasse.  */

/* Vereiste 27: 27. useful proven (dynamic) polymorphism
In deze functie roepen we via een ponter naar de basisklasse (basisplaats*) aan en zal C++ tijdens het runnen van de
functie kiezen of het versie van Hasselt of Zoutleeuw wordt uitgevoerd. */
void TestWeer::dynamischPolyformismeWerkt()
{
    Hasselt hasselt;
    Zoutleeuw zoutleeuw;

    Basisplaats *p1 = &hasselt;
    Basisplaats *p2 = &zoutleeuw;

    QVERIFY(QString::fromStdString(p1->toonWeerSamenvatting()).contains("Hasselt"));
    QVERIFY(QString::fromStdString(p2->toonWeerSamenvatting()).contains("Zoutleeuw"));
}

QTEST_MAIN(TestWeer)
#include "tests_weer.moc"
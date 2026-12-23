#ifndef WEERSCHERM_H
#define WEERSCHERM_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "hasselt.h"
#include "temperatuurgrafiek.h"

class QLabel;
class QPushButton;
class QTabWidget;
/* Vereiste 51: 51. useful Qt class (self made)
 De klasse weerscherm erft van QWidget met Q_Object en is nodig voor visuele UI. */
class weerscherm : public QWidget
{
    Q_OBJECT

public:
    explicit weerscherm(QWidget *parent = nullptr);
/* Vereiste 52: 52. useful usage of signals/slots
    terugGevraagd en haalWeerop zijn de signals en slots en zijn nodig voor afscherming code */

signals:
    void terugGevraagd();
private slots:
    void haalWeerOp();
    void haalWeerOpZoutleeuw();
    void verwerkWeerAntwoord(QNetworkReply *reply);

private:
    Hasselt m_hasselt;
    temperatuurGrafiek *hasseltGrafiek = nullptr;
    QNetworkAccessManager *netwerkManager;
    QString apiKey;

    QTabWidget *tabWidget;
    QLabel *titelLabel;
    QLabel *tempLabel;
    QLabel *extraLabel;
    QPushButton *verversKnop;
    QPushButton *terugKnop;
    QLabel *zoutleeuwNaamLabel = nullptr;
    QLabel *zoutleeuwTempLabel = nullptr;
    QLabel *zoutleeuwExtraLabel = nullptr;
    QPushButton *zoutleeuwVerversKnop = nullptr;
};

#endif // WEERSCHERM_H

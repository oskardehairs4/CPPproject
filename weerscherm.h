#ifndef WEERSCHERM_H
#define WEERSCHERM_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "hasselt.h"

class QLabel;
class QPushButton;
class QTabWidget;

class weerscherm : public QWidget
{
    Q_OBJECT

public:
    explicit weerscherm(QWidget *parent = nullptr);

signals:
    void terugGevraagd();
private slots:
    void haalWeerOp();
    void verwerkWeerAntwoord(QNetworkReply *reply);

private:
    Hasselt m_hasselt;
    QNetworkAccessManager *netwerkManager;
    QString apiKey;

    QTabWidget *tabWidget;
    QLabel *titelLabel;
    QLabel *tempLabel;
    QLabel *extraLabel;
    QPushButton *verversKnop;
    QPushButton *terugKnop;
};

#endif // WEERSCHERM_H

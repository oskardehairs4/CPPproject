#ifndef WEERSCHERM_H
#define WEERSCHERM_H

#include <QWidget>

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

private:
    QTabWidget *tabWidget;
    QLabel *naamLabel;
    QLabel *tempLabel;
    QLabel *datumLabel;
    QPushButton *terugKnop;
};

#endif // WEERSCHERM_H

#ifndef WEERSCHERM_H
#define WEERSCHERM_H

#include <QWidget>

class QLabel;
class QPushButton;

class weerscherm : public QWidget
{
    Q_OBJECT

public:
    explicit weerscherm(QWidget *parent = nullptr);

signals:
    void terugGevraagd();

private:
    QLabel *titelLabel;
    QPushButton *terugKnop;
};

#endif // WEERSCHERM_H

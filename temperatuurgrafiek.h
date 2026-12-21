#ifndef TEMPERATUURGRAFIEK_H
#define TEMPERATUURGRAFIEK_H

#include <QVector>
#include <QWidget>

class temperatuurGrafiek : public QWidget
{
    Q_OBJECT
/* Vereiste 29: 29. useful member function
 De functies setTemperaturen en voegMetingToe gebruiken de attributen van andere objecten zoals basisplaats in deze klasse*/

public:
    explicit temperatuurGrafiek(QWidget *parent = nullptr);

    void setTemperaturen(const QVector<double> &waarden); //  (laatste 12u)
    void voegMetingToe(double temperatuur);

protected:
    void paintEvent(QPaintEvent *event) override;
/* Vereiste 45: 45. useful container class
 de QT klasse QVector slaat een verzameling op van temperaturen van de laatste 12 uur.*/
private:
    QVector<double> m_temperaturen;
};

#endif // TEMPERATUURGRAFIEK_H
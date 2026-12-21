#ifndef TEMPERATUURGRAFIEK_H
#define TEMPERATUURGRAFIEK_H

#include <QVector>
#include <QWidget>

class temperatuurGrafiek : public QWidget
{
    Q_OBJECT

public:
    explicit temperatuurGrafiek(QWidget *parent = nullptr);

    void setTemperaturen(const QVector<double> &waarden); //  (laatste 12u)
    void voegMetingToe(double temperatuur);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<double> m_temperaturen;
};

#endif // TEMPERATUURGRAFIEK_H
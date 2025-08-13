#ifndef GRADIENT_H
#define GRADIENT_H

#include <QPainter>
#include <QWidget>

class Gradients : public QWidget
{
    Q_OBJECT

public:
    explicit Gradients();
    void MakeGradients(const QSize start, const QSize stop);
    qsizetype getSize() {return m_data.size();}
    QPixmap getPixmap(int row) {return m_pixmapList.at(row);}
    QLinearGradient getGradient(int row) {return m_gradientList.at(row);}
    QString getBarName(int row) {return m_barName.at(row);}

private:
    QList<QList<QColor>> m_data;
    QList<QString> m_barName;
    QList<QList<double>> m_steps;
    QList<QPixmap> m_pixmapList;
    QList<QLinearGradient> m_gradientList;


};

#endif // GRADIENT_H

#ifndef CONTENTCHARTS_H
#define CONTENTCHARTS_H

#include <QLabel>
#include <QtCharts>
#include "../charts/chartview.h"
#include "q3dsurface.h"

class ContentCharts : public QWidget
{
    Q_OBJECT
public:
    explicit ContentCharts(QQueue<ChartView *> *charts,
                           QQueue<Q3DSurface *> *chartsPMF,
                           QWidget *parent = nullptr);

private:
    void createGraphics(QLabel *l, ChartView *cv, QSize s);


    QQueue<ChartView *> m_charts;
    QQueue<Q3DSurface *> m_chartsPMF;

    QGridLayout *m_gridLayout;

    QPoint imagePos(const QImage &image) const;
    QPoint  imagePos(const QPixmap &image) const;

signals:

protected:
    //void mousePressEvent(QMouseEvent *event) override;
};

#endif // CONTENTCHARTS_H

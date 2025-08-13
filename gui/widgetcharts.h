#ifndef WIDGETCHARTS_H
#define WIDGETCHARTS_H

#include <QWidget>
#include <QScrollArea>
#include <QGridLayout>
#include <QQueue>
#include <QLabel>
#include <QtCharts>
#include "../charts/chartview.h"
#include "q3dsurface.h"

class WidgetCharts : public QWidget
{
    Q_OBJECT

public:
    explicit WidgetCharts(QQueue<ChartView *> *charts, QQueue<Q3DSurface *> *chartsPMF,
                          QWidget *parent = nullptr);


private:
    void createGraphics(QLabel *l, ChartView *cv, QSize s);

    QPoint imagePos(const QImage &image) const;
    QPoint  imagePos(const QPixmap &image) const;

    QScrollArea *m_scrollArea;
    QSize m_scrollAreaSize;
    QGridLayout *m_gridLayout;

    QQueue<ChartView *> m_charts;
    QQueue<Q3DSurface *> m_chartsPMF;

protected:
    void mousePressEvent(QMouseEvent *event) override;
};

#endif // WIDGETCHARTS_H

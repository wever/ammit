// Copyright (C) 2016 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#ifndef RENDERAREA_H
#define RENDERAREA_H


#include <QWidget>
#include <Q3DSurface>

#include "gradient.h"


class RenderArea : public QWidget
{
    Q_OBJECT

public:
    RenderArea(QWidget *parent, const Q3DSurface *graph);

    QSize minimumSizeHint() const override;

public slots:
    void fontSizeChanged(int e);
    void nTicksChanged(int e);
    void nDecimalPlacesChanged(int e);
    void FormatChanged(QString s);
    void legendLabelChanged(QString s);
    void gradientChanged(int e);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mouseMoveEvent( QMouseEvent *e ) override;

private:
    const Q3DSurface *m_graph;
    void paintEvent2(QPaintEvent * /* event */);

    float m_min;
    float m_max;
    int m_nTicks;
    int m_height;
    int m_width;
    int m_border;
    int m_nDecimalPlaces;
    int m_fontSize;
    int m_gradientIdx;
    char m_numberFormat;
    QString m_legendLabel;
    Gradients m_gradients;
};

#endif // RENDERAREA_H

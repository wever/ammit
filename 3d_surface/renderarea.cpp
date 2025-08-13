// Copyright (C) 2016 The Qt Company Ltd.
// SPDX-License-Identifier: LicenseRef-Qt-Commercial OR BSD-3-Clause

#include "renderarea.h"

#include <QPainter>
#include <QPainterPath>

//! [0]
RenderArea::RenderArea(QWidget *parent, const Q3DSurface *graph) :
    QWidget(parent),
    m_graph(graph),
    m_min(0.0),
    m_max(10.0),
    m_nTicks(6),
    m_width(100),
    m_border(30),
    m_nDecimalPlaces(2),
    m_gradientIdx(0)
{

    this->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

}

QSize RenderArea::minimumSizeHint() const
{
    return QSize(100, 100);
}

void RenderArea::fontSizeChanged(int e)
{
    qDebug() << "font changed: " << e;
    m_fontSize = e;
    update();

}

void RenderArea::nTicksChanged(int e)
{
    m_nTicks = e;
    update();
}

void RenderArea::nDecimalPlacesChanged(int e)
{
    m_nDecimalPlaces = e;
    update();
}

void RenderArea::FormatChanged(QString s)
{
    if(s.compare("Scientific")) m_numberFormat = 'f';
    else m_numberFormat = 'e';
    update();
}

void RenderArea::legendLabelChanged(QString s)
{
    m_legendLabel = s;
    update();
}

void RenderArea::gradientChanged(int e)
{
    m_gradientIdx = e;
    update();
}

void RenderArea::paintEvent(QPaintEvent * /* event */)
{
    QPainter painter(this);

    m_height = this->height();
    m_width = 100;
    m_border = 20;

    Gradients gradients;
    QSize start = QSize(0,0);
    QSize stop = QSize(35, m_height - 2 * m_border);
    gradients.MakeGradients(start, stop);
    //auto gradient = gradients.getGradient(3);

    QFont font(m_graph->activeTheme()->font());
    font.setPointSize(m_fontSize);

    painter.setFont(font);

    painter.drawRect(0, 0, this->height(), this->width());
    painter.fillRect(QRect(0, 0, this->width(), this->height()),
                     m_graph->activeTheme()->backgroundColor().toRgb());

    qDebug() << m_gradientIdx << "\n";

    painter.drawPixmap(m_border,m_border, gradients.getPixmap(m_gradientIdx));



    painter.drawRect(m_border, m_border, 35, m_height - 2 * m_border);

    float step = (m_height - 2. * m_border) / (m_nTicks - 1.);
    float spacing = (m_max - m_min) / (m_nTicks - 1);
    for (int i = 0; i < m_nTicks; i++) {
        float yPos = i * step + m_border;
        painter.setPen(m_graph->activeTheme()->labelTextColor());
        painter.drawLine(m_border, yPos, 65, yPos);
        painter.drawText(70, yPos + 2, QString("%1 ").arg(m_max - (i * spacing),
                                                          0, m_numberFormat, m_nDecimalPlaces));

    }

    painter.save();
    painter.translate(width() / 2, height() / 2);
    painter.rotate(-90);

    QRect rectan = QRect(-height() / 2.,0,height() ,width() / 2.);

    painter.drawText(rectan, Qt::AlignBottom | Qt::AlignCenter, m_legendLabel);

    painter.restore();

    painter.end();
}

void RenderArea::paintEvent2(QPaintEvent * /* event */)
{
    QPainter painter(this);

    painter.drawRect(0, 0, this->height(), this->width());
    painter.fillRect(QRect(0, 0, this->width(), this->height()),
                     m_graph->activeTheme()->backgroundColor().toRgb());

    QFont font(m_graph->activeTheme()->font());
    font.setPointSize(m_fontSize);

//    m_graph->activeTheme()->

    //painter.setPen(pen);
    //painter.setBrush(brush);
    painter.setRenderHint(QPainter::Antialiasing, true);

    //painter.save();

    //painter.setPen(Qt::black);
    //painter.setPen(Qt::black);



    painter.setFont(font);



    m_height = this->height();
    m_width = 100;
    m_border = 10;

    painter.drawRect(m_border, m_border, 35, m_height - 2 * m_border);


    QLinearGradient gr(0, 0, 1, m_height - 2 * m_border);
    gr.setColorAt(1.0f, Qt::black);
    gr.setColorAt(0.8f, Qt::darkGreen);
    gr.setColorAt(0.6f, Qt::green);
    gr.setColorAt(0.4f, Qt::yellow);
    gr.setColorAt(0.2f, Qt::red);
    gr.setColorAt(0.0f, Qt::darkRed);

    qDebug() << "basecolor: " << m_graph->activeTheme()->baseColors();

    qDebug() << "grad: " << gr.start();

//    double stepbase = 1.0/(mGradientColors.count()-1);
//    int interval=mGradientColors.count()-1;



    painter.fillRect(QRect(m_border, m_border, 35, m_height - 2 * m_border), gr);//, m_graph->activeTheme());


    int step = (m_height - 2 * m_border) / (m_nTicks - 1);
    float spacing = (m_max - m_min) / (m_nTicks - 1);
    for (int i = 0; i < m_nTicks; i++) {
        int yPos = i * step + m_border;
        painter.setPen(m_graph->activeTheme()->labelTextColor());
        painter.drawLine(m_border, yPos, 55, yPos);
        painter.drawText(60, yPos + 2, QString("%1 m").arg(m_max - (i * spacing),
                                                           0, m_numberFormat, m_nDecimalPlaces));

    }
    //painter.restore();

    //painter.setRenderHint(QPainter::Antialiasing, false);
    //painter.setPen(palette().dark().color());
//    painter.drawRect(QRect(0, 0, width() - 1, height() - 1));
}

void RenderArea::mouseMoveEvent( QMouseEvent *e )
{
    qDebug() << e->pos().x() << e->pos().y();
}

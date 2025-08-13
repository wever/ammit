#include "gradient.h"

#include <QDebug>

Gradients::Gradients()
{
    m_data << QList({QColorConstants::Svg::darkred, QColorConstants::Svg::red,
                     QColorConstants::Svg::yellow, QColorConstants::Svg::darkgreen})
           << QList({QColorConstants::Svg::black, QColorConstants::Svg::blue,
                     QColorConstants::Svg::darkred, QColorConstants::Svg::red,
                     QColorConstants::Svg::darkorange, QColorConstants::Svg::gold})
           << QList({QColorConstants::Svg::yellow,  QColorConstants::Svg::red,
                     QColorConstants::Svg::blue,   QColorConstants::Svg::black})
           << QList({QColor(0,0,0),  QColor(60, 2, 102), QColor(156, 35, 100),
                     QColor(231, 94, 41), QColor(251, 177, 12), QColor(245, 218, 70) })
           << QList({QColorConstants::Svg::purple, QColorConstants::Svg::darkgreen,
                     QColorConstants::Svg::green, QColorConstants::Svg::yellow})
           << QList({QColorConstants::Svg::black, QColorConstants::Svg::blue,
                     QColorConstants::Svg::gray, QColorConstants::Svg::yellow})
           << QList({QColorConstants::Svg::blue, QColorConstants::Svg::darkviolet,
                     QColorConstants::Svg::orangered, QColorConstants::Svg::yellow})
           << QList({QColorConstants::Svg::darkblue, QColorConstants::Svg::darkgrey,
                     QColorConstants::Svg::goldenrod, QColorConstants::Svg::yellow})

           << QList({QColorConstants::Svg::black,   QColorConstants::Svg::white})
           << QList({QColorConstants::Svg::darkblue,   QColorConstants::Svg::white})
           << QList({QColorConstants::Svg::darkred,   QColorConstants::Svg::white})
           << QList({QColorConstants::Svg::goldenrod,   QColorConstants::Svg::white})
           << QList({QColorConstants::Svg::green,   QColorConstants::Svg::white})
           << QList({QColorConstants::Svg::darkcyan,   QColorConstants::Svg::white});



    m_barName = QList({QString("dGYdR"),
                       QString("KBdRROdY"),
                       QString("KBRY"),
                       QString("Inferno"),
                       QString("PdGGY"),
                       QString("KBGY"),
                       QString("BdVdOY"),
                       QString("dBdGdYY"),
                       QString("KW"),
                       QString("dBW"),
                       QString("dRW"),
                       QString("dYW"),
                       QString("GW"),
                       QString("MW")});

    m_steps << QList({0.0,0.2,0.5,1.0})
            << QList({0.0,0.16,0.33,0.50,0.66,0.83,1.0})
            << QList({0.0,0.33,0.66,1.0})
            << QList({0.0,0.16,0.33,0.50,0.66,0.83,1.0})
            << QList({0.0,0.33,0.66,1.0})
            << QList({0.0,0.2,0.5,1.0})
            << QList({0.0,0.33,0.66,1.0})
            << QList({0.0,0.33,0.66,1.0})
            << QList({0.0,1.0})
            << QList({0.0,1.0})
            << QList({0.0,1.0})
            << QList({0.0,1.0})
            << QList({0.0,1.0})
            << QList({0.0,1.0});

}

void Gradients::MakeGradients(QSize start, QSize stop)
{

   // m_gradientList.reserve(m_data.size());

    QPixmap pm(stop - start);
    QPainter pmp(&pm);

    for(int i=0; i < m_data.size(); i++) {
        QLinearGradient gradient(start.width(), start.height(),
                                 stop.width(), stop.height());

        for(int j=0; j < m_data[i].size(); j++) {
            gradient.setColorAt(m_steps[i][j], m_data[i][j]);
        }
        pmp.setBrush(QBrush(gradient));
        pmp.drawRect(start.width(), start.height(), stop.width(), stop.height());

        m_pixmapList.append(pm);
        m_gradientList.append(gradient);

    }
    pmp.end();

    return;
}

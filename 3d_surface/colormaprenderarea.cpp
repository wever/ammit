
#include <QWidget>
#include <QPainter>
#include <QLayout>
#include <QSlider>
#include <QSpinBox>
#include <QComboBox>

#include "colormaprenderarea.h"
#include "gradient.h"

ColorMapRenderArea::ColorMapRenderArea(QWidget *parent, const Q3DSurface *graph) :
    QWidget(parent),
    m_graph(graph),
    m_min(0.0),
    m_max(550.0),
    m_nTicks(6),
    m_height(this->height() - 50),
    m_width(100),
    m_border(30),
    m_nDecimalPlaces(2)
{


}

void ColorMapRenderArea::paintEvent(QPaintEvent *event)
{
    qDebug() << "MAKECOLORMAP" << m_width << m_height;
    /* Container for colorbar */

    QPixmap pm(m_width, m_height);
    pm.fill(Qt::transparent);
    QPainter pmp(&pm);
    pmp.scale(m_width, m_height);

    Gradients gradients;

    gradients.MakeGradients(QSize(0, 0), QSize(0, m_height - 2 * m_border));

    pmp.setBrush(QBrush(gradients.getGradient(1)));
    pmp.setPen(Qt::NoPen);
    pmp.drawRect(m_border, m_border, 35, m_height - 2 * m_border);
    pmp.setPen(Qt::black);
    int step = (m_height - 2 * m_border) / (m_nTicks - 1);
    float spacing = (m_max - m_min) / (m_nTicks - 1);
    for (int i = 0; i < m_nTicks; i++) {
        int yPos = i * step + m_border;
        pmp.drawLine(m_border, yPos, 55, yPos);
        qDebug() << m_max - (i * spacing);
        pmp.drawText(60, yPos + 2, QString("%1 m").arg(m_max - (i * spacing)));
    }



    QString style = "rgb(%1, %2, %3);";
    QColor myColor = m_graph->activeTheme()->backgroundColor().toRgb();
    qDebug() << myColor << m_graph->activeTheme()->backgroundColor().toExtendedRgb()
             << QString(m_graph->activeTheme()->backgroundColor().name(QColor::HexArgb));

    pmp.end();
}


void ColorMapRenderArea::themeChanged()
{
    qDebug() << "theme Changed" << m_graph->activeTheme()->labelTextColor().toRgb();
    QString style = "rgb(%1, %2, %3);";
    \
        QColor c = m_graph->activeTheme()->backgroundColor().toRgb();

}

void ColorMapRenderArea::nTicksChanged(int i)
{
    qDebug() << "ticks changed: " << i;
//    makeColorMap();
    //m_labelColorMap = makeColorMap();
    //update();


}

void ColorMapRenderArea::decimalPlacesChanged(int i)
{
    qDebug() << "decimals changed: " << i;

}

void ColorMapRenderArea::formatChanged(const QString i)
{
    qDebug() << "ticks changed: " << i;

}

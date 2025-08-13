#include "widgetcharts.h"
#include "contentcharts.h"
#include <QLabel>

static const QSize resultSize(500, 500);

WidgetCharts::WidgetCharts(QQueue<ChartView *> *charts,
                           QQueue<Q3DSurface *> *chartsPMF,
                           QWidget *parent)
    : QWidget(parent),
      m_scrollArea(new QScrollArea),
      m_charts(*charts),
      m_chartsPMF(*chartsPMF)
{
    QScrollArea *scrollArea = new QScrollArea(this);
    ContentCharts *contentCharts = new ContentCharts(&m_charts, &m_chartsPMF, this);

    scrollArea->setWidget(contentCharts);
    scrollArea->setWidgetResizable(true);

    // Desativar a barra de rolagem horizontal
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // Ativar a barra de rolagem vertical conforme necessário
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(scrollArea);
    setLayout(mainLayout);

    QSize sizeMin = QSize(200, 200);
    setMinimumSize(QSize(sizeMin.width()*2.2, sizeMin.height()*2.2));
}


void WidgetCharts::createGraphics(QLabel *l, ChartView *cv, QSize s)
{

    qDebug() << "OBJECT NAME: " << cv->objectName();

    double scale = qMin(height(), width());
    cv->resize(m_scrollAreaSize / 3.);

    //cv->resize(width()*1.2, height()*1.2);

//    QPixmap pm(w->height(), w->width());
    QPixmap pm(s);


//    graphicsView->scene()->addItem(chart);

//    chart->show();
//    graphicsView->show();

    QPainter painter(this);
//    painter.fillRect(pm.rect(), Qt::transparent);
    painter.fillRect(cv->rect(), Qt::transparent);
//    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
//    painter.drawPixmap(imagePos(pm), pm);
    //graphicsView->grab().save("asdf.png");

    cv->render(&painter);
//    chartView->render(&painter);

    painter.drawPixmap(imagePos(pm), pm);


    //graphicsView->close();
//    chartView->show();
//    w->close();
//    qDebug() << w->isHidden() << w->isEnabled() << w->isWindow() ;

//    painter.scale(scale,scale);

    //painter.drawPixmap(0,0, pm.scaled(600,600));

//    toolButton->show();


//    graphicsView->show();

    pm = cv->grab();


    pm.save("pixmap.png");

    l->setPixmap(pm);
    l->setMask(pm.mask());
//    b->setIcon(pm);
    painter.end();
}


QPoint WidgetCharts::imagePos(const QImage &image) const
{
    return QPoint((resultSize.width() - image.width()) / 2,
                  (resultSize.height() - image.height()) / 2);
}

QPoint WidgetCharts::imagePos(const QPixmap &image) const
{
    return QPoint((resultSize.width() - image.width()) / 2,
                  (resultSize.height() - image.height()) / 2);
}

void WidgetCharts::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        qDebug() << event->position().toPoint();

        QWidget * const widget = childAt(event->pos());
        qDebug() << "child widget" << widget;
        if (widget) {
            const QLabel * const label = qobject_cast<QLabel *>(widget);
    //        const QGridLayout * const l = qobject_cast<QGridLayout *>(widget);
            if (label) {
                qDebug() << "label" << label->text();
            }

            const int index = m_gridLayout->layout()->indexOf(widget);
            qDebug() << "layout index" << index;

//            qDebug() << "isVisible: " << m_charts[index]->isVisible();
//            qDebug() << "isEnabled: " << m_charts[index]->isEnabled();
//            qDebug() << "isWindow: " << m_charts[index]->isWindow();
//             qDebug() << "isActiveWindow: " << m_charts[index]->isActiveWindow();


//            qDebug() << "x = " << index % nCol << "y = " << index / nCol;
            if ((index >=0) && !(m_charts[index]->isVisible())) {
                const QLayoutItem * const item = m_gridLayout->layout()->itemAt(index);
                qDebug() << "layout item" << item;

                m_charts[index]->show();


            }
        }
    }
}


#include "contentcharts.h"

static const QSize resultSize(500, 500);

ContentCharts::ContentCharts(QQueue<ChartView *> *charts,
                             QQueue<Q3DSurface *> *chartsPMF,
                             QWidget *parent)
    : QWidget{parent},
    m_charts(*charts),
    m_chartsPMF(*chartsPMF),
    m_gridLayout(new QGridLayout)
{
    int sizeCharts = m_charts.size();
    const int nCol = 2;
    const int nRow =  m_charts.size() / nCol;

    QGridLayout *m_gridLayout = new QGridLayout;


    for(int j=0; j<nCol; j++) {
        for(int i=0; i<nRow; i++) {

            qDebug() << "//////////////////////////" << i << j << nRow*j + i;

            ChartView *cv = charts->at(nCol*i + j);


            qDebug()  << width() << height();

            //QLabel *label = new QLabel(QString("R%1 C%2").arg(i).arg(j), this);
            QLabel *label = new QLabel();

            QSize sizeMin = QSize(200, 200);

            //QPixmap pixmap(sizeMin);
            //label->setPixmap(pixmap);
            label->setMinimumSize(QSize(sizeMin.width() * 0.5, sizeMin.height() * 0.8));
            label->setScaledContents(true);  // Permite que o QLabel redimensione seu conteúdo
            label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

            createGraphics(label, cv, QSize(parent->size().width() / 2.0, parent->size().width() / 2.0));

            m_gridLayout->addWidget(label,i,j);//, Qt::AlignRight);

            qDebug() << i << j ;
        }
    }

    m_charts.at(2)->show();
    // auto *w = chartsPMF->at(0);
    // QPixmap pm(w->size());
    // w->resize(QSize(100,100));

    // w->resize(width()*1.2, height()*1.2);

    // QLabel *l = new QLabel(QString("R%1 C%2").arg(3).arg(0));

    // w->setOrthoProjection(true);
    // pm = QPixmap::fromImage(w->renderToImage());
    // l->setPixmap(pm);
    // l->setMask(pm.mask());

    // m_gridLayout->addWidget(l,3,0);


    //QVBoxLayout *layout = new QVBoxLayout(this);
    //layout->addWidget(new QLabel("Something else", this));

    setLayout(m_gridLayout);
}

void ContentCharts::createGraphics(QLabel *l, ChartView *cv, QSize s)
{

    qDebug() << "OBJECT NAME: " << cv->objectName();

    QSize sizeMin = QSize(200, 200);

    double scale = qMin(height(), width());
    cv->resize(sizeMin*5);

    //cv->resize(width()*1.2, height()*1.2);

    //    QPixmap pm(w->height(), w->width());
    QPixmap pm(sizeMin);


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

    //painter.drawPixmap(imagePos(pm), pm);
    painter.drawPixmap(QPoint(0,0), pm);

    //graphicsView->close();
    //    chartView->show();
    //    w->close();
    //    qDebug() << w->isHidden() << w->isEnabled() << w->isWindow() ;

    //    painter.scale(scale,scale);

    //painter.drawPixmap(0,0, pm.scaled(600,600));

    //    toolButton->show();


    //    graphicsView->show();

    pm = cv->grab();


    pm.save("pixmap888.png");

    l->setPixmap(pm);
    l->setMask(pm.mask());
    //    b->setIcon(pm);
    painter.end();
}

QPoint ContentCharts::imagePos(const QImage &image) const
{
    return QPoint((resultSize.width() - image.width()) / 2,
                  (resultSize.height() - image.height()) / 2);
}

QPoint ContentCharts::imagePos(const QPixmap &image) const
{
    return QPoint((resultSize.width() - image.width()) / 2,
                  (resultSize.height() - image.height()) / 2);
}

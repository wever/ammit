#ifndef COLORMAPRENDERAREA_H
#define COLORMAPRENDERAREA_H

#include <QWidget>
#include <Q3DSurface>
#include <QLabel>
#include <QGroupBox>

class ColorMapRenderArea : public QWidget
{
    Q_OBJECT

public:
    ColorMapRenderArea(QWidget *parent, const Q3DSurface *graph);

private:
    const Q3DSurface *m_graph;

    float m_min;
    float m_max;
    int m_nTicks;
    int m_height;
    int m_width;
    int m_border;

    int m_nDecimalPlaces;

protected:
    void paintEvent(QPaintEvent *event) override;

public slots:
    void themeChanged();

private slots:
    void nTicksChanged(int i);
    void decimalPlacesChanged(int i);
    void formatChanged(const QString i);
};


#endif // COLORMAPRENDERAREA_H

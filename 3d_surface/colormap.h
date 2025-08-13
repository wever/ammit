#ifndef COLORMAP_H
#define COLORMAP_H

#include "renderarea.h"
#include <QWidget>
#include <Q3DSurface>
#include <QLabel>
#include <QGroupBox>

class ColorMap : public QWidget
{
    Q_OBJECT

public:
    ColorMap(const Q3DSurface *graph);
    RenderArea *m_renderArea;


private:
    QGroupBox *makeSettings();

    QGroupBox *m_groupBoxSettings;

};


#endif // COLORMAP_H

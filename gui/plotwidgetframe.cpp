#include "plotwidgetframe.h"

plotWidgetFrame::plotWidgetFrame(QWidget *parent)
    : QWidget(parent),
      vlayout(new QVBoxLayout)
{

    setLayout(vlayout);

}


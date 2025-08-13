#ifndef PLOTWIDGETFRAME_H
#define PLOTWIDGETFRAME_H

#include <QWidget>
#include <QVBoxLayout>

class plotWidgetFrame : public QWidget
{
    Q_OBJECT

public:
    explicit plotWidgetFrame(QWidget *parent = nullptr);

    QVBoxLayout *vlayout;


private:
};

#endif // PLOTWIDGETFRAME_H

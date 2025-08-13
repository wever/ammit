
#ifndef SIDEPANEL_H
#define SIDEPANEL_H

#include <QFrame>
#include <QGridLayout>
#include <QParallelAnimationGroup>
#include <QScrollArea>
#include <QToolButton>
#include <QWidget>


class SidePanel : public QWidget
{
    Q_OBJECT

private:
    void setToolButton();
    void setFrame();
    void setScrollArea();
    void setGridLayout();
    void setParallelAnimation();

    QToolButton* toolButton;
    QFrame* frame;
    QScrollArea* scrollArea;
    QGridLayout* gridLayout;
    QParallelAnimationGroup* parallelAnimationGroup;
    int animationTime;
    int collapsedWidth;
    int collapsedHeight;
    bool isExpanded = false;

public slots:
    void toggle(bool collapsed);

public:
    static const int DEFAULT_DURATION = 0;

    explicit SidePanel(QWidget* parent = nullptr);

    void setContentLayout(QLayout& contentLayout);

    void updateHeights();
};


#endif // SIDEPANEL_H

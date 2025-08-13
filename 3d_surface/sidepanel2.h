
#ifndef SIDEPANEL2_H
#define SIDEPANEL2_H

#include <QFrame>
#include <QGridLayout>
#include <QParallelAnimationGroup>
#include <QScrollArea>
#include <QToolButton>
#include <QWidget>


class SidePanel2 : public QWidget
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

    explicit SidePanel2(QWidget* parent = nullptr);

    void setContentLayout(QLayout& contentLayout);

    void setToolButtonSize(const QSize &size);

    void updateHeights();
};


#endif // SIDEPANEL2_H

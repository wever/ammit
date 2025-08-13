#include <QPropertyAnimation>

#include "sidepanel.h"
#include <QDebug>


SidePanel::SidePanel(QWidget* parent)
    : QWidget(parent),
      toolButton(new QToolButton),
      frame(new QFrame(this)),
      scrollArea(new QScrollArea),
      gridLayout(new QGridLayout),
      parallelAnimationGroup(new QParallelAnimationGroup)
{
    animationTime = 300;  /* Time for animation */
    collapsedWidth = 0;

    setToolButton();
    setFrame();
    setScrollArea();
    setParallelAnimation();
    setGridLayout();

    this->setLayout(gridLayout);

    connect(toolButton, &QToolButton::toggled, this, &SidePanel::toggle);
}

void SidePanel::setToolButton()
{
    toolButton->setStyleSheet("QToolButton {border: none;}");
    toolButton->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    toolButton->setArrowType(Qt::ArrowType::RightArrow);
    toolButton->setCheckable(true);
    toolButton->setChecked(false);
}

void SidePanel::setFrame()
{
    frame->setFrameShape(QFrame::VLine);
    frame->setFrameShadow(QFrame::Sunken);
    frame->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Maximum);
}

void SidePanel::setScrollArea()
{
    scrollArea->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    scrollArea->setMaximumWidth(collapsedWidth);
    scrollArea->setMinimumWidth(collapsedWidth);
}

void SidePanel::setParallelAnimation()
{
    // let the entire widget grow and shrink with its content
    parallelAnimationGroup->addAnimation(
                new QPropertyAnimation(this, "maximumWidth"));
    parallelAnimationGroup->addAnimation(
                new QPropertyAnimation(this, "minimumWidth"));
    parallelAnimationGroup->addAnimation(
                new QPropertyAnimation(scrollArea, "maximumWidth"));

}

void SidePanel::setGridLayout()
{
    gridLayout->addWidget(toolButton, 0, 0, 1, 1, Qt::AlignLeft);
    gridLayout->addWidget(frame, 2, 1, 1, 1);
    gridLayout->addWidget(scrollArea, 0, 1, 1, 3);

    gridLayout->setHorizontalSpacing(0);
    gridLayout->setContentsMargins(0, 0, 0, 0);
}

void SidePanel::toggle(bool expanded)
{
    toolButton->setArrowType(expanded
                             ? Qt::ArrowType::DownArrow
                             : Qt::ArrowType::RightArrow);
    parallelAnimationGroup->setDirection(expanded
                                         ? QAbstractAnimation::Forward
                                         : QAbstractAnimation::Backward);
    parallelAnimationGroup->start();

    this->isExpanded = expanded;
}

void SidePanel::setContentLayout(QLayout& contentLayout)
{
    delete scrollArea->layout();
    scrollArea->setLayout(&contentLayout);
    collapsedHeight = sizeHint().width() - scrollArea->maximumWidth();

    updateHeights();
}

void SidePanel::updateHeights()
{
    int contentHeight = scrollArea->layout()->sizeHint().width();

    for (int i = 0; i < parallelAnimationGroup->animationCount() - 1; ++i)
    {
        QPropertyAnimation* SidePanelAnimation
                = static_cast<QPropertyAnimation *>
                (parallelAnimationGroup->animationAt(i));
        SidePanelAnimation->setDuration(animationTime);
        SidePanelAnimation->setStartValue(collapsedHeight);
        SidePanelAnimation->setEndValue(collapsedHeight + contentHeight);
    }

    QPropertyAnimation* contentAnimation
            = static_cast<QPropertyAnimation *>
            (parallelAnimationGroup
             ->animationAt(parallelAnimationGroup->animationCount() - 1));
    contentAnimation->setDuration(animationTime);
    contentAnimation->setStartValue(0);
    contentAnimation->setEndValue(contentHeight);

    parallelAnimationGroup->setDirection(isExpanded ? QAbstractAnimation::Forward : QAbstractAnimation::Backward);
    parallelAnimationGroup->start();
}


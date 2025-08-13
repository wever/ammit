
#include <QWidget>
#include <QPainter>
#include <QLayout>
#include <QSlider>
#include <QSpinBox>
#include <QComboBox>

#include "colormap.h"
#include "qlineedit.h"
#include "renderarea.h"

const int NTICKS = 6;
const int NDECIMALPLACES = 2;
const int WIDTHWINDOW = 150;

ColorMap::ColorMap(const Q3DSurface *graph)
{
    //m_labelColorMap = makeColorMap();
    m_renderArea = new RenderArea(this, graph);

    m_groupBoxSettings = makeSettings();

    QVBoxLayout *vLayout = new QVBoxLayout(this);

    this->setLayout(vLayout);

    this->setMaximumWidth(200);

    vLayout->addWidget(m_renderArea);
    vLayout->addWidget(m_groupBoxSettings);
}

QGroupBox *ColorMap::makeSettings()
{
    QGroupBox *groupBox = new QGroupBox(QStringLiteral("Colormap properties"));

    QVBoxLayout *groupBoxLayout = new QVBoxLayout;

    QLabel *labelFontSize = new QLabel(QStringLiteral("Font Size:"));
    QSpinBox *fontSizeSpinBox = new QSpinBox(this);
    fontSizeSpinBox->setRange(0,200);
    QHBoxLayout *layoutFontSize = new QHBoxLayout;
    layoutFontSize->addWidget(labelFontSize);
    layoutFontSize->addWidget(fontSizeSpinBox);

    connect(fontSizeSpinBox, &QSpinBox::valueChanged,
            m_renderArea, &RenderArea::fontSizeChanged);

    fontSizeSpinBox->setValue(16);


    QLabel *ticksLabel = new QLabel(QStringLiteral("# ticks: "));
    QSpinBox *ticksSpinBox = new QSpinBox;
    QHBoxLayout *ticksLayout = new QHBoxLayout;
    ticksSpinBox->setMinimum(2);
    ticksSpinBox->setMaximum(15);
    ticksSpinBox->setValue(NTICKS);
    ticksLayout->addWidget(ticksLabel);
    ticksLayout->addWidget(ticksSpinBox);

    connect(ticksSpinBox, &QSpinBox::valueChanged,
            m_renderArea, &RenderArea::nTicksChanged);

    QLabel *decimalPlaceLabel = new QLabel(QStringLiteral("# dec. places: "));
    QSpinBox *decimalPlaceSpinBox = new QSpinBox;
    QHBoxLayout *decimalPlaceLayout = new QHBoxLayout;
    decimalPlaceSpinBox->setMinimum(0);
    decimalPlaceSpinBox->setMaximum(6);
    decimalPlaceSpinBox->setValue(NDECIMALPLACES);
    decimalPlaceLayout->addWidget(decimalPlaceLabel);
    decimalPlaceLayout->addWidget(decimalPlaceSpinBox);

    connect(decimalPlaceSpinBox, &QSpinBox::valueChanged,
            m_renderArea, &::RenderArea::nDecimalPlacesChanged);

    QLabel *formatLabel = new QLabel(QStringLiteral("Format:"));
    QComboBox *formatComBoBox = new QComboBox;
    QVBoxLayout *formatLayout = new QVBoxLayout;

    formatComBoBox->addItem(QStringLiteral("Fixed Decimal"));
    formatComBoBox->addItem(QStringLiteral("Scientific"));

    formatLayout->addWidget(formatLabel);
    formatLayout->addWidget(formatComBoBox);

    connect(formatComBoBox, &QComboBox::currentTextChanged,
            m_renderArea, &::RenderArea::FormatChanged);

    formatComBoBox->setCurrentIndex(0);

    QLabel *legendLabel = new QLabel(QStringLiteral("Legend label:"));
    QLineEdit *legendLabelLineEdit = new QLineEdit(this);
    QVBoxLayout *legendLabelLayout = new QVBoxLayout;

    legendLabelLayout->addWidget(legendLabel);
    legendLabelLayout->addWidget(legendLabelLineEdit);

    connect(legendLabelLineEdit, &QLineEdit::textEdited,
            m_renderArea, &::RenderArea::legendLabelChanged);


    groupBoxLayout->addLayout(layoutFontSize);
    groupBoxLayout->addLayout(ticksLayout);
    groupBoxLayout->addLayout(decimalPlaceLayout);
    groupBoxLayout->addLayout(formatLayout);
    groupBoxLayout->addLayout(legendLabelLayout);

    groupBox->setLayout(groupBoxLayout);

    return groupBox;
}


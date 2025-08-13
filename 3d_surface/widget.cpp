
#include "widget.h"
#include "surfacegraph2.h"
#include "gradient.h"
#include "colormap.h"

#include <QWidget>
#include <QListWidget>
#include <QLayout>
#include <QLineEdit>
#include <Q3DSurface>
#include <QtWidgets/QWidget>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMessageBox>
#include <QtGui/QPainter>
#include <QtGui/QScreen>
#include <QLineEdit>
#include <QFontComboBox>
#include <QSlider>
#include <QCheckBox>
#include <QSpinBox>

#include <QScrollBar>

#include <QMetaEnum>

#include <QColor>


Widget::Widget(QWidget *parent) :
    QWidget(parent),
    m_graph(new Q3DSurface()),
    m_sidePanel(new SidePanel2),
    m_size(QSize(800,800))
{
    m_colorMap = new ColorMap(m_graph);


    QWidget *container = QWidget::createWindowContainer(m_graph, this);


    QWidget *w = new QWidget(this);


    QHBoxLayout *hLayout = new QHBoxLayout(this);


    QVBoxLayout* anyLayout;
     anyLayout = makePanel(m_graph, this);
//    QLineEdit *e = new QLineEdit(section);
//    anyLayout->addWidget(e);
//    anyLayout->addWidget(new QLineEdit("Button in Section", section));

//


    hLayout->addWidget(container);
    QVBoxLayout *vLayout = new QVBoxLayout();
    hLayout->addLayout(vLayout);
    hLayout->addWidget(m_sidePanel);

    vLayout->setAlignment(Qt::AlignTop);

    w->setLayout(hLayout);

    m_sidePanel->setContentLayout(*anyLayout);

    this->setLayout(hLayout);

    this->setMinimumSize(m_size);




    vLayout->addWidget(m_colorMap);

    // mudar
    //QObject::connect(m_graph->activeTheme(), &Q3DTheme::backgroundColorChanged, m_colorMap,
    //                 &ColorMap::themeChanged);




}

Widget::~Widget()
{

    qDebug() << "widget destroyed!!!";
}

QVBoxLayout *Widget::makePanel(Q3DSurface *graph, QWidget *wid)
{

    m_vLayout = new QVBoxLayout;

    m_modifier = new SurfaceGraph2(graph);


    QPushButton *resetButton = new QPushButton;
    resetButton->setText(QStringLiteral("RESET"));

    QObject::connect(resetButton, &QPushButton::clicked, m_modifier,
                     &SurfaceGraph2::resetAnimation);


    m_vLayout->addWidget(createProjectionGroup(), 0, Qt::AlignTop);
    m_vLayout->addWidget(createSelectionModeGroup(), 0, Qt::AlignTop);
    m_vLayout->addWidget(createAxesLabelsGroup(), 0, Qt::AlignTop);
    m_vLayout->addWidget(resetButton, 0, Qt::AlignTop);
    m_vLayout->addWidget(createThemeGroup(), 0, Qt::AlignTop);

    m_vLayout->addStretch(1);


    m_modifier->enableSqrtSinModel(true);
    m_modifier->setWireframeEnabled(false);
    m_modifier->themeColorChanged(0);


    return m_vLayout;
}

QGroupBox *Widget::createProjectionGroup()
{
    QGroupBox *groupBox = new QGroupBox(QStringLiteral("Projection"));

    QRadioButton *orthographicRB = new QRadioButton;
    orthographicRB->setText(QStringLiteral("Orthographic"));
    orthographicRB->setChecked(true);

    QRadioButton *perspectiveRB = new QRadioButton;
    perspectiveRB->setText(QStringLiteral("Projection"));
    perspectiveRB->setChecked(false);

    QHBoxLayout *projectionHBox = new QHBoxLayout;
    projectionHBox->addWidget(orthographicRB);
    projectionHBox->addWidget(perspectiveRB);
    groupBox->setLayout(projectionHBox);

    QObject::connect(orthographicRB,  &QRadioButton::toggled,
                     m_modifier, &SurfaceGraph2::toggleOrthographic);
    QObject::connect(perspectiveRB,  &QRadioButton::toggled,
                     m_modifier, &SurfaceGraph2::togglePerspective);


    orthographicRB->setChecked(true);

    return groupBox;

}

QGroupBox *Widget::createSelectionModeGroup()
{
    QGroupBox *groupBox = new QGroupBox(QStringLiteral("Selection Mode"));

    QRadioButton *modeNoneRB = new QRadioButton;
    modeNoneRB->setText(QStringLiteral("No selection"));
    modeNoneRB->setChecked(false);

    QRadioButton *modeItemRB = new QRadioButton;
    modeItemRB->setText(QStringLiteral("Item"));
    modeItemRB->setChecked(false);

    QRadioButton *modeSliceRowRB = new QRadioButton;
    modeSliceRowRB->setText(QStringLiteral("Row Slice"));
    modeSliceRowRB->setChecked(false);

    QRadioButton *modeSliceColumnRB = new QRadioButton;
    modeSliceColumnRB->setText(QStringLiteral("Column Slice"));
    modeSliceColumnRB->setChecked(false);

    QVBoxLayout *selectionVBoxA = new QVBoxLayout;
    selectionVBoxA->addWidget(modeNoneRB);
    selectionVBoxA->addWidget(modeItemRB);

    QVBoxLayout *selectionVBoxB = new QVBoxLayout;
    selectionVBoxB->addWidget(modeSliceRowRB);
    selectionVBoxB->addWidget(modeSliceColumnRB);

    QHBoxLayout *selectionVBox = new QHBoxLayout;
    selectionVBox->addLayout(selectionVBoxA);
    selectionVBox->addLayout(selectionVBoxB);

    groupBox->setLayout(selectionVBox);

    connect(modeNoneRB, &QRadioButton::toggled,
                     m_modifier, &SurfaceGraph2::toggleModeNone);
    connect(modeItemRB,  &QRadioButton::toggled,
                     m_modifier, &SurfaceGraph2::toggleModeItem);
    connect(modeSliceRowRB,  &QRadioButton::toggled,
                     m_modifier, &SurfaceGraph2::toggleModeSliceRow);
    connect(modeSliceColumnRB,  &QRadioButton::toggled,
                     m_modifier, &SurfaceGraph2::toggleModeSliceColumn);

    modeItemRB->setChecked(true);


    return groupBox;


}

QGroupBox *Widget::createAxesLabelsGroup()
{
    QGroupBox *groupBox = new QGroupBox(QStringLiteral("Labels"));

    QLabel *labelXAxis = new QLabel(QStringLiteral("x-Axis:"));
    QLineEdit *editXAxis = new QLineEdit;
    QHBoxLayout *layoutXAxis = new QHBoxLayout;
    QCheckBox *cbXAxisVisible = new QCheckBox;
    editXAxis->setText(QStringLiteral("x-axis"));
    cbXAxisVisible->setChecked(true);
    layoutXAxis->addWidget(cbXAxisVisible);
    layoutXAxis->addWidget(labelXAxis);
    layoutXAxis->addWidget(editXAxis);

    QLabel *labelYAxis = new QLabel(QStringLiteral("y-Axis:"));
    QLineEdit *editYAxis = new QLineEdit;
    QHBoxLayout *layoutYAxis = new QHBoxLayout;
    QCheckBox *cbYAxisVisible = new QCheckBox;
    editYAxis->setText(QStringLiteral("y-axis"));
    cbYAxisVisible->setChecked(true);
    layoutYAxis->addWidget(cbYAxisVisible);
    layoutYAxis->addWidget(labelYAxis);
    layoutYAxis->addWidget(editYAxis);

    QLabel *labelZAxis = new QLabel(QStringLiteral("z-Axis:"));
    QLineEdit *editZAxis = new QLineEdit;
    QHBoxLayout *layoutZAxis = new QHBoxLayout;
    QCheckBox *cbZAxisVisible = new QCheckBox;
    editZAxis->setText(QStringLiteral("z-axis"));
    cbZAxisVisible->setChecked(true);
    layoutZAxis->addWidget(cbZAxisVisible);
    layoutZAxis->addWidget(labelZAxis);
    layoutZAxis->addWidget(editZAxis);

    QLabel *labelFontSize = new QLabel(QStringLiteral("Font Size:"));
    QSlider *fontSizeSlider = new QSlider(Qt::Horizontal);
    QVBoxLayout *layoutFontSize = new QVBoxLayout;
    fontSizeSlider->setTickInterval(10);
    fontSizeSlider->setTickPosition(QSlider::TicksBelow);
    fontSizeSlider->setMinimum(1);
    fontSizeSlider->setValue(30);
    fontSizeSlider->setMaximum(100);
    layoutFontSize->addWidget(labelFontSize);
    layoutFontSize->addWidget(fontSizeSlider);


    QLabel *labelAxisRotation = new QLabel(QStringLiteral("Axis Rotation:"));
    QSlider *axisRotationSlider = new QSlider(Qt::Horizontal);
    QVBoxLayout *layoutAxisRotation = new QVBoxLayout;
    axisRotationSlider->setTickInterval(10);
    axisRotationSlider->setTickPosition(QSlider::TicksBelow);
    axisRotationSlider->setMinimum(0);
    axisRotationSlider->setValue(30);
    axisRotationSlider->setMaximum(90);
    layoutAxisRotation->addWidget(labelAxisRotation);
    layoutAxisRotation->addWidget(axisRotationSlider);

    QLabel *labelFontType = new QLabel(QStringLiteral("Change font"));
    QFontComboBox *fontList = new QFontComboBox;
    QVBoxLayout *layoutFontType = new QVBoxLayout;
    fontList->setCurrentFont(QFont("Times New Roman"));
    layoutFontType->addWidget(labelFontType);
    layoutFontType->addWidget(fontList);

    QCheckBox *backgroundCheckBox = new QCheckBox;
    backgroundCheckBox->setText(QStringLiteral("Show background"));
    backgroundCheckBox->setChecked(true);
    QCheckBox *gridCheckBox = new QCheckBox;
    gridCheckBox->setText(QStringLiteral("Show grid"));
    gridCheckBox->setChecked(true);
    QCheckBox *reversedCheckBox = new QCheckBox;
    reversedCheckBox->setText(QStringLiteral("Reversed y-axis"));
    reversedCheckBox->setChecked(false);
    QCheckBox *wireframeCheckBox = new QCheckBox;
    wireframeCheckBox->setText(QStringLiteral("Show wireframe"));
    wireframeCheckBox->setChecked(false);

    QHBoxLayout *layoutGridBackground = new QHBoxLayout;
    layoutGridBackground->addWidget(gridCheckBox);
    layoutGridBackground->addWidget(backgroundCheckBox);
    QHBoxLayout *layoutReversedWireframe = new QHBoxLayout;
    layoutReversedWireframe->addWidget(reversedCheckBox);
    layoutReversedWireframe->addWidget(wireframeCheckBox);

    QVBoxLayout *layoutGridBackgroundReversedWireframe = new QVBoxLayout;
    layoutGridBackgroundReversedWireframe->addLayout(layoutGridBackground);
    layoutGridBackgroundReversedWireframe->addLayout(layoutReversedWireframe);

    QVBoxLayout *axisLayout = new QVBoxLayout;
    axisLayout->addLayout(layoutXAxis);
    axisLayout->addLayout(layoutYAxis);
    axisLayout->addLayout(layoutZAxis);
    axisLayout->addLayout(layoutFontSize);
    axisLayout->addLayout(layoutAxisRotation);
    axisLayout->addLayout(layoutFontType);
    axisLayout->addLayout(layoutGridBackgroundReversedWireframe);

    groupBox->setLayout(axisLayout);

    groupBox->setMinimumHeight(350);

    QObject::connect(editXAxis, &QLineEdit::textEdited,
                     m_modifier,&SurfaceGraph2::setXLabel);
    QObject::connect(cbXAxisVisible, &QCheckBox::stateChanged, m_modifier,
                     &SurfaceGraph2::setXAxisFormat);
    QObject::connect(editYAxis, &QLineEdit::textEdited,
                     m_modifier,&SurfaceGraph2::setYLabel);
    QObject::connect(cbYAxisVisible, &QCheckBox::stateChanged, m_modifier,
                     &SurfaceGraph2::setYAxisFormat);
    QObject::connect(editZAxis, &QLineEdit::textEdited,
                     m_modifier,&SurfaceGraph2::setZLabel);
    QObject::connect(cbZAxisVisible, &QCheckBox::stateChanged, m_modifier,
                     &SurfaceGraph2::setZAxisFormat);
    QObject::connect(fontSizeSlider, &QSlider::valueChanged, m_modifier,
                     &SurfaceGraph2::changeFontSize);
    QObject::connect(axisRotationSlider, &QSlider::valueChanged, m_modifier,
                     &SurfaceGraph2::changeLabelRotation);
    QObject::connect(fontList, &QFontComboBox::currentFontChanged, m_modifier,
                     &SurfaceGraph2::changeFont);
    QObject::connect(backgroundCheckBox, &QCheckBox::stateChanged, m_modifier,
                     &SurfaceGraph2::setBackgroundEnabled);
    QObject::connect(gridCheckBox, &QCheckBox::stateChanged, m_modifier,
                     &SurfaceGraph2::setGridEnabled);
    QObject::connect(reversedCheckBox, &QCheckBox::stateChanged, m_modifier,
                     &SurfaceGraph2::setReversedEnabled);
    QObject::connect(wireframeCheckBox, &QCheckBox::stateChanged, m_modifier,
                     &SurfaceGraph2::setWireframeEnabled);

    QObject::connect(m_modifier, &SurfaceGraph2::backgroundEnabledChanged,
                     backgroundCheckBox, &QCheckBox::setChecked);
    QObject::connect(m_modifier, &SurfaceGraph2::gridEnabledChanged,
                     gridCheckBox, &QCheckBox::setChecked);
    QObject::connect(m_modifier, &SurfaceGraph2::fontSizeChanged, fontSizeSlider,
                     &QSlider::setValue);
    QObject::connect(m_modifier, &SurfaceGraph2::fontChanged, fontList,
                     &QFontComboBox::setCurrentFont);

    return groupBox;
}

QGroupBox *Widget::createThemeGroup()
{
    QGroupBox *groupBox = new QGroupBox(QStringLiteral("Theme"));


    QVBoxLayout *themeLayout = new QVBoxLayout;
    QComboBox *themeList = new QComboBox;
    themeList->addItem(QStringLiteral("Qt"));
    themeList->addItem(QStringLiteral("Primary Colors"));
    themeList->addItem(QStringLiteral("Digia"));
    themeList->addItem(QStringLiteral("Stone Moss"));
    themeList->addItem(QStringLiteral("Army Blue"));
    themeList->addItem(QStringLiteral("Retro"));
    themeList->addItem(QStringLiteral("Ebony"));
    themeList->addItem(QStringLiteral("Isabelle"));
    themeLayout->addWidget(themeList);



    QListWidget *listWidgetThemeColor = new QListWidget;

    QSize iconSizeColorTheme = QSize(34, 94);

    listWidgetThemeColor->setIconSize(iconSizeColorTheme);
    listWidgetThemeColor->setMinimumHeight(iconSizeColorTheme.height() + 30);

    listWidgetThemeColor->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    listWidgetThemeColor->setMaximumWidth(16777215);
    listWidgetThemeColor->setMaximumHeight(120);


    Gradients gradients;

    gradients.MakeGradients(QSize(0, 0), iconSizeColorTheme);

    for(int i=0; i < gradients.getSize(); i++) {

        listWidgetThemeColor->addItem(new QListWidgetItem(QIcon(gradients.getPixmap(i)),
                                                          gradients.getBarName(i)));

    }


    listWidgetThemeColor->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    listWidgetThemeColor->setMovement(QListView::Static);

    listWidgetThemeColor->setWrapping(false);

    listWidgetThemeColor->setViewMode(QListView::IconMode);

    listWidgetThemeColor->setSelectionRectVisible(false);


    themeLayout->addWidget(listWidgetThemeColor);

    groupBox->setLayout(themeLayout);

    themeList->setCurrentIndex(0);
    listWidgetThemeColor->setCurrentRow(0);

    QObject::connect(listWidgetThemeColor, &QListWidget::currentRowChanged,
            m_modifier, &SurfaceGraph2::themeColorChanged);
    QObject::connect(themeList, SIGNAL(currentIndexChanged(int)),
                     m_modifier, SLOT(changeTheme(int)));
    QObject::connect(listWidgetThemeColor, SIGNAL(currentRowChanged(int)),
                     m_colorMap, SLOT(colorMapChanged(int)));

    connect(listWidgetThemeColor, &QListWidget::currentRowChanged,
            m_colorMap->m_renderArea, &RenderArea::gradientChanged);
    connect(themeList, &QComboBox::currentIndexChanged,
            this, QOverload<>::of(&RenderArea::update));



    return groupBox;
}

void Widget::resizeEvent(QResizeEvent *e)
{
    m_sidePanel->setToolButtonSize(e->size());
    //m_labelColorMap->setMaximumHeight(this->height());
}



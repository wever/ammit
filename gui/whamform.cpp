#include "whamform.h"
#include "findfiledialog.h"

#include "../core/core.h"
#include "../core/mbar.h"
#include "../core/wham.h"
#include "../core/readfiles.h"

#include "../charts/sidepanel.h"
#include "../charts/surfacewidget.h"

#include "../3d_surface/widget.h"

#include "3d_surface/surfacegraph2.h"

#include <QDir>
#include <QFileDialog>
#include <QDebug>
#include <QProcess>
#include <QMessageBox>
#include <QTemporaryDir>

#include <QtCharts/QScatterSeries>
#include <QtCharts/QLineSeries>
#include <QtCharts/QValueAxis>

#include <QtDataVisualization/Q3DSurface>
#include <QtDataVisualization/QSurfaceDataProxy>
#include <QtDataVisualization/QSurface3DSeries>

// /tirar
#include <QtCore/QtMath>
#include <QtCore/QRandomGenerator>

class MySpinBox;

static int fora = 0;
extern QString g_gambiarra;

const int chartFontSize = 24;

WHAMForm::WHAMForm(int idx, QString method, QString title, QWidget *parent)
    : QWidget(parent),
      m_idx(idx),
      m_title(title),
      m_method(method),
      m_listCount(3),
      m_valueMax(10),
      m_valueCount(7),
      m_dataTable(generateRandomData(m_listCount, m_valueMax, m_valueCount))
{
    ui.setupUi(this);

    m_name = QString("%1/%2").arg(m_method).arg(m_title);
    m_prefixFileName = m_title.replace(" ", "_");

    if(m_method.toLower().compare("mbar") == 0) {
        ui.binSpinBox->clear();
        ui.binSpinBox->setEnabled(false);
    }
    else {
        ui.binSpinBox->setEnabled(true);
    }

    ui.inputGroupBox->setTitle(m_name);
//    ui.tabWidget->setTabEnabled(1,false);

    ui.logTextEdit->setReadOnly(true);

    process = new QProcess(this);
    connect(process, &QProcess::started, this, &WHAMForm::processStarted);
    connect(process, &QProcess::readyReadStandardOutput,this, &WHAMForm::readyReadStandardOutput);
    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),this,&WHAMForm::processFinished);
    connect(process, &QProcess::errorOccurred,this, &WHAMForm::processError);

    QDir dir("/home/moloch/MEGA/PHD_THESIS/THESIS/myWHAM_2/energies/potential-energies");


   QHBoxLayout *spinLayout = new QHBoxLayout;
   QLabel *eTolLabel = new QLabel;
   eTolLabel->setText("SCF Tolerance: ");
   spinLayout->addWidget(eTolLabel);


   m_eTolSpinbox = new MySpinBox;
   m_eTolSpinbox->setValue(1);
   m_eTolSpinbox->setMinimum(1);
   m_eTolSpinbox->setMaximum(9);
   m_eTolSpinbox->setSingleStep(1);
   m_eTolSpinbox->setWrapping(true);
   m_eTolSpinbox->setExp(-5);
   m_eTolSpinbox->findChild<QLineEdit*>()->setReadOnly(true);
//    spinbox->setAccelerated(true);

   spinLayout->addWidget(m_eTolSpinbox);

   QList<QString> hideTabs = {"logTab"};

//   enableTab("outputTab", false);
   enableTab("logTab", false);

   QWidget *w = ui.tabWidget->widget(0);
   QList<QVBoxLayout*> listLayout = w->findChildren<QVBoxLayout*>();

   foreach (QVBoxLayout *l, listLayout) {
       if(l->objectName().compare(QString("verticalLayout_2")) == 0) {
           l->insertLayout(1,spinLayout);
       }
   }

   QString runShortCut = ui.runPushButton->shortcut().toString();
   QString abortShortCut = ui.abortPushButton->shortcut().toString();
   ui.runPushButton->setToolTip("Try "+ runShortCut);
   ui.abortPushButton->setToolTip("Try " + abortShortCut);

   fillComboBox();


   /*
   // deletar
   ui.energyLineEdit->setText("/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod0_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod12_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod11_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod15_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod14_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod13_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod17_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod16_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod10_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod23_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod20_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod3_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod1_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod19_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod18_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod21_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod5_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod24_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod22_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod25_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod6_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod2_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod4_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod9_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod8_energies.xvg;/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/prod7_energies.xvg");
   ui.varConstLineEdit->setText("/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/centers.dat");
   ui.forceConstLineEdit->setText("/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/umbrella-sampling-pmf/data/centers.dat");
   ui.useColForceConstComboBox->setCurrentIndex(1);
   ui.useColVarConstComboBox->setCurrentIndex(2);
   ui.useColEnergyComboBox->setCurrentIndex(3); */

   ui.energyLineEdit->setText("/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/parallel-tempering-2dpmf/data/energies/potential-energies");
   ui.temperatureFileLineEdit->setText("/home/moloch/MEGA/PHD_THESIS/THESIS/pymbar/examples/parallel-tempering-2dpmf/data/temperatures");
   ui.tempeatureCheckBox->setChecked(true);
   on_runPushButton_clicked();

}

WHAMForm::~WHAMForm()
{
    qDebug() << "\Entering in destroyer!!";
    if (process->Running > 0) {
        process->kill();
        process->waitForFinished();
    }
    foreach (ChartView *c, m_charts) {
        delete c;
    }
    m_charts.clear();
    foreach (QWidget *c, m_chartsDialog) {
        delete c;
    }

    m_chartsDialog.clear();

}

void WHAMForm::makeOutput()
{
    /*
    QLineSeries *series = new QLineSeries();
    for (int i = 0; i < 500; i++) {
        QPointF p((qreal) i, qSin(M_PI / 50 * i) * 100);
        p.ry() += QRandomGenerator::global()->bounded(20);
        *series << p;
    }
    Chart *chart = new Chart();
    chart->addSeries(series);
    chart->setTitle("Zoom in/out example");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->hide();
    chart->createDefaultAxes();

    QWidget *w = ui.tabWidget->widget(2);
//    QGridLayout *layout= qobject_cast<QGridLayout*>(w);
    QGridLayout *layout = w->findChildren<QGridLayout *>().at(0);

    ChartView *chartView;

    chartView = new ChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    layout->addWidget(chartView,0,0);

    m_charts << chartView;

    QLineSeries *series2 = new QLineSeries();
    for (int i = 0; i < 500; i++) {
        QPointF p((qreal) i, qSin(M_PI / 50 * i) * 100);
        p.ry() += QRandomGenerator::global()->bounded(20);
        *series2 << p;
    }
    Chart *chart2 = new Chart();
    chart2->addSeries(series2);
    chart2->setTitle("Zoom in/out example");
    chart2->setAnimationOptions(QChart::SeriesAnimations);
    chart2->legend()->hide();
    chart2->createDefaultAxes();
    chartView= new ChartView(chart2);
    chartView->setRenderHint(QPainter::Antialiasing);

    layout->addWidget(chartView,0,1);

    m_charts << chartView;

    chartView = new ChartView(createLineChart());
    chartView->setObjectName("test Maximizar!!!");
    QCheckBox *checkBox = new QCheckBox(w);
    checkBox->setText("Maximize...");
    QVBoxLayout *vlayout = new QVBoxLayout(w);
    vlayout->addWidget(chartView);
    vlayout->addWidget(checkBox);
    layout->addLayout(vlayout,1,0);

    m_layouts << vlayout;

    connect(checkBox,&QCheckBox::stateChanged, this, &WHAMForm::maximize);
//    connect(checkBox,SIGNAL(stateChanged(int)), this, SLOT(maximize(int)));

    m_charts << chartView;


    Q3DSurface *graph = new Q3DSurface();
    QWidget *container = QWidget::createWindowContainer(graph);

    if (!graph->hasContext()) {
        QMessageBox msgBox;
        msgBox.setText("Couldn't initialize the OpenGL context.");
        msgBox.show();
    }

    SurfaceGraph *modifier = new SurfaceGraph(graph);
    QSlider *axisMinSliderX = new QSlider(Qt::Horizontal, w);
    axisMinSliderX->setMinimum(0);
    axisMinSliderX->setTickInterval(1);
    axisMinSliderX->setEnabled(true);
    QSlider *axisMaxSliderX = new QSlider(Qt::Horizontal, w);
    axisMaxSliderX->setMinimum(1);
    axisMaxSliderX->setTickInterval(1);
    axisMaxSliderX->setEnabled(true);
    QSlider *axisMinSliderZ = new QSlider(Qt::Horizontal, w);
    axisMinSliderZ->setMinimum(0);
    axisMinSliderZ->setTickInterval(1);
    axisMinSliderZ->setEnabled(true);
    QSlider *axisMaxSliderZ = new QSlider(Qt::Horizontal, w);
    axisMaxSliderZ->setMinimum(1);
    axisMaxSliderZ->setTickInterval(1);
    axisMaxSliderZ->setEnabled(true);
    modifier->setAxisMinSliderX(axisMinSliderX);
    modifier->setAxisMaxSliderX(axisMaxSliderX);
    modifier->setAxisMinSliderZ(axisMinSliderZ);
    modifier->setAxisMaxSliderZ(axisMaxSliderZ);

    modifier->enableSqrtSinModel(true);

    layout->addWidget(container,1,1);


    m_charts << chartView;


    QLabel *imageLabel = new QLabel(this);
    QRect rectangle = w->rect();
    QPixmap pixmap(rectangle.size());
    QPixmap pixmap2 = w->grab();

    w->render(&pixmap, QPoint(), QRegion(rectangle));
    imageLabel->setPixmap(pixmap2);

//    layout->addWidget(imageLabel,1,2);

    Widget *widget = new Widget(this);

    widget->setWindowTitle(m_name);

    widget->setWindowFlag(Qt::Window);
    */


//    widget->show();
//    ui.tabWidget->addTab(chartview, "asdbnvnvbnfsadfsadf");
//    ui.tabWidget->addTab(chartview_v1, "output2");
    //    auto* myWidget = qobject_cast<QWidget*>(w);
}

//deletar
void WHAMForm::makeOutput2()
{
    /*
    qDebug() << "MAKE OUTPUT: ";
    QWidget *w = ui.tabWidget->widget(2);
    QGridLayout *layout = w->findChildren<QGridLayout *>().at(0);
    //layout->addLayout(vlayout,1,0);
    for (QWidget *widget : qAsConst(m_charts))
        layout->removeWidget(widget);

    m_charts.enqueue(m_charts.dequeue());

    int count = 0;
    const int n = m_charts.count();
    for (int i = 0; i < n; ++i) {
        qDebug() << i;

        QCheckBox *checkBoxChild = m_charts[i]->findChildren<QCheckBox *>().at(0);
        if( checkBoxChild->checkState() == Qt::Checked) continue;

        checkBoxChild->show();
        checkBoxChild->setCheckState(Qt::Unchecked);

        layout->addWidget(m_charts[i], count/2, count%2);
        count++;
    }
    */
}

// deletar
void WHAMForm::closeDialog()
{
    /*
    ChartWindow  *chartWindow = qobject_cast<ChartWindow *>(sender());
    QCheckBox *checkBoxChild = chartWindow->findChildren<QCheckBox *>().at(0);
    checkBoxChild->setCheckState(Qt::Unchecked);

    qDebug() << "closeWidget: " << chartWindow->objectName() << sender();

    const int n = m_chartsDialog.count();
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if(m_chartsDialog[i] == chartWindow) {
            qDebug() << "NUBMER OF DIALOG OPENED " << i;
//            m_chartsDialog.removeAt(i);
        }
    }
//    delete chartWindow;

    makeOutput2();
    */
}

// deletar
QWidget *WHAMForm::createChartView2(const QString &type,
                                    const QString &title,
                                    const QString &xLabel,
                                    const QString &yLabel) const
{
    QWidget *w = new QWidget;
    qDebug() << "SET OBJECT NAME: " << QString::number(fora);
    w->setObjectName(QString::number(fora));

    ChartView *chartView;

    if(type.toLower().compare(QString("lines")) == 0) {
        chartView = new ChartView(createLineChart(title,xLabel,yLabel));
    }
    else {
        chartView = new ChartView(createScatterChart(title,xLabel,yLabel));
    }

    chartView->setObjectName("test Maximizar!!!");

    chartView->chart()->setAnimationOptions(QChart::AllAnimations);

    QCheckBox *checkBox = new QCheckBox;
    checkBox->setText("Maximize..."+QString::number(fora));
    connect(checkBox,&QCheckBox::stateChanged, this, &WHAMForm::maximize);

    QPushButton *resetButton = new QPushButton;
    resetButton->setText("RESET");
//    connect(resetButton,&QPushButton::pressed, this, &ChartWindow::);

    QHBoxLayout *hlayout = new QHBoxLayout;
    hlayout->addWidget(checkBox);
    hlayout->addStretch();
    hlayout->addWidget(resetButton);

    QVBoxLayout *vlayout = new QVBoxLayout;
    vlayout->addWidget(chartView);
    vlayout->addLayout(hlayout);

    w->setLayout(vlayout);

    return w;
}

void WHAMForm::fillComboBox()
{
    QStringList typeList;
    typeList << "None" << "Energy" << "Harm. Pot. Angle" << "Harm. Pot. Dist";
    ui.typeComboBox->addItems(typeList);

    QStringList unitList;
    unitList << "kcal/mol" << "kJ/mol" << "J/mol" << "cal/mol" << "unitless";
    ui.unitComboBox->addItems(unitList);

    QStringList useColList;
    useColList << "all" << "1" << "2" << "3" << "4" << "5" << "6" << "7" << "8" << "9" << "10";

    ui.useColEnergyComboBox->addItems(useColList);
    ui.useColEnergy2ComboBox->addItems(useColList);
    ui.useColVarConstComboBox->addItems(useColList);
    ui.useColForceConstComboBox->addItems(useColList);

}

void WHAMForm::enableTab(QString s, bool b)
{
    QWidget *w = ui.tabWidget->findChild<QWidget*>(s);
    int index = ui.tabWidget->indexOf(w);
    ui.tabWidget->setTabEnabled(index, b);
}


DataTable WHAMForm::generateRandomData(int listCount, int valueMax, int valueCount) const
{
    DataTable dataTable;

    // generate random data
    for (int i(0); i < listCount; i++) {
        DataList dataList;
        qreal yValue(0);
        for (int j(0); j < valueCount; j++) {
            yValue = yValue + QRandomGenerator::global()->bounded(valueMax / (qreal) valueCount);
            QPointF value((j + QRandomGenerator::global()->generateDouble()) * ((qreal) m_valueMax / (qreal) valueCount),
                          yValue);
            QString label = "Slice " + QString::number(i) + ":" + QString::number(j);
            dataList << Data(value, label);
        }
        dataTable << dataList;
    }

    return dataTable;
}

DataTable WHAMForm::readFile(QString folder, QString type) const
{
    DataTable dataTable;

    QString fullPath = folder+type+".txt";
    QFile file(fullPath);

    DataList dataList;

    qDebug() << "READING FILE: " << folder << &file;

    if(!file.exists()) return dataTable << dataList;;

    file.open(QIODevice::ReadOnly | QIODevice::Text);


    int nIdx = 0;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();

        if (line.startsWith("#") || line.startsWith("@")) continue;

        QStringList strList = line.split(QRegularExpression("[a-z A-Z ,\t;]"), Qt::SkipEmptyParts);

        if(strList.isEmpty()) {
            dataTable << dataList;
//            qDebug() << dataList;
            nIdx++;
            dataList.clear();
            continue;
        }

        if(strList.count() == 1) {
            QPointF value(nIdx, strList.at(0).toFloat());
//            qDebug() << nIdx << strList.at(0);
            QString label = "Slice " + QString::number(nIdx);
            dataList << Data(value, label);
        }
        else {
            QPointF value(strList.at(0).toFloat(), strList.at(1).toFloat());
            QString label = "Slice " + QString::number(nIdx);
            dataList << Data(value, label);
        }

    }
    return dataTable;
}

ChartView *WHAMForm::createChartView(const QString &type,
                                     const QString &title,
                                     const QString &xLabel,
                                     const QString &yLabel) const
{
    QWidget *w = new QWidget;
    qDebug() << "SET OBJECT NAME: " << QString::number(fora);
    w->setObjectName(QString::number(fora));

    ChartView *chartView;

    if(type.toLower().compare(QString("lines")) == 0) {
        chartView = new ChartView(createLineChart(title,xLabel,yLabel));
    }
    else if(type.toLower().compare(QString("linesidx")) == 0) {
        chartView = new ChartView(createLineChartIdx(title,xLabel,yLabel));
    }
    else {
        chartView = new ChartView(createScatterChart(title,xLabel,yLabel));
    }

    chartView->setObjectName("test Maximizar!!!");

    chartView->chart()->setAnimationOptions(QChart::AllAnimations);


    return chartView;
}

QChart *WHAMForm::createLineChart(const QString &title,
                                  const QString &xLabel,
                                  const QString &yLabel) const
{
    QChart *chart = new QChart();
    chart->setTitle(title);

    QFont font;
    font.setPixelSize(chartFontSize);
    chart->setTitleFont(font);

    QString name("Series ");
    int nameIndex = 0;
    for (const DataList &list : m_dataTable) {
        QLineSeries *series = new QLineSeries(chart);
        for (const Data &data : list) {
            series->append(data.first);
            qDebug() << data.first;
        }
        series->setName(name + QString::number(nameIndex));
        nameIndex++;
        series->setUseOpenGL(true);

        chart->addSeries(series);
    }
//    exit(88);

    chart->createDefaultAxes();

    // Add space to label to add space between labels and axis
    QValueAxis *axisX = qobject_cast<QValueAxis*>(chart->axes(Qt::Horizontal).first());
    QValueAxis *axisY = qobject_cast<QValueAxis*>(chart->axes(Qt::Vertical).first());

    chart->axes(Qt::Horizontal).first()->setRange(axisX->min()- 0.2*axisX->min(), axisX->max() + 0.2*axisX->max());
    chart->axes(Qt::Vertical).first()->setRange(axisY->min() - 0.2*axisY->min(), axisY->max() + 0.2*axisY->max());

    Q_ASSERT(axisY);
    axisY->setLabelFormat("%.1f  ");
    axisY->setTitleText(yLabel);
    axisY->setLabelsFont(font);
    axisY->setTitleFont(font);

    axisX->setLabelFormat("%.0f  ");
    axisX->setTitleText(xLabel);
    axisX->setLabelsFont(font);
    axisX->setTitleFont(font);

    chart->resize(width()*0.45, height()*0.6);
    return chart;
}

QChart *WHAMForm::createLineChartIdx(const QString &title,
                                     const QString &xLabel,
                                     const QString &yLabel) const
{
    QChart *chart = new QChart();
    chart->setTitle(title);

    QFont font;
    font.setPixelSize(chartFontSize);
    chart->setTitleFont(font);

    QString name("Series ");
    int nameIndex = 0;
    int idx = 0.;
    for (const DataList &list : m_dataTable) {
        QLineSeries *series = new QLineSeries(chart);
        idx = 0;
        for (const Data &data : list) {
            series->append(idx, data.first.y());
            qDebug() << idx << data.first.y();
            idx++;
        }
        series->setName(name + QString::number(nameIndex));
        nameIndex++;
        chart->addSeries(series);
    }
//    exit(88);

    chart->createDefaultAxes();

    // Add space to label to add space between labels and axis
    QValueAxis *axisX = qobject_cast<QValueAxis*>(chart->axes(Qt::Horizontal).first());
    QValueAxis *axisY = qobject_cast<QValueAxis*>(chart->axes(Qt::Vertical).first());

    chart->axes(Qt::Horizontal).first()->setRange(axisX->min()- 0.2*axisX->min(), axisX->max() + 0.2*axisX->max());
    chart->axes(Qt::Vertical).first()->setRange(axisY->min() - 0.2*axisY->min(), axisY->max() + 0.2*axisY->max());

    Q_ASSERT(axisY);
    axisY->setLabelFormat("%.1f  ");
    axisY->setTitleText(yLabel);
    axisY->setLabelsFont(font);
    axisY->setTitleFont(font);

    axisX->setLabelFormat("%.0f  ");
    axisX->setTitleText(xLabel);
    axisX->setLabelsFont(font);
    axisX->setTitleFont(font);

    chart->resize(width()*0.45, height()*0.6);
    return chart;
}

QChart *WHAMForm::createScatterChart(const QString &title,
                                     const QString &xLabel,
                                     const QString &yLabel) const
{
    QChart *chart = new QChart();
    chart->setTitle(title);

    QFont font;
    font.setPixelSize(chartFontSize);
    chart->setTitleFont(font);

    QString name("Series ");
    int nameIndex = 0;
    for (const DataList &list : m_dataTable) {
        QScatterSeries *series = new QScatterSeries(chart);
        for (const Data &data : list)
            series->append(data.first);
        series->setName(name + QString::number(nameIndex));
        nameIndex++;

        series->setMarkerSize(10);
        chart->addSeries(series);
    }


    chart->createDefaultAxes();

    // Add space to label to add space between labels and axis
    QValueAxis *axisX = qobject_cast<QValueAxis*>(chart->axes(Qt::Horizontal).first());
    QValueAxis *axisY = qobject_cast<QValueAxis*>(chart->axes(Qt::Vertical).first());

//    chart->axes(Qt::Horizontal).first()->setRange(axisX->min(), axisX->max() + 0.5*axisX->max());
//    chart->axes(Qt::Vertical).first()->setRange(axisY->min(), axisY->max() + 0.5*axisY->max());

    Q_ASSERT(axisY);
    axisY->setLabelFormat("%.1f  ");
    axisY->setTitleText(yLabel);
    axisY->setLabelsFont(font);
    axisY->setTitleFont(font);

    axisX->setLabelFormat("%.0f  ");
    axisX->setTitleText(xLabel);
    axisX->setLabelsFont(font);
    axisX->setTitleFont(font);

    chart->effectiveSizeHint(Qt::SizeHint::MaximumSize);

    chart->resize(width()*0.45, height()*0.6);
    return chart;
}

void WHAMForm::getFlags()
{
    if(!ui.energyLineEdit->text().isEmpty()) {
        m_arguments << "-e" << ui.energyLineEdit->text();
        m_arguments << "--ce" << ui.useColEnergyComboBox->currentText();
    }

    if(ui.typeComboBox->currentText().toLower().compare("none") != 0) {
        if(ui.typeComboBox->currentText().toLower().compare("energy") == 0) {
            m_arguments << "-e2" << ui.energy2LineEdit->text();
            m_arguments << "--ce2" << ui.useColEnergy2ComboBox->currentText();
        }
        else {
            m_arguments << "--const-force2" << ui.forceConstLineEdit->text();
            m_arguments << "--cconst-force2" << ui.useColForceConstComboBox->currentText();

            m_arguments << "--variable-force2" << ui.varConstLineEdit->text();
            m_arguments << "--cvariable-force2" << ui.useColVarConstComboBox->currentText();

            m_arguments << "--variable-center2" << ui.energy2LineEdit->text();
            m_arguments << "--cvariable-center2" << ui.useColEnergy2ComboBox->currentText();
        }
    }

    if(!ui.energyLineEdit->text().isEmpty()) {
        m_arguments << "--var1-pmf" << "/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/0.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/1.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/10.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/11.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/12.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/13.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/14.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/15.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/16.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/17.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/18.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/19.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/2.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/20.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/21.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/22.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/23.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/24.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/25.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/26.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/27.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/28.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/29.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/3.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/30.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/31.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/32.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/33.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/34.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/35.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/36.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/37.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/38.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/39.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/4.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/5.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/6.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/7.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/8.psi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/9.psi";
        m_arguments << "--cvar1-pmf" << QString::number(1);
    }
    if(!ui.energyLineEdit->text().isEmpty()) {
        m_arguments << "--var2-pmf" << "/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/0.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/1.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/10.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/11.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/12.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/13.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/14.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/15.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/16.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/17.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/18.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/19.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/2.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/20.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/21.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/22.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/23.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/24.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/25.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/26.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/27.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/28.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/29.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/3.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/30.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/31.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/32.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/33.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/34.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/35.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/36.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/37.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/38.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/39.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/4.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/5.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/6.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/7.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/8.phi;/home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/backbone-torsions/9.phi";
        m_arguments << "--cvar2-pmf" << QString::number(1);
    }

    if(ui.tempeatureCheckBox->isChecked()) {
        m_arguments << "-T" << ui.temperatureFileLineEdit->text();
    }
    else {
        m_arguments << "-t" << QString::number(ui.temperatureSpinBox->value());
    }

    m_arguments << "--units" << ui.unitComboBox->currentText().toLower();

    QString stringEtol = QString::number(m_eTolSpinbox->value());
    QString string_gExp = QString::number(m_eTolSpinbox->getExp());
    m_arguments << "--tolerance" << QString(stringEtol+"e"+string_gExp );

    m_arguments << "-b" << QString::number(ui.binSpinBox->value());

    m_arguments << "--max-it" << QString::number(ui.binSpinBox->value());

}

/*
void WHAMForm::getSCFType()
{
    QWidget *w = ui.tabWidget->widget(0);
    QList<QRadioButton *> radioButton = w->findChildren<QRadioButton *>();
    foreach (QRadioButton *r, radioButton) {
        if(r->objectName().contains("SCFRadioButton", Qt::CaseSensitive)) {
            if(r->isChecked()) {

                if(r->objectName().contains("direct")) m_scfType = "direct";
                else if(r->objectName().contains("newton")) m_scfType = "newton";
                else m_scfType = "mdiis";

            }
        }
    }
}
*/

void WHAMForm::mouseDoubleClickEvent(QMouseEvent *event)
{

}

void WHAMForm::mousePressEvent(QMouseEvent *event)
{
    QPoint pos = event->pos();

    QWidget *w = ui.tabWidget->widget(2);

    for (auto i=0;i<m_charts.count();i++) {
        QRect rect =  m_charts.at(i)->rect();

        qDebug() << pos << rect;
    }


}

void WHAMForm::on_energyPushButton_clicked()
{
    FindFileDialog findfile(ui.energyLineEdit);
    findfile.exec();

}

// deletar
void WHAMForm::maximize(int state)
{
    /*
    if(state == Qt::Checked) {
        QWidget  *checkBoxChild = qobject_cast<QWidget *>(sender());
        QWidget  *wChild = checkBoxChild->parentWidget();
        qDebug() << "MAXIMIZE: " << wChild->objectName() << sender();

        QWidget *w = ui.tabWidget->widget(2);
        QGridLayout *layout = w->findChildren<QGridLayout *>().at(0);
        //layout->addLayout(vlayout,1,0);
        for (QWidget *widget : qAsConst(m_charts))
            layout->removeWidget(widget);

        m_charts.enqueue(m_charts.dequeue());

        const int n = m_charts.count();
        int count = 0;
        for (int i = 0; i < n; ++i) {
            if(m_charts[i] == wChild) {
                qDebug() << "OPENING NEW WINDOW " << wChild->objectName();
                checkBoxChild->hide();

                ChartWindow *chartWindow = new ChartWindow(m_charts[i]);
                chartWindow->setAttribute(Qt::WA_DeleteOnClose, true);

                connect(chartWindow, SIGNAL(accepted()), this, SLOT(closeDialog()));

                chartWindow->setWindowTitle(wChild->objectName());
                chartWindow->setWindowFlag(Qt::WindowMaximizeButtonHint);
                chartWindow->setModal(false);
                chartWindow->show();

                m_chartsDialog << chartWindow;

            }
            else {
                QCheckBox *checkBoxChild_i = m_charts[i]->findChildren<QCheckBox *>().at(0);
                if(checkBoxChild_i->checkState() == Qt::Checked) continue;
                qDebug() << "REORGANIZING LAYOUT: " << count << count/2 << count%2;
                layout->addWidget(m_charts[i], count/2, count%2);
                count++;
            }
        }
    }
    */
   return ;
}

void WHAMForm::restoreLayout()
{
    /*
    QWidget *widget = qobject_cast<QWidget *>(sender());
    ChartView *chartview = widget->findChildren<ChartView *>().at(0);;
    qDebug() << "restore layout: " << widget->objectName();
    QWidget *w = ui.tabWidget->widget(2);
//    QGridLayout *layout= qobject_cast<QGridLayout*>(w);
    QGridLayout *layout = w->findChildren<QGridLayout *>().at(0);
    layout->addWidget(chartview,1,0);
    */
}

void WHAMForm::on_tempPushButton_clicked()
{
    FindFileDialog findfile(ui.temperatureFileLineEdit);
    findfile.exec();
}


void WHAMForm::on_abortPushButton_clicked()
{

    qInfo() << "Process Canceled!!";
    process->kill();
    process->waitForFinished();

    emit currentStatusChanged(m_idx, 13);

    ui.runPushButton->setEnabled(true);
    ui.abortPushButton->setEnabled(false);
    ui.energyLineEdit->setEnabled(true);
    ui.tempPushButton->setEnabled(true);

    enableTab("outputTab", false);

//    ui.tabWidget->setTabEnabled(2,false);
}

void WHAMForm::on_runPushButton_clicked()
{
//    processFinished(0, QProcess::NormalExit);
//    return;


    QString runBin = "/home/moloch/MEGA/QT5/MBAR/bin/build/mbar";
    runBin = g_gambiarra;
    QStringList arguments;

    QFileInfo checkBin(runBin);

    if ( ! (checkBin.exists() ||  checkBin.isFile())) {
        QMessageBox::critical(nullptr, QObject::tr("Executable not found!"),
                              "Executable " + runBin + " not exist!!", QMessageBox::Cancel);
        //return true;
    }
    else if( ! checkBin.isExecutable()) {
        QMessageBox::critical(nullptr, QObject::tr("Executable not found!"),
                              "There not permission to " + runBin + " run!!", QMessageBox::Cancel);
    }
    else {
        QMessageBox msgBox;
        msgBox.setText("The binary  " + runBin + "doesnt exist!!");

        //return false;
    }



    fileName = ui.energyLineEdit->text();
//    if (fileName != "")
    if (true)
    {
        m_tempDir.setAutoRemove(true);
        if(!m_tempDir.isValid()) {
            qDebug() << "TEMPORARY PATH: " << m_tempDir.errorString();
            QMessageBox::critical(nullptr, QObject::tr("Cannot Criate Directory"),
                                  m_tempDir.errorString(), QMessageBox::Cancel);
        }

        m_outputFileName = m_tempDir.filePath(m_title.replace(" ", "_"));
        qDebug() << "TEMPORARY FILEPATH: " << m_outputFileName;

//        if (QFile::exists(fileName))
        if (true)
        {
            qDebug() << m_outputFileName;

            arguments << "-i" << fileName << m_outputFileName;

            arguments.clear();

            qDebug() << arguments;
            arguments.clear();
            arguments << "/tmp";

            ui.logTextEdit->clear();
            enableTab("logTab", true);
//            ui.tabWidget->setTabEnabled(1,false);

            m_charts.clear();
            m_chartsDialog.clear();

            /*
            QList<QWidget *> wList= ui.tabWidget->widget(2)->findChildren<QWidget *>();
            foreach(QWidget * widget, wList)
            {
                delete widget;
            }
            */

            m_arguments.clear();
            getFlags();
            //deletar
            m_arguments << " -repl-file /home/moloch/MEGA/PHD_THESIS/pymbar-examples-master/parallel-tempering-2dpmf/data/replica-indices --corr-traj yes";

            process->setProcessChannelMode(QProcess::MergedChannels);
//            process->start("ls", arguments);
            qDebug() << "ARGUMENTS: " << m_arguments;

            arguments.clear();
            //arguments << "-e" << ".";
            //arguments << "-b" << m_nBinValue;
            m_arguments << "-o" << m_outputFileName;

            qDebug() << "\n\n\n\n\n\n\n\n" << runBin << m_arguments << "\n\n\n\n\n\n";
            m_elapsedTimer.start();
            process->start(runBin, m_arguments);

        }
        else
        {
            QMessageBox::warning(this, "Failed", "Failed to open energy file.");
        }
    }
    else
    {
        QMessageBox::warning(this, "Failed", "No energy file is selected.");
    }
}

void WHAMForm::on_directSCFRadioButton_toggled(bool checked)
{
//    if(checked) m_scfType = "direct";
}

void WHAMForm::on_mdiisSCFRadioButton_toggled(bool checked)
{
//    if(checked) m_scfType = "mdiis";
}

void WHAMForm::on_newtonSCFRadioButton_toggled(bool checked)
{
//    if(checked) m_scfType = "newton";
}

void WHAMForm::processStarted()
{
    qDebug() << "Process started.";

    if (process->Running == 0) {
        emit currentStatusChanged(m_idx, -1);
    }
    else {
        emit currentStatusChanged(m_idx, 666);
    }

    ui.runPushButton->setEnabled(false);
    ui.abortPushButton->setEnabled(true);
    ui.abortPushButton->setStyleSheet("background-color: red");
    ui.energyLineEdit->setEnabled(false);
    ui.tempPushButton->setEnabled(false);
    ui.pmFPushButton->setEnabled(false);

}

void WHAMForm::readyReadStandardOutput()
{
    //outputText += process->readAllStandardOutput();
    //ui.logTextEdit->setText(outputText);

    outputText = process->readAllStandardOutput();
    ui.logTextEdit->append(outputText);

   ui.logTextEdit->verticalScrollBar()->setSliderPosition(ui.logTextEdit->verticalScrollBar()->maximum());
}

void WHAMForm::processFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    qDebug() << "Process finished." << exitCode << exitStatus;

    if (!QFile::exists(m_outputFileName))
    {
//        QMessageBox::information(this, "Success", "Process run successfully.");
    }
    else
    {
        QMessageBox::information(this, "Failed", "Failed to write output file: " + m_outputFileName + ".");
    }

    ui.logTextEdit->append("TEMPORARY FOLDER CREATED AT: "+m_tempDir.path());
    qint64 seconds = m_elapsedTimer.elapsed() / 1000;
    qint64 minutes = (qint64) seconds / 60;
    seconds = seconds % 60;
    ui.logTextEdit->append("TIME ELAPSED: "+QString::number(minutes)+"m"+QString::number(seconds)+"s");


    ui.runPushButton->setEnabled(true);
    ui.abortPushButton->setEnabled(false);
    ui.abortPushButton->setStyleSheet("");
    ui.energyLineEdit->setEnabled(true);
    ui.tempPushButton->setEnabled(true);

    if (process->exitCode() == 0) {
        emit currentStatusChanged(m_idx, 0);
        ui.pmFPushButton->setEnabled(true);
//        enableTab("outputTab", true);
//        ui.tabWidget->setTabEnabled(1,true);


        qDebug() << m_outputFileName;
        exit(9);

        m_dataTable = readFile(m_outputFileName, ".potential");

        m_charts.enqueue(createChartView("lines",
                                         "Histogram of Energies",
                                         "Energy (kcal / mol)",
                                         "Population"));
        m_charts[0]->setObjectName("0");


        m_dataTable = readFile(m_outputFileName, ".convergence");
        m_charts.enqueue(createChartView("linesidx",
                                         "Convergence of free-energies",
                                         "SCF steps",
                                         "Energy (kcal / mol)"));
        m_charts[1]->setObjectName("1");

        fora++;
        m_dataTable = readFile(m_outputFileName, ".temperature");
        m_charts.enqueue(createChartView("scatter",
                                         "Temperatures",
                                         "Simulation",
                                         "Temperature (K)"));
        m_charts[2]->setObjectName("2");
        fora++;
        m_dataTable = readFile(m_outputFileName, ".energy");
        m_charts.enqueue(createChartView("scatter",
                                         "Free-Energy",
                                         "Simulation",
                                         "Free-Energy (kcal / mol)"));
        m_charts[3]->setObjectName("3");
        fora++;





        m_dataTable = readFile(m_outputFileName, ".pmf1");

        m_charts.enqueue(createChartView("lines",
                                         "Potential Mean Force",
                                         "Angle (°)",
                                         "Energy (kcal / mol)"));
        m_charts[4]->setObjectName("4");
        fora++;

        m_dataTable = readFile(m_outputFileName, ".pmf2");
        m_charts.enqueue(createChartView("lines",
                                         "Potential Mean Force",
                                         "Angle (°)",
                                         "Energy (kcal / mol)"));
        m_charts[5]->setObjectName("5");
        fora++;



        Q3DSurface *graph = new Q3DSurface();

        QWidget *container = QWidget::createWindowContainer(graph, this);

        auto *m_modifier = new SurfaceGraph2(graph);
        m_modifier->enableSqrtSinModel(true);
        m_modifier->setWireframeEnabled(false);
        m_modifier->themeColorChanged(0);

        QWidget *wid = new QWidget(this);
        QHBoxLayout *lay = new QHBoxLayout(wid);
        lay->addWidget(container);
        wid->setLayout(lay);

        m_chartsPMF.enqueue(graph);



        WidgetCharts *widgetCharts = new WidgetCharts(&m_charts, &m_chartsPMF);



       ui.tabWidget->addTab(widgetCharts, "Output");




       /*

       Q3DSurface *graph = new Q3DSurface();
       QWidget *container = QWidget::createWindowContainer(graph, this);
       //! [0]


       QSize screenSize = graph->screen()->size();
       container->setMinimumSize(QSize(screenSize.width() / 2, screenSize.height() / 1.6));
       container->setMaximumSize(screenSize);
       container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
       container->setFocusPolicy(Qt::StrongFocus);

       //! [1]
       QWidget *widget = new QWidget;
       QHBoxLayout *hLayout = new QHBoxLayout(widget);
       QVBoxLayout *vLayout = new QVBoxLayout();
       hLayout->addWidget(container, 1);
       hLayout->addLayout(vLayout);
       vLayout->setAlignment(Qt::AlignTop);
       //! [1]

       widget->setWindowTitle(QStringLiteral("Surface example"));

       QGroupBox *modelGroupBox = new QGroupBox(QStringLiteral("Model"));

       QRadioButton *sqrtSinModelRB = new QRadioButton(widget);
       sqrtSinModelRB->setText(QStringLiteral("Sqrt && Sin"));
       sqrtSinModelRB->setChecked(false);

       QRadioButton *heightMapModelRB = new QRadioButton(widget);
       heightMapModelRB->setText(QStringLiteral("Height Map"));
       heightMapModelRB->setChecked(false);

       QVBoxLayout *modelVBox = new QVBoxLayout;
       modelVBox->addWidget(sqrtSinModelRB);
       modelVBox->addWidget(heightMapModelRB);
       modelGroupBox->setLayout(modelVBox);

       QGroupBox *selectionGroupBox = new QGroupBox(QStringLiteral("Selection Mode"));

       QRadioButton *modeNoneRB = new QRadioButton(widget);
       modeNoneRB->setText(QStringLiteral("No selection"));
       modeNoneRB->setChecked(false);

       QRadioButton *modeItemRB = new QRadioButton(widget);
       modeItemRB->setText(QStringLiteral("Item"));
       modeItemRB->setChecked(false);

       QRadioButton *modeSliceRowRB = new QRadioButton(widget);
       modeSliceRowRB->setText(QStringLiteral("Row Slice"));
       modeSliceRowRB->setChecked(false);

       QRadioButton *modeSliceColumnRB = new QRadioButton(widget);
       modeSliceColumnRB->setText(QStringLiteral("Column Slice"));
       modeSliceColumnRB->setChecked(false);

       QVBoxLayout *selectionVBox = new QVBoxLayout;
       selectionVBox->addWidget(modeNoneRB);
       selectionVBox->addWidget(modeItemRB);
       selectionVBox->addWidget(modeSliceRowRB);
       selectionVBox->addWidget(modeSliceColumnRB);
       selectionGroupBox->setLayout(selectionVBox);

       QSlider *axisMinSliderX = new QSlider(Qt::Horizontal, widget);
       axisMinSliderX->setMinimum(0);
       axisMinSliderX->setTickInterval(1);
       axisMinSliderX->setEnabled(true);
       QSlider *axisMaxSliderX = new QSlider(Qt::Horizontal, widget);
       axisMaxSliderX->setMinimum(1);
       axisMaxSliderX->setTickInterval(1);
       axisMaxSliderX->setEnabled(true);
       QSlider *axisMinSliderZ = new QSlider(Qt::Horizontal, widget);
       axisMinSliderZ->setMinimum(0);
       axisMinSliderZ->setTickInterval(1);
       axisMinSliderZ->setEnabled(true);
       QSlider *axisMaxSliderZ = new QSlider(Qt::Horizontal, widget);
       axisMaxSliderZ->setMinimum(1);
       axisMaxSliderZ->setTickInterval(1);
       axisMaxSliderZ->setEnabled(true);

       QComboBox *themeList = new QComboBox(widget);
       themeList->addItem(QStringLiteral("Qt"));
       themeList->addItem(QStringLiteral("Primary Colors"));
       themeList->addItem(QStringLiteral("Digia"));
       themeList->addItem(QStringLiteral("Stone Moss"));
       themeList->addItem(QStringLiteral("Army Blue"));
       themeList->addItem(QStringLiteral("Retro"));
       themeList->addItem(QStringLiteral("Ebony"));
       themeList->addItem(QStringLiteral("Isabelle"));

       QGroupBox *colorGroupBox = new QGroupBox(QStringLiteral("Custom gradient"));

       QLinearGradient grBtoY(0, 0, 1, 100);
       grBtoY.setColorAt(1.0, Qt::black);
       grBtoY.setColorAt(0.67, Qt::blue);
       grBtoY.setColorAt(0.33, Qt::red);
       grBtoY.setColorAt(0.0, Qt::yellow);
       QPixmap pm(24, 100);
       QPainter pmp(&pm);
       pmp.setBrush(QBrush(grBtoY));
       pmp.setPen(Qt::NoPen);
       pmp.drawRect(0, 0, 24, 100);
       QPushButton *gradientBtoYPB = new QPushButton(widget);
       gradientBtoYPB->setIcon(QIcon(pm));
       gradientBtoYPB->setIconSize(QSize(24, 100));

       QLinearGradient grGtoR(0, 0, 1, 100);
       grGtoR.setColorAt(1.0, Qt::darkGreen);
       grGtoR.setColorAt(0.5, Qt::yellow);
       grGtoR.setColorAt(0.2, Qt::red);
       grGtoR.setColorAt(0.0, Qt::darkRed);
       pmp.setBrush(QBrush(grGtoR));
       pmp.drawRect(0, 0, 24, 100);
       QPushButton *gradientGtoRPB = new QPushButton(widget);
       gradientGtoRPB->setIcon(QIcon(pm));
       gradientGtoRPB->setIconSize(QSize(24, 100));

       QHBoxLayout *colorHBox = new QHBoxLayout;
       colorHBox->addWidget(gradientBtoYPB);
       colorHBox->addWidget(gradientGtoRPB);
       colorGroupBox->setLayout(colorHBox);

       vLayout->addWidget(modelGroupBox);
       vLayout->addWidget(selectionGroupBox);
       vLayout->addWidget(new QLabel(QStringLiteral("Column range")));
       vLayout->addWidget(axisMinSliderX);
       vLayout->addWidget(axisMaxSliderX);
       vLayout->addWidget(new QLabel(QStringLiteral("Row range")));
       vLayout->addWidget(axisMinSliderZ);
       vLayout->addWidget(axisMaxSliderZ);
       vLayout->addWidget(new QLabel(QStringLiteral("Theme")));
       vLayout->addWidget(themeList);
       vLayout->addWidget(colorGroupBox);


       SurfaceGraph *modifier = new SurfaceGraph(graph);


       QObject::connect(sqrtSinModelRB, &QRadioButton::toggled,
                        modifier, &SurfaceGraph::enableSqrtSinModel);
       QObject::connect(modeNoneRB, &QRadioButton::toggled,
                        modifier, &SurfaceGraph::toggleModeNone);
       QObject::connect(modeItemRB,  &QRadioButton::toggled,
                        modifier, &SurfaceGraph::toggleModeItem);
       QObject::connect(modeSliceRowRB,  &QRadioButton::toggled,
                        modifier, &SurfaceGraph::toggleModeSliceRow);
       QObject::connect(modeSliceColumnRB,  &QRadioButton::toggled,
                        modifier, &SurfaceGraph::toggleModeSliceColumn);
       QObject::connect(axisMinSliderX, &QSlider::valueChanged,
                        modifier, &SurfaceGraph::adjustXMin);
       QObject::connect(axisMaxSliderX, &QSlider::valueChanged,
                        modifier, &SurfaceGraph::adjustXMax);
       QObject::connect(axisMinSliderZ, &QSlider::valueChanged,
                        modifier, &SurfaceGraph::adjustZMin);
       QObject::connect(axisMaxSliderZ, &QSlider::valueChanged,
                        modifier, &SurfaceGraph::adjustZMax);
       QObject::connect(themeList, SIGNAL(currentIndexChanged(int)),
                        modifier, SLOT(changeTheme(int)));
       QObject::connect(gradientBtoYPB, &QPushButton::pressed,
                        modifier, &SurfaceGraph::setBlackToYellowGradient);
       QObject::connect(gradientGtoRPB, &QPushButton::pressed,
                        modifier, &SurfaceGraph::setGreenToRedGradient);

       modifier->setAxisMinSliderX(axisMinSliderX);
       modifier->setAxisMaxSliderX(axisMaxSliderX);
       modifier->setAxisMinSliderZ(axisMinSliderZ);
       modifier->setAxisMaxSliderZ(axisMaxSliderZ);

       sqrtSinModelRB->setChecked(true);
       modeItemRB->setChecked(true);
       themeList->setCurrentIndex(2);

//       SidePanel *sidePanel = new SidePanel();
//       auto* anyLayout = new QVBoxLayout();
//       QLineEdit *e = new QLineEdit();
//       anyLayout->addWidget(e);
//       anyLayout->addWidget(new QLineEdit("Button in Section", sidePanel));

//       sidePanel->setContentLayout(*vLayout);



//       QPainter painter(this);
   //    painter.fillRect(pm.rect(), Qt::transparent);
//       painter.fillRect(container->rect(), Qt::transparent);
   //    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
   //    painter.drawPixmap(imagePos(pm), pm);
       //graphicsView->grab().save("asdf.png");



       QPixmap pm2(widget->size());


       pm = container->grab();
       pm.save("asdf.png");

//       widget->render(&painter);
       pm = widget->grab();
       pm.save("asdf2.png");

       pm = modifier->grab();
       pm.save("asdf3.png");


       QImage im = QImage(graph->renderToImage());

//       QPainter painter(&pm2);

//       painter.fillRect(pm.rect(), Qt::transparent);

//       painter.drawImage(this->rect(), im, this->rect());

//       pm.save("asdf4.png");

       pm = QPixmap::fromImage(graph->renderToImage());
       pm.save("asdf5.png");

       QImage image = graph->renderToImage();
       image.save("asdf6.png");



       widget->show();
       */

//       SurfaceWidget *surfaceWidget = new SurfaceWidget();
//       surfaceWidget->show();

//       painter.end();

//       WidgetCharts *widgetChartsPMF = new WidgetCharts(&m_chartsPMF);



//      ui.tabWidget->addTab(widgetChartsPMF, "PMF");



        //deletar makeOutput2();

    }
    else {
        emit currentStatusChanged(m_idx, 1);
    }
}

void WHAMForm::processError(QProcess::ProcessError error)
{
    int errorInt = error;
    qDebug() << "PROCESS ERROR: " << errorInt;
    if (error == 0) {
        emit currentStatusChanged(m_idx, 10);
    }
    else if (error == 1) {
        emit currentStatusChanged(m_idx, 11);
    }
    else {
        emit currentStatusChanged(m_idx, 12);
    }
}



static int g_exp = 0;
static int g_last = 0;

//! [0]
MySpinBox::MySpinBox(QWidget *parent)
    : QSpinBox(parent)
{
}

void MySpinBox::setExp(int exp)
{
     g_exp = exp;
     this->textFromValue(this->value());
}

int MySpinBox::getExp() const
{
    return g_exp;
}

int MySpinBox::valueFromText(const QString &text) const
{
    static const QRegularExpression regExp(tr("(\d+)(\s*[xx]\s*\d+)?"));
    //static const QRegularExpression regExp(tr("(\\d+)([eE][+-]?\\d+)?"));
    Q_ASSERT(regExp.isValid());

    const QRegularExpressionMatch match = regExp.match(text);

    qDebug() << match.isValid();
    if (match.isValid())
        return match.captured(1).toInt();
    return 0;
}

QString MySpinBox::textFromValue(int value) const
{
    if (value == 1 && g_last == 9) {
        g_exp++;
        g_last = value;
        return tr("%1e%2").arg(value).arg(g_exp);
    }
    else if (value == 9 && g_last == 1) {
        g_exp--;
        g_last = value;
        return tr("%1e%2").arg(value).arg(g_exp);
    }
    g_last = value;
    return tr("%1e%2").arg(value).arg(g_exp);
}

void WHAMForm::on_tempeatureCheckBox_stateChanged(int state)
{
    if(state == Qt::Unchecked) {
        ui.temperatureFileLineEdit->setEnabled(false);
        ui.tempPushButton->setEnabled(false);
        ui.temperatureSpinBox->setEnabled(true);

        //if(ui.umbrellaCheckBox->checkState() == Qt::Unchecked) {
        //    ui.energyLineEdit->setEnabled(true);
        //    ui.energyPushButton->setEnabled(true);
       // }
       // else {
       //     ui.energyLineEdit->setEnabled(false);
        //    ui.energyPushButton->setEnabled(false);
        //}
//        ui.temperatureLineEdit->setEnabled(true);
        qDebug() <<"Radio Button Temp is Checked: " << state;
    }
    else {
        ui.temperatureFileLineEdit->setEnabled(true);
        ui.tempPushButton->setEnabled(true);
        ui.temperatureSpinBox->setEnabled(false);

        //if(ui.umbrellaCheckBox->checkState() == Qt::Checked) {
        //    ui.energyLineEdit->setEnabled(true);
        //    ui.energyPushButton->setEnabled(true);
       // }
       // else {
       //     ui.energyLineEdit->setEnabled(false);
       //     ui.energyPushButton->setEnabled(false);
       // }
//        ui.temperatureLineEdit->setEnabled(false);
        qDebug() <<"Radio Button Temp is Checked: " << state;
    }
}

void WHAMForm::on_energy2PushButton_clicked()
{
    FindFileDialog findfile(ui.energy2LineEdit);
    findfile.exec();
}

void WHAMForm::on_varConstPushButton_clicked()
{
    FindFileDialog findfile(ui.varConstLineEdit);
    findfile.exec();
}

void WHAMForm::on_forceConstPushButton_clicked()
{
    FindFileDialog findfile(ui.forceConstLineEdit);
    findfile.exec();
}

void WHAMForm::on_typeComboBox_currentIndexChanged(const QString &typeEnergy)
{
    if(typeEnergy.toLower().compare("none") == 0) {
        ui.energy2LineEdit->setEnabled(false);
        ui.useColEnergy2ComboBox->setEnabled(false);
        ui.energy2PushButton->setEnabled(false);
        ui.varConstLineEdit->setEnabled(false);
        ui.useColVarConstComboBox->setEnabled(false);
        ui.varConstPushButton->setEnabled(false);
        ui.forceConstLineEdit->setEnabled(false);
        ui.useColForceConstComboBox->setEnabled(false);
        ui.forceConstPushButton->setEnabled(false);
        ui.energy2Label->setText("Variable Center");
    }
    else if(typeEnergy.toLower().compare("energy") == 0) {
        ui.energy2LineEdit->setEnabled(true);
        ui.useColEnergy2ComboBox->setEnabled(true);
        ui.energy2PushButton->setEnabled(true);
        ui.varConstLineEdit->setEnabled(false);
        ui.useColVarConstComboBox->setEnabled(false);
        ui.varConstPushButton->setEnabled(false);
        ui.forceConstLineEdit->setEnabled(false);
        ui.useColForceConstComboBox->setEnabled(false);
        ui.forceConstPushButton->setEnabled(false);
        ui.energy2Label->setText("Energy Path 2");
    }
    else {
        ui.energy2LineEdit->setEnabled(true);
        ui.useColEnergy2ComboBox->setEnabled(true);
        ui.energy2PushButton->setEnabled(true);
        ui.varConstLineEdit->setEnabled(true);
        ui.useColVarConstComboBox->setEnabled(true);
        ui.varConstPushButton->setEnabled(true);
        ui.forceConstLineEdit->setEnabled(true);
        ui.useColForceConstComboBox->setEnabled(true);
        ui.forceConstPushButton->setEnabled(true);
        ui.energy2Label->setText("Variable Center");
    }

}

void WHAMForm::on_pmFPushButton_clicked()
{
    QDialog dialog;
    ui_pmf.setupUi(&dialog);
    dialog.exec();

}

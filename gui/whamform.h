#ifndef WHAMFORM_H
#define WHAMFORM_H

#include <QWidget>
#include <QScrollBar>
#include <QProcess>
#include <QQueue>

#include <QTemporaryDir>

#include <QMouseEvent>

#include <QElapsedTimer>

#include "../core/core.h"

#include "../charts/chart.h"
#include "../charts/chartview.h"

#include "q3dsurface.h"
#include "widgetcharts.h"

#include "ui_whamform.h"
#include "ui_pmfdialog.h"

class MySpinBox;

typedef QPair<QPointF, QString> Data;
typedef QList<Data> DataList;
typedef QList<DataList> DataTable;

class WHAMForm : public QWidget
{
    Q_OBJECT
public:
    explicit WHAMForm(int idx, QString method, QString title, QWidget *parent = nullptr);
    ~WHAMForm();

    const int &getIndex() const {return m_idx;}
    const QString &getTitle() const {return m_title;}

    QTemporaryDir m_tempDir;


private:
    void makeOutput();
    void fillComboBox();
    void enableTab(QString s, bool b);

    Ui::WHAMWidgetForm ui;
    Ui::pmfDialogForm ui_pmf;

    int m_idx;
    QString m_title;
    QString m_method;
    QString m_name;

    QString outputText;

    QString fileName;
    QString m_outputFileName;
    QString m_prefixFileName;

    MySpinBox *m_eTolSpinbox;

    QStringList m_arguments;

    /*

    QString m_scfType;
    QString m_energyPath;
    QString m_temperaturePath;
    QString m_temperatureValue;

    QString m_etolValue;
    QString m_nBinValue;
    QString m_maxItValue;
    */

    QProcess* process;

    QElapsedTimer m_elapsedTimer;

    int m_listCount;
    int m_valueMax;
    int m_valueCount;
    DataTable m_dataTable;

    Chart *chart_energy;
    Chart *chart_v1;
    Chart *chart_v2;
    Chart *chart_histEnergy;

    DataTable generateRandomData(int listCount, int valueMax, int valueCount) const;

    DataTable readFile(QString folder, QString type) const;

    QQueue<ChartView *> m_charts;
    QQueue<Q3DSurface *> m_chartsPMF;
    QList<QWidget *> m_chartsDialog;
    QGridLayout *m_layouts;

    ChartView *createChartView(const QString &type,
                               const QString &title,
                               const QString &xLabel,
                               const QString &yLabel) const;
    QWidget *createChartView2(const QString &type,
                              const QString &title,
                              const QString &xLabel,
                              const QString &yLabel) const;
    QChart *createLineChart(const QString &title,
                            const QString &xLabel,
                            const QString &yLabel) const;
    QChart *createLineChartIdx(const QString &title,
                               const QString &xLabel,
                               const QString &yLabel) const;
    QChart *createScatterChart(const QString &title,
                               const QString &xLabel,
                               const QString &yLabel) const;

    void getFlags();

    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

signals:
    void currentStatusChanged(int idx, int status);

public slots:

private slots:
    void on_energyPushButton_clicked();
    void on_tempPushButton_clicked();
    void on_abortPushButton_clicked();
    void on_runPushButton_clicked();
    void on_directSCFRadioButton_toggled(bool checked);
    void on_mdiisSCFRadioButton_toggled(bool checked);
    void on_newtonSCFRadioButton_toggled(bool checked);

    void processStarted();
    void readyReadStandardOutput();
    void processFinished(int exitCode, QProcess::ExitStatus exitStatus);
    void processError(QProcess::ProcessError error);
    void on_tempeatureCheckBox_stateChanged(int state);

    void maximize(int state);
    void makeOutput2();
    void closeDialog();

    void restoreLayout();
    void on_energy2PushButton_clicked();
    void on_varConstPushButton_clicked();
    void on_forceConstPushButton_clicked();
    void on_typeComboBox_currentIndexChanged(const QString &typeEnergy);
    void on_pmFPushButton_clicked();
};

class MySpinBox : public QSpinBox
{
    Q_OBJECT

public:
    explicit MySpinBox(QWidget *parent = nullptr);

    void setExp(int exp);

    int getExp() const;

    int valueFromText(const QString &text) const override;
    QString textFromValue(int value) const override;
};

#endif // WHAMFORM_H

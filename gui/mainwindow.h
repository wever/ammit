#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QStackedLayout>
#include <QLabel>
#include <QComboBox>
#include <QTableView>
#include <QGroupBox>
#include <QSqlRelationalTableModel>
#include <QTimer>
#include <QPushButton>

#include "whamform.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    enum ModuleRow {
        MODULEID,
        TITLE,
        METHODID,
        STATUS
    };
    enum MethodRow {
        ID,
        METHOD,
        PROPERTY
    };

    WHAMForm *whamform;

private slots:
    void updateHeader(QModelIndex idIndex, int a, int b);
    void methodChanged(int row);
    //void tableViewSelection(const QModelIndex &currentIndex);
    void tableViewSelection(const QModelIndex &currentIndex, const QModelIndex &deselected);
    void addModule();
    void addModule1();
    void removeModule();

    void setModuleStatus(int moduleId,int value);
    bool setModulesStatusAll(const int value);

    void nextRow();
    void previousRow();

    void gambiarra();

private:

    void adjustHeader();
    void removeModuleFromDB(QModelIndex index);

    const int getCurrentMethodIndex();
    const QString getCurrentMethodName();
    const int getCurrentMethodProperty();

    const int getCurrentModuleIndex();
    const int getCurrentModuleRow();
    const QString getCurrentModuleTitle();
    const QString getCurrentModuleMethodName();
    const int getCurrentModuleStatus();

    QGroupBox *createModulesGroupBox();
    QGroupBox *createMethodGroupBox();
    QGroupBox *createViewGroupBox();

    void initView();
    bool addView(QModelIndex index);

    QHash<QString,int> *m_mapIdx;

    void createMenuBar();
    void decreaseModulesCount(QModelIndex artistIndex);
    void showImageCover();
    void refreshView();
    void resultsGraph();

    QSqlRelationalTableModel *model;
    QTableView *m_modules;
    QComboBox *m_method;
    QStackedLayout *m_view;
    QTimer mTimerSysInfo;

    QPushButton *m_addButton;
    QPushButton *m_delButton;

    int startDelayStatusBarMs;
    int updateSeriesDelayStatusBarMs;

    int memoryAverage;
    int cpuLoadAverage;
    QLabel *sysInfoLabel;


   QString contourStyle = "QListView::item:selected {"
                   "border: 1px solid #6a6ea9;"
                   "background-color: gray;"
                   "border-radius: 10px;""}";
                   //"color: white;""}");

signals:

public slots:
   void sysInfo();





};

#endif // MAINWINDOW_H

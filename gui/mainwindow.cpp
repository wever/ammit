#include "mainwindow.h"
#include "adddialog.h"
#include "core/sysinfo/sysinfo.h"
#include "gui/mbarform.h"
#include "gui/whamform.h"

#include <QHBoxLayout>
#include <QStatusBar>
#include <QDebug>
#include <QApplication>
#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QSqlRecord>
#include <QHeaderView>
#include <QPushButton>

const int highMemoryPercent = 80;
const int highCpuPercent = 80;

const int g_visibleMethodColumnIdx = 1;
const int g_relationModelIdx = 2;
int g_lastMethodRow;
QModelIndex g_lastModule;
int g_lastModuleRow;
QModelIndex g_lastLastModuleRow;

extern int g_uniqueModuleId;
extern int g_defaultStatus;

QString g_gambiarra = "/home/moloch/MEGA/QT5/MBAR/bin/build/mbar";

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
    startDelayStatusBarMs(500),
    updateSeriesDelayStatusBarMs(500),
    memoryAverage(0),
    cpuLoadAverage(0)
{
    qDebug() << "MainWindow Thread: " << this->thread();
    setObjectName("MainWindow");

    // moduleTable = (moduleid int primary key, title varchar(50), courseid int)
    // courseTable = (id int primary key, course varchar(40), modulescount int)
    const QString methodTable = "methods";
    const QString moduleTable = "modules";
    model = new QSqlRelationalTableModel(this);
    model->setTable(moduleTable);
    /* specifies that column 2 in table modules is a foreign key that
     * maps with field id of table course, and that the view should
     * present the course's name field to the user*/
    model->setRelation(g_relationModelIdx, QSqlRelation(methodTable, "id", "method"));
    model->select();

    QGroupBox *method = createMethodGroupBox();
    QGroupBox *modules = createModulesGroupBox();
    QGroupBox *view = createViewGroupBox();

    int setMethod = 0;
    m_method->setCurrentIndex(setMethod);

    g_lastMethodRow = setMethod;
    initView();
    g_uniqueModuleId = model->rowCount();
    g_defaultStatus = -1;

    connect(model, &QSqlRelationalTableModel::rowsInserted,
            this, &MainWindow::updateHeader);
    connect(model, &QSqlRelationalTableModel::rowsRemoved,
            this, &MainWindow::updateHeader);

    QGridLayout *layout = new QGridLayout;
    layout->addWidget(method, 0, 0);
    layout->addWidget(modules, 1, 0);
    layout->addWidget(view, 0, 1, 2, 1);
    //layout->setColumnStretch(0, 0);
    layout->setColumnStretch(1, 1);
    //layout->setColumnMinimumWidth(1, 900);
    layout->setColumnMinimumWidth(0, 250);

    QWidget *widget = new QWidget;
    widget->setLayout(layout);
    setCentralWidget(widget);
    createMenuBar();

    QString toolTipString;
    QTextStream ss(&toolTipString);
    ss.setFieldAlignment(QTextStream::AlignLeft);
    int nFieldWidth = 30;
    ss.setFieldWidth(nFieldWidth);
    ss << "Status -1:" << "Idle." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth);
    ss << "Status 0:" << "Successful." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth-2);
    ss << "Status 1:" << "Return Error." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth);
    ss << "Status 10:" << "Process: Failed to Start." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth);
    ss << "Status 11:" << "Process: Crashed." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth);
    ss << "Status 12:" << "Process: Unknown Error." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth);
    ss << "Status 13:" << "Process: Canceled by User." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth);
    ss << "Status 666:" << "Process Running." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth);
    ss << "Status 2:" << "SCF Failed." << qSetFieldWidth(0) << "\n" <<qSetFieldWidth(nFieldWidth);
    m_modules->horizontalHeader()->setToolTip(ss.readAll());

    sysInfoLabel = new QLabel;

    SysInfo::instance().init();

    statusBar()->addPermanentWidget(sysInfoLabel);
    statusBar()->showMessage("Status Bar");

    mTimerSysInfo.setInterval(updateSeriesDelayStatusBarMs);
    connect(&mTimerSysInfo, &QTimer::timeout,
             this, &MainWindow::sysInfo);
    mTimerSysInfo.start(startDelayStatusBarMs);

    setModulesStatusAll(g_defaultStatus);


    //showImageCover();
    resize(850, 400);
    setWindowTitle(QApplication::applicationName());

    setAttribute(Qt::WA_DeleteOnClose);



    //deletarrrrrrr
    addModule1();
}

MainWindow::~MainWindow()
{
    qDebug() << "DESTROYING MAINWINDOW";
    for(int i = m_view->count(); i >= 0; i--)
    {
        QWidget* widget = m_view->widget(i);
        widget->deleteLater();
    }
}

void MainWindow::updateHeader(QModelIndex, int, int)
{
    adjustHeader();
}

QGroupBox *MainWindow::createMethodGroupBox()
{
    m_method = new QComboBox;
    m_method->setModel(model->relationModel(g_relationModelIdx));
    m_method->setModelColumn(g_visibleMethodColumnIdx);
    //m_method->setFrame(0);

    connect(m_method, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::methodChanged);


    QGroupBox *box = new QGroupBox(tr("Method"));

    QGridLayout *layout = new QGridLayout;
    layout->addWidget(m_method, 0, 0);
    box->setLayout(layout);

    return box;
}

void MainWindow::methodChanged(int row)
{
    getCurrentMethodIndex();
    getCurrentMethodName();
    getCurrentMethodProperty();

    qDebug() << "CHANGE METHOD ROW: " << row << "model->row: "<< model->rowCount() << g_lastModule.row();
    if (row > 0) {
        g_lastMethodRow = row;

        model->setFilter("method = '" + getCurrentMethodName() + '\'') ;


        int rowModule = g_lastModule.row();
        if (rowModule <= model->rowCount()) m_modules->selectRow(rowModule);
        else m_modules->selectRow(rowModule);
        m_modules->scrollToBottom();
    } else {
        g_lastMethodRow = 0;

        model->setFilter(QString());
        m_modules->selectRow(g_lastModule.row());
        m_modules->scrollToBottom();
        return;
    }
}

void MainWindow::tableViewSelection(const QModelIndex &currentIndex, const QModelIndex &deselected)
{

    int moduleId;
    QString title;
    if (deselected.row() >= 0) {
        g_lastModule = currentIndex;
        g_lastModuleRow =  currentIndex.row();

        QSqlRecord record = model->record(currentIndex.row());

        moduleId = record.value("moduleid").toInt();
        title = record.value("title").toString();
    }
    else {

        QSqlRecord record = model->record(g_lastModuleRow);

        // ver
        for(int i=0;i<8;i++) {
            qDebug() << "model index: " << m_modules->model()->index(i,1).data().toString() << g_lastModule.data().toString();
            title = m_modules->model()->index(i,1).data().toString();
            QString titleLast = g_lastModule.data().toString();
            if (title.compare(titleLast) == 0) {
                m_modules->selectRow(i);
                break;
            }
        }
    }
    qDebug() << "mudou: " << deselected.row() << currentIndex.row();

//    model->submitAll();


    int id;
    int nStack = m_view->count();
    for(int i=0;i<nStack;i++) {
        QWidget *w = m_view->widget(i);
        auto* myWidget = qobject_cast<WHAMForm*>(w);
        id = myWidget->getIndex();
        qDebug() << "show input :" << i << "id: " << id << "moduleid: " << moduleId <<  "title: " << myWidget->getTitle() << "title: " << title << g_uniqueModuleId;
        if (id == moduleId) {
            m_view->setCurrentIndex(i);
            return;
        }
    }
    if (id==moduleId) {
        qDebug() << "#######################################################################";
    }
    else {
        qDebug() << "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@";
        return;
    }

    qDebug() << "showing module input" << currentIndex.row() << m_view->currentIndex();

}

QGroupBox *MainWindow::createModulesGroupBox()
{
    QGroupBox *box = new QGroupBox(tr("Results"));

    m_modules = new QTableView;
    m_modules->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_modules->setSortingEnabled(true);
    m_modules->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_modules->setSelectionMode(QAbstractItemView::SingleSelection);
    m_modules->setShowGrid(false);
    m_modules->verticalHeader()->hide();
    m_modules->setAlternatingRowColors(true);
    m_modules->setModel(model);
    adjustHeader();

    QLocale locale = m_modules->locale();
    locale.setNumberOptions(QLocale::OmitGroupSeparator);
    m_modules->setLocale(locale);

/*    connect(m_modules, &QTableView::clicked,
            this, &MainWindow::showModuleInput);
    connect(m_modules, &QTableView::activated,
            this, &MainWindow::showModuleInput);
*/
   connect(m_modules->selectionModel(),
           SIGNAL(currentRowChanged(const  QModelIndex &, const  QModelIndex &)),
           this, SLOT(tableViewSelection(const  QModelIndex &, const  QModelIndex &)));


    m_addButton = new QPushButton;
    m_delButton = new QPushButton;

    m_addButton->setText("ADD");
//    m_addButton->setShortcut(Qt::Key_Home);

    m_delButton->setText("REMOVE");
//    m_delButton->setShortcut(Qt::Key_Delete);

    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_delButton);

    QVBoxLayout *moduleLayout = new QVBoxLayout;
    moduleLayout->addLayout(buttonLayout);
    moduleLayout->addWidget(m_modules, 0, Qt::AlignJustify);
    box->setLayout(moduleLayout);

    connect(m_addButton, &QPushButton::clicked,
            this, &MainWindow::addModule);
    connect(m_delButton, &QPushButton::clicked,
            this, &MainWindow::removeModule);


    return box;
}

QGroupBox *MainWindow::createViewGroupBox()
{
    QGroupBox *box = new QGroupBox(tr("View"));

    m_view = new QStackedLayout;

    QVBoxLayout *layout = new QVBoxLayout;

    layout->addLayout(m_view);

    box->setLayout(layout);


    return box;
}

void MainWindow::initView()
{
    int row = model->rowCount();

    for(int i=0; i<row;i++) {
        QSqlRecord record = model->record(i);

        int moduleId = record.value("moduleid").toInt();
        QString methodId = record.value("method").toString();

        QString title = record.value("title").toString();
        qDebug() << title;

        WHAMForm *whamform = new WHAMForm(moduleId, methodId, title);
        connect(whamform, SIGNAL(currentStatusChanged(int, int)), this, SLOT(setModuleStatus(int, int)));

        m_view->addWidget(whamform);
    }
}

bool MainWindow::addView(QModelIndex index)
{
    qDebug() << "ADDING NEW VIEW..." << g_uniqueModuleId;

    QSqlRecord record = model->record(index.row());

    QString methodId = record.value("method").toString();

    QString title = record.value("title").toString();

    qDebug() << "methodID: " << methodId << "title: " << title;

   whamform = new WHAMForm(g_uniqueModuleId, methodId, title, this);
   connect(whamform, SIGNAL(currentStatusChanged(int, int)), this, SLOT(setModuleStatus(int, int)));


    m_view->addWidget(whamform);

    emit(tableViewSelection(index, index));

    return true;
}

void MainWindow::createMenuBar()
{
    QAction *openAction = new QAction(tr("L&oad State..."), this);
    QAction *quitAction = new QAction(tr("&Quit"), this);

    QAction *addAction = new QAction(tr("&Add"), this);
    addAction->setShortcut(Qt::Key_Home);
    QAction *removeAction = new QAction(tr("&Remove"), this);
    removeAction->setShortcut(Qt::Key_Delete);

    QAction *nextAction = new QAction(tr("&Next"), this);
    nextAction->setShortcut(tr("Ctrl+Tab"));
    QAction *previousAction = new QAction(tr("&Previous"), this);
    previousAction->setShortcut(tr("Ctrl+Shift+Tab"));

    QAction *aboutAction = new QAction(tr("&About"), this);
    QAction *aboutQtAction = new QAction(tr("About &Qt"), this);

    openAction->setShortcut(tr("Ctrl+O"));
    openAction->setShortcut(QKeySequence::Open);
    quitAction->setShortcuts(QKeySequence::Quit);
    connect(quitAction, &QAction::triggered,
            this, &MainWindow::close);
    connect(aboutQtAction, &QAction::triggered,
            qApp, &QApplication::aboutQt);

    QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
    fileMenu->addAction(openAction);
    fileMenu->addSeparator();
    fileMenu->addAction(quitAction);


    QMenu *editMenu = menuBar()->addMenu(tr("&Edit"));
    editMenu->addAction(addAction);
    editMenu->addAction(removeAction);

    connect(addAction, &QAction::triggered,
            this, &MainWindow::addModule);
    connect(removeAction, &QAction::triggered,
            this, &MainWindow::removeModule);

    QMenu *viewMenu = menuBar()->addMenu(tr("&View"));
    viewMenu->addAction(nextAction);
    viewMenu->addAction(previousAction);

    connect(nextAction, &QAction::triggered,
            this, &MainWindow::nextRow);
    connect(previousAction, &QAction::triggered,
            this, &MainWindow::previousRow);

    QMenu *helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(aboutAction);
    helpMenu->addAction(aboutQtAction);

    //foraaaa
    //QMenu *gambiarraMenu = menuBar()->addMenu(tr("&Gambiarra"));
    //QAction *gambiarraAction = new QAction(tr("Gambiarra"), this);
    //gambiarraMenu->addAction(gambiarraAction);
    //connect(gambiarraAction, &QAction::triggered,
    //        this, &MainWindow::gambiarra);
}


void MainWindow::addModule()
{
    qDebug() << "ADDING MODULE: ";
    AddDialog *dialog = new AddDialog(model, this);
    int accepted = dialog->exec();

    if (accepted == 1) {

        QModelIndex index = model->index(g_uniqueModuleId-1, ModuleRow::METHODID);

        QString method = index.data().toString();


        qDebug() << "index model: " << method;
        if ((method.compare(m_method->currentText()) != 0)
                && m_method->currentText().compare(QString("<all>")) != 0)
        {
            int idx = m_method->findText(method);
            m_method->setCurrentIndex(0);
        }

        m_modules->selectRow(g_uniqueModuleId-1);
        m_modules->scrollToBottom();

        QModelIndexList selection = m_modules->selectionModel()->selectedRows(0);
        QModelIndex idIndex = selection.at(0);
        qDebug() <<"aqui" << selection << g_uniqueModuleId;
        addView(idIndex);
        methodChanged(g_lastMethodRow);
    }

    //qDebug() << "accepted: " << "";
    //QTime dieTime= QTime::currentTime().addSecs(10);
    //while (QTime::currentTime() < dieTime)
        //QCoreApplication::processEvents(QEventLoop::AllEvents, 100);

    //(1);

}

void MainWindow::addModule1()
{

    /* deletarrrrrrrrrrr */

    if (1) {
        int nextId = 1;

        QString comboSelectionText = "mbar";

        QSqlRecord record = model->record();

        QSqlField f1("methodid", QVariant::Int);
        QSqlField f2("title", QVariant::String);
        QSqlField f3("moduleid", QVariant::Int);
        QSqlField f4("status", QVariant::Int);

        f1.setValue(QVariant(+1));
        f2.setValue(QVariant("asdf"));
        f3.setValue(QVariant(nextId));
        f4.setValue(QVariant(g_defaultStatus));
        record.append(f1);
        record.append(f2);
        record.append(f3);
        record.append(f4);

    //    qDebug() << record;
        qDebug() << f1.value() << f2.value() << f3.value();

        model->insertRecord(-1, record);
    }
    /* deletar */


    //descomentar
    //qDebug() << "ADDING MODULE: ";
    //AddDialog *dialog = new AddDialog(model, this);
    //int accepted = dialog->exec();

    // deletar
    int accepted = 1;

    if (accepted == 1) {

        QModelIndex index = model->index(g_uniqueModuleId-1, ModuleRow::METHODID);

        QString method = index.data().toString();


        qDebug() << "index model: " << method;
        if ((method.compare(m_method->currentText()) != 0)
                && m_method->currentText().compare(QString("<all>")) != 0)
        {
            int idx = m_method->findText(method);
            m_method->setCurrentIndex(0);
        }

        m_modules->selectRow(g_uniqueModuleId-1);
        m_modules->scrollToBottom();

        QModelIndexList selection = m_modules->selectionModel()->selectedRows(0);
        QModelIndex idIndex = selection.at(0);
        qDebug() <<"aqui" << selection << g_uniqueModuleId;
        addView(idIndex);
        methodChanged(g_lastMethodRow);
    }

    //qDebug() << "accepted: " << "";
    //QTime dieTime= QTime::currentTime().addSecs(10);
    //while (QTime::currentTime() < dieTime)
        //QCoreApplication::processEvents(QEventLoop::AllEvents, 100);

    //(1);

}

void MainWindow::removeModule()
{
    QModelIndexList selection = m_modules->selectionModel()->selectedRows(0);

    if (!selection.empty()) {
        QModelIndex currentIndex = selection.at(0);
        QString title = currentIndex.sibling(currentIndex.row(), ModuleRow::TITLE).data().toString();
        QString method = currentIndex.sibling(currentIndex.row(), ModuleRow::METHODID).data().toString();
        QString moduleid = currentIndex.sibling(currentIndex.row(), ModuleRow::MODULEID).data().toString();

        QMessageBox::StandardButton button;
        button = QMessageBox::question(this, tr("Delete Module"),
                                       tr("Are you sure you want to "
                                          "delete '%1' using method '%2'?")
                                       .arg(title, method),
                                       QMessageBox::Yes | QMessageBox::No);

        if (button == QMessageBox::Yes) {
            QSqlRecord record = model->record(currentIndex.row());
            int moduleId = record.value("moduleid").toInt();
            int id;
            removeModuleFromDB(currentIndex);
            model->submit();
            int nStack = m_view->count();
            for(int i=0;i<nStack;i++) {
                QWidget *w = m_view->widget(i);
                auto* myWidget = qobject_cast<WHAMForm*>(w);
                id = myWidget->getIndex();
                if (id == moduleId) {
                    qDebug() << "deleting input :" << i << id <<  myWidget->getTitle() << g_uniqueModuleId;

                    emit methodChanged(g_lastMethodRow);
                    delete w;

                    m_view->removeWidget(w);
//                    w->deleteLater();
                    break;
                }
            }
            if (id==moduleId) {
                qDebug() << "OK!";
            }
            else {
                throw;
            }

            qDebug() << "deleting..." << title << method << moduleid;

        }
    } else {
        QMessageBox::information(this, tr("Delete Module"),
                                 tr("Select the Module you want to delete."));
    }

    /*if (model->rowCount() == 0) {
        qDebug() << "disable delbutton "<< model->rowCount();
        m_delButton->setEnabled(false);
    } else {
        m_delButton->setEnabled(true);
    }*/
}

void MainWindow::removeModuleFromDB(QModelIndex index)
{
    model->removeRow(index.row());
}

/*********** METHOD *************/
const int MainWindow::getCurrentMethodIndex()
{
    qDebug() << "GETTING MEHOD INDEX...";
    QSqlRecord record = model->relationModel(g_relationModelIdx)
            ->record(m_method->currentIndex());
    int idx = record.value("id").toInt();
    qDebug() << record.value("id").toInt();
    return idx;
}

const QString MainWindow::getCurrentMethodName()
{
    qDebug() << "GETTING MEHOD NAME...";
    QSqlRecord record = model->relationModel(g_relationModelIdx)
            ->record(m_method->currentIndex());
    QString str = record.value("method").toString();
    qDebug() << record.value("method").toString();
    return str;
}

const int MainWindow::getCurrentMethodProperty()
{
    qDebug() << "GETTING MEHOD PROPERTY...";
    QSqlRecord record = model->relationModel(g_relationModelIdx)
            ->record(m_method->currentIndex());
    int idx = record.value("property").toInt();
    qDebug() << record.value("property").toInt();
    return idx;
}

/*********** MODULE *************/
const int MainWindow::getCurrentModuleIndex()
{
    qDebug() << "\n\n\nGETTING MODULE INDEX...";
    QModelIndexList selection = m_modules->selectionModel()->selectedRows(0);
    QModelIndex idIndex = selection.at(0); // Allowed just one selecttion in QTableView
    int idx = idIndex.data().toInt();
    qDebug() << idx;
    return idx;
}

const int MainWindow::getCurrentModuleRow()
{
    QModelIndexList selection = m_modules->selectionModel()->selectedRows(0);
    QModelIndex idIndex = selection.at(0); // Allowed just one selecttion in QTableView
    int row = idIndex.row();
    return row;
}

const QString MainWindow::getCurrentModuleTitle()
{
    qDebug() << "GETTING MODULE TITLE...";
    QModelIndexList selection = m_modules->selectionModel()
            ->selectedRows(ModuleRow::TITLE);
    QModelIndex idIndex = selection.at(0);
    QString str = idIndex.data().toString();
    qDebug() << str;
    return str;
}

const QString MainWindow::getCurrentModuleMethodName()
{
    qDebug() << "GETTING MODULE METHOD NAME...";
    QModelIndexList selection = m_modules->selectionModel()
            ->selectedRows(ModuleRow::METHODID);
    QModelIndex idIndex = selection.at(0);
    QString str = idIndex.data().toString();
    qDebug() << str;
    return str;
}

 const int MainWindow::getCurrentModuleStatus()
{
    qDebug() << "GETTING MODULE STATUS...";
    QModelIndexList selection = m_modules->selectionModel()
            ->selectedRows(ModuleRow::STATUS);
    QModelIndex idIndex = selection.at(0);
    const int idx = idIndex.data().toInt();
    qDebug() << idx;

    return idx;
}

void MainWindow::setModuleStatus(int moduleId, int value)
{
    qDebug() << "STATUSSSSSSSSSSSSSS " << moduleId << value;
    int moduleRows = m_modules->model()->rowCount();
    bool check = false;

    for (int i = 0; i < moduleRows; i++) {
        QSqlRecord record =  model->record(i);
        int id = record.value("moduleid").toInt();
        qDebug() << "STATUSSSSSSSSSSSSSS " << moduleId << value;
        if (moduleId == id)  {
            check = model->setData(model->index(i, ModuleRow::STATUS), value);
            model->submit();
            qDebug() << "STATUSSSSSSSSSSSSSS " << moduleId << value;
//            return check;
            return ;
        }
    }
//    return check;
    return ;
}

bool MainWindow::setModulesStatusAll(const int value)
{
    int moduleRows = m_modules->model()->rowCount();
    bool check = true;

    for (int i = 0; i < moduleRows; i++) {
        QModelIndex idx = model->index(i, ModuleRow::STATUS);
//        check *= model->setData(idx, QVariant(value));  // cumulative boolean. if false, always return false - (true/false)*false = 0.
        model->submit();
        check = check && model->setData(idx, QVariant(value));  // cumulative boolean. if false, always return false - (true/false)*false = 0.
    }
    return check;
}

void MainWindow::nextRow()
{
    int currentRow = getCurrentModuleRow();
    int numRow = m_modules->model()->rowCount() - 1;

    qDebug() << "NEXT: " << currentRow << numRow;

    if (currentRow < numRow) {
        m_modules->selectRow(currentRow + 1);
        return ;
    }
    else {
        m_modules->selectRow(0);
    }
    return ;
}

void MainWindow::previousRow()
{
    int currentRow = getCurrentModuleRow();
    int numRow = m_modules->model()->rowCount() - 1;

    qDebug() << "PREVIOUS: " << currentRow << numRow;

    if (currentRow > 0) {
        m_modules->selectRow(currentRow - 1);
        return ;
    }
    else {
        m_modules->selectRow(numRow);
    }
    return ;
}

void MainWindow::gambiarra()
{
    qDebug() << "GAMBIARRA";
    QDialog dialog;
    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLineEdit  *lineEdit = new QLineEdit(&dialog);
    layout->addWidget(lineEdit);
    dialog.setLayout(layout);
    dialog.exec();
    dialog.deleteLater();
    g_gambiarra = lineEdit->text();
    qDebug() << "GAMBIARRA" << g_gambiarra;

}

void MainWindow::sysInfo()
{
      memoryAverage = qRound(SysInfo::instance().memoryUsed());
      cpuLoadAverage = qRound(SysInfo::instance().cpuLoadAverage());
      if (memoryAverage > highMemoryPercent || cpuLoadAverage > highCpuPercent)
      {
//          QPalette palette;
//          palette.setColor(this->foregroundRole(), Qt::red);
          sysInfoLabel->setText(QString( "Mem: %1\% CPU: %2\%" ).arg(memoryAverage).arg(cpuLoadAverage));
//          sysInfoLabel->setPalette(palette);

          statusBar()->setStyleSheet("color: red; background-color: rgb(0, 0, 0);");
      }
      else
      {
//          QPalette palette;
//          palette.setColor(this->foregroundRole(), Qt::black);
          sysInfoLabel->setText(QString( "Mem: %1\% CPU: %2\%" ).arg(memoryAverage).arg(cpuLoadAverage));
//          sysInfoLabel->setPalette(palette);
          statusBar()->setStyleSheet("");

      }
}

void MainWindow::adjustHeader()
{
    m_modules->selectRow(0);
    m_modules->hideColumn(0);
    m_modules->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_modules->resizeColumnToContents(2);
    m_modules->resizeColumnToContents(3);
}








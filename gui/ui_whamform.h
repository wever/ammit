/********************************************************************************
** Form generated from reading UI file 'whamform.ui'
**
** Created by: Qt User Interface Compiler version 6.1.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WHAMFORM_H
#define UI_WHAMFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WHAMWidgetForm
{
public:
    QGridLayout *gridLayout_7;
    QTabWidget *tabWidget;
    QWidget *inputTab;
    QGridLayout *gridLayout_2;
    QVBoxLayout *verticalLayout_4;
    QGroupBox *inputGroupBox;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_9;
    QLabel *energy2Label;
    QLineEdit *energy2LineEdit;
    QHBoxLayout *horizontalLayout_14;
    QLabel *useColEnergy2Label;
    QComboBox *useColEnergy2ComboBox;
    QPushButton *energy2PushButton;
    QHBoxLayout *horizontalLayout;
    QLabel *energyLabel;
    QLineEdit *energyLineEdit;
    QHBoxLayout *horizontalLayout_13;
    QLabel *useColEnergyLabel;
    QComboBox *useColEnergyComboBox;
    QPushButton *energyPushButton;
    QHBoxLayout *horizontalLayout_3;
    QLabel *typeLabel;
    QComboBox *typeComboBox;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_11;
    QLabel *varConstLabel;
    QLineEdit *varConstLineEdit;
    QHBoxLayout *horizontalLayout_15;
    QLabel *useColVarConstLabel;
    QComboBox *useColVarConstComboBox;
    QPushButton *varConstPushButton;
    QHBoxLayout *horizontalLayout_12;
    QLabel *forceConstLabel;
    QLineEdit *forceConstLineEdit;
    QHBoxLayout *horizontalLayout_16;
    QLabel *useColForceConstLabel;
    QComboBox *useColForceConstComboBox;
    QPushButton *forceConstPushButton;
    QGroupBox *groupBox;
    QGridLayout *gridLayout_5;
    QHBoxLayout *horizontalLayout_4;
    QCheckBox *tempeatureCheckBox;
    QLineEdit *temperatureFileLineEdit;
    QPushButton *tempPushButton;
    QHBoxLayout *horizontalLayout_19;
    QSpacerItem *horizontalSpacer_2;
    QVBoxLayout *verticalLayout_3;
    QFrame *line_2;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_18;
    QLabel *guessLabel;
    QComboBox *guessComboBox;
    QHBoxLayout *horizontalLayout_2;
    QLabel *tempLabel;
    QSpinBox *temperatureSpinBox;
    QHBoxLayout *horizontalLayout_8;
    QLabel *unitlabel;
    QComboBox *unitComboBox;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label;
    QSpinBox *binSpinBox;
    QHBoxLayout *horizontalLayout_5;
    QLabel *maxIterationLabel;
    QSpinBox *maxIterationSpinBox;
    QHBoxLayout *horizontalLayout_7;
    QLabel *scfLabel;
    QVBoxLayout *verticalLayout;
    QRadioButton *directSCFRadioButton;
    QRadioButton *mdiisSCFRadioButton;
    QRadioButton *newtonSCFRadioButton;
    QGridLayout *gridLayout_6;
    QPushButton *pmFPushButton;
    QGridLayout *gridLayout_4;
    QPushButton *abortPushButton;
    QPushButton *runPushButton;
    QFrame *line;
    QWidget *logTab;
    QGridLayout *gridLayout_9;
    QTextEdit *logTextEdit;
    QWidget *outputTab;
    QGridLayout *gridLayout_3;

    void setupUi(QWidget *WHAMWidgetForm)
    {
        if (WHAMWidgetForm->objectName().isEmpty())
            WHAMWidgetForm->setObjectName(QString::fromUtf8("WHAMWidgetForm"));
        WHAMWidgetForm->resize(916, 693);
        WHAMWidgetForm->setAutoFillBackground(false);
        gridLayout_7 = new QGridLayout(WHAMWidgetForm);
        gridLayout_7->setObjectName(QString::fromUtf8("gridLayout_7"));
        tabWidget = new QTabWidget(WHAMWidgetForm);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setEnabled(true);
        inputTab = new QWidget();
        inputTab->setObjectName(QString::fromUtf8("inputTab"));
        gridLayout_2 = new QGridLayout(inputTab);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        inputGroupBox = new QGroupBox(inputTab);
        inputGroupBox->setObjectName(QString::fromUtf8("inputGroupBox"));
        gridLayout = new QGridLayout(inputGroupBox);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout_9 = new QHBoxLayout();
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        energy2Label = new QLabel(inputGroupBox);
        energy2Label->setObjectName(QString::fromUtf8("energy2Label"));

        horizontalLayout_9->addWidget(energy2Label);

        energy2LineEdit = new QLineEdit(inputGroupBox);
        energy2LineEdit->setObjectName(QString::fromUtf8("energy2LineEdit"));

        horizontalLayout_9->addWidget(energy2LineEdit);

        horizontalLayout_14 = new QHBoxLayout();
        horizontalLayout_14->setObjectName(QString::fromUtf8("horizontalLayout_14"));
        useColEnergy2Label = new QLabel(inputGroupBox);
        useColEnergy2Label->setObjectName(QString::fromUtf8("useColEnergy2Label"));

        horizontalLayout_14->addWidget(useColEnergy2Label);

        useColEnergy2ComboBox = new QComboBox(inputGroupBox);
        useColEnergy2ComboBox->setObjectName(QString::fromUtf8("useColEnergy2ComboBox"));

        horizontalLayout_14->addWidget(useColEnergy2ComboBox);


        horizontalLayout_9->addLayout(horizontalLayout_14);

        energy2PushButton = new QPushButton(inputGroupBox);
        energy2PushButton->setObjectName(QString::fromUtf8("energy2PushButton"));

        horizontalLayout_9->addWidget(energy2PushButton);


        gridLayout->addLayout(horizontalLayout_9, 2, 0, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        energyLabel = new QLabel(inputGroupBox);
        energyLabel->setObjectName(QString::fromUtf8("energyLabel"));

        horizontalLayout->addWidget(energyLabel);

        energyLineEdit = new QLineEdit(inputGroupBox);
        energyLineEdit->setObjectName(QString::fromUtf8("energyLineEdit"));

        horizontalLayout->addWidget(energyLineEdit);

        horizontalLayout_13 = new QHBoxLayout();
        horizontalLayout_13->setObjectName(QString::fromUtf8("horizontalLayout_13"));
        useColEnergyLabel = new QLabel(inputGroupBox);
        useColEnergyLabel->setObjectName(QString::fromUtf8("useColEnergyLabel"));

        horizontalLayout_13->addWidget(useColEnergyLabel);

        useColEnergyComboBox = new QComboBox(inputGroupBox);
        useColEnergyComboBox->setObjectName(QString::fromUtf8("useColEnergyComboBox"));

        horizontalLayout_13->addWidget(useColEnergyComboBox);


        horizontalLayout->addLayout(horizontalLayout_13);

        energyPushButton = new QPushButton(inputGroupBox);
        energyPushButton->setObjectName(QString::fromUtf8("energyPushButton"));

        horizontalLayout->addWidget(energyPushButton);


        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        typeLabel = new QLabel(inputGroupBox);
        typeLabel->setObjectName(QString::fromUtf8("typeLabel"));

        horizontalLayout_3->addWidget(typeLabel);

        typeComboBox = new QComboBox(inputGroupBox);
        typeComboBox->setObjectName(QString::fromUtf8("typeComboBox"));

        horizontalLayout_3->addWidget(typeComboBox);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_3->addItem(horizontalSpacer);


        gridLayout->addLayout(horizontalLayout_3, 1, 0, 1, 1);

        horizontalLayout_11 = new QHBoxLayout();
        horizontalLayout_11->setObjectName(QString::fromUtf8("horizontalLayout_11"));
        varConstLabel = new QLabel(inputGroupBox);
        varConstLabel->setObjectName(QString::fromUtf8("varConstLabel"));

        horizontalLayout_11->addWidget(varConstLabel);

        varConstLineEdit = new QLineEdit(inputGroupBox);
        varConstLineEdit->setObjectName(QString::fromUtf8("varConstLineEdit"));

        horizontalLayout_11->addWidget(varConstLineEdit);

        horizontalLayout_15 = new QHBoxLayout();
        horizontalLayout_15->setObjectName(QString::fromUtf8("horizontalLayout_15"));
        useColVarConstLabel = new QLabel(inputGroupBox);
        useColVarConstLabel->setObjectName(QString::fromUtf8("useColVarConstLabel"));

        horizontalLayout_15->addWidget(useColVarConstLabel);

        useColVarConstComboBox = new QComboBox(inputGroupBox);
        useColVarConstComboBox->setObjectName(QString::fromUtf8("useColVarConstComboBox"));

        horizontalLayout_15->addWidget(useColVarConstComboBox);


        horizontalLayout_11->addLayout(horizontalLayout_15);

        varConstPushButton = new QPushButton(inputGroupBox);
        varConstPushButton->setObjectName(QString::fromUtf8("varConstPushButton"));

        horizontalLayout_11->addWidget(varConstPushButton);


        gridLayout->addLayout(horizontalLayout_11, 3, 0, 1, 1);

        horizontalLayout_12 = new QHBoxLayout();
        horizontalLayout_12->setObjectName(QString::fromUtf8("horizontalLayout_12"));
        forceConstLabel = new QLabel(inputGroupBox);
        forceConstLabel->setObjectName(QString::fromUtf8("forceConstLabel"));

        horizontalLayout_12->addWidget(forceConstLabel);

        forceConstLineEdit = new QLineEdit(inputGroupBox);
        forceConstLineEdit->setObjectName(QString::fromUtf8("forceConstLineEdit"));

        horizontalLayout_12->addWidget(forceConstLineEdit);

        horizontalLayout_16 = new QHBoxLayout();
        horizontalLayout_16->setObjectName(QString::fromUtf8("horizontalLayout_16"));
        useColForceConstLabel = new QLabel(inputGroupBox);
        useColForceConstLabel->setObjectName(QString::fromUtf8("useColForceConstLabel"));

        horizontalLayout_16->addWidget(useColForceConstLabel);

        useColForceConstComboBox = new QComboBox(inputGroupBox);
        useColForceConstComboBox->setObjectName(QString::fromUtf8("useColForceConstComboBox"));

        horizontalLayout_16->addWidget(useColForceConstComboBox);


        horizontalLayout_12->addLayout(horizontalLayout_16);

        forceConstPushButton = new QPushButton(inputGroupBox);
        forceConstPushButton->setObjectName(QString::fromUtf8("forceConstPushButton"));

        horizontalLayout_12->addWidget(forceConstPushButton);


        gridLayout->addLayout(horizontalLayout_12, 4, 0, 1, 1);


        verticalLayout_4->addWidget(inputGroupBox);

        groupBox = new QGroupBox(inputTab);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout_5 = new QGridLayout(groupBox);
        gridLayout_5->setObjectName(QString::fromUtf8("gridLayout_5"));
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        tempeatureCheckBox = new QCheckBox(groupBox);
        tempeatureCheckBox->setObjectName(QString::fromUtf8("tempeatureCheckBox"));

        horizontalLayout_4->addWidget(tempeatureCheckBox);

        temperatureFileLineEdit = new QLineEdit(groupBox);
        temperatureFileLineEdit->setObjectName(QString::fromUtf8("temperatureFileLineEdit"));
        temperatureFileLineEdit->setEnabled(false);

        horizontalLayout_4->addWidget(temperatureFileLineEdit);

        tempPushButton = new QPushButton(groupBox);
        tempPushButton->setObjectName(QString::fromUtf8("tempPushButton"));
        tempPushButton->setEnabled(false);

        horizontalLayout_4->addWidget(tempPushButton);


        gridLayout_5->addLayout(horizontalLayout_4, 0, 0, 1, 1);


        verticalLayout_4->addWidget(groupBox);

        horizontalLayout_19 = new QHBoxLayout();
        horizontalLayout_19->setObjectName(QString::fromUtf8("horizontalLayout_19"));
        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_19->addItem(horizontalSpacer_2);

        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        line_2 = new QFrame(inputTab);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);

        verticalLayout_3->addWidget(line_2);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        horizontalLayout_18 = new QHBoxLayout();
        horizontalLayout_18->setObjectName(QString::fromUtf8("horizontalLayout_18"));
        guessLabel = new QLabel(inputTab);
        guessLabel->setObjectName(QString::fromUtf8("guessLabel"));

        horizontalLayout_18->addWidget(guessLabel);

        guessComboBox = new QComboBox(inputTab);
        guessComboBox->setObjectName(QString::fromUtf8("guessComboBox"));

        horizontalLayout_18->addWidget(guessComboBox);


        verticalLayout_2->addLayout(horizontalLayout_18);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        tempLabel = new QLabel(inputTab);
        tempLabel->setObjectName(QString::fromUtf8("tempLabel"));

        horizontalLayout_2->addWidget(tempLabel);

        temperatureSpinBox = new QSpinBox(inputTab);
        temperatureSpinBox->setObjectName(QString::fromUtf8("temperatureSpinBox"));
        temperatureSpinBox->setAccelerated(true);
        temperatureSpinBox->setMaximum(99999);
        temperatureSpinBox->setSingleStep(1);
        temperatureSpinBox->setStepType(QAbstractSpinBox::AdaptiveDecimalStepType);
        temperatureSpinBox->setValue(300);

        horizontalLayout_2->addWidget(temperatureSpinBox);


        verticalLayout_2->addLayout(horizontalLayout_2);

        horizontalLayout_8 = new QHBoxLayout();
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        unitlabel = new QLabel(inputTab);
        unitlabel->setObjectName(QString::fromUtf8("unitlabel"));

        horizontalLayout_8->addWidget(unitlabel);

        unitComboBox = new QComboBox(inputTab);
        unitComboBox->setObjectName(QString::fromUtf8("unitComboBox"));

        horizontalLayout_8->addWidget(unitComboBox);


        verticalLayout_2->addLayout(horizontalLayout_8);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label = new QLabel(inputTab);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout_6->addWidget(label);

        binSpinBox = new QSpinBox(inputTab);
        binSpinBox->setObjectName(QString::fromUtf8("binSpinBox"));
        binSpinBox->setAccelerated(true);
        binSpinBox->setMaximum(20000);
        binSpinBox->setSingleStep(10);
        binSpinBox->setValue(1000);

        horizontalLayout_6->addWidget(binSpinBox);


        verticalLayout_2->addLayout(horizontalLayout_6);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        maxIterationLabel = new QLabel(inputTab);
        maxIterationLabel->setObjectName(QString::fromUtf8("maxIterationLabel"));

        horizontalLayout_5->addWidget(maxIterationLabel);

        maxIterationSpinBox = new QSpinBox(inputTab);
        maxIterationSpinBox->setObjectName(QString::fromUtf8("maxIterationSpinBox"));
        maxIterationSpinBox->setAccelerated(true);
        maxIterationSpinBox->setMaximum(99999);
        maxIterationSpinBox->setSingleStep(100);
        maxIterationSpinBox->setValue(1000);

        horizontalLayout_5->addWidget(maxIterationSpinBox);


        verticalLayout_2->addLayout(horizontalLayout_5);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        scfLabel = new QLabel(inputTab);
        scfLabel->setObjectName(QString::fromUtf8("scfLabel"));

        horizontalLayout_7->addWidget(scfLabel);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        directSCFRadioButton = new QRadioButton(inputTab);
        directSCFRadioButton->setObjectName(QString::fromUtf8("directSCFRadioButton"));

        verticalLayout->addWidget(directSCFRadioButton);

        mdiisSCFRadioButton = new QRadioButton(inputTab);
        mdiisSCFRadioButton->setObjectName(QString::fromUtf8("mdiisSCFRadioButton"));
        mdiisSCFRadioButton->setChecked(true);

        verticalLayout->addWidget(mdiisSCFRadioButton);

        newtonSCFRadioButton = new QRadioButton(inputTab);
        newtonSCFRadioButton->setObjectName(QString::fromUtf8("newtonSCFRadioButton"));

        verticalLayout->addWidget(newtonSCFRadioButton);


        horizontalLayout_7->addLayout(verticalLayout);


        verticalLayout_2->addLayout(horizontalLayout_7);


        verticalLayout_3->addLayout(verticalLayout_2);

        gridLayout_6 = new QGridLayout();
        gridLayout_6->setObjectName(QString::fromUtf8("gridLayout_6"));
        pmFPushButton = new QPushButton(inputTab);
        pmFPushButton->setObjectName(QString::fromUtf8("pmFPushButton"));
        pmFPushButton->setEnabled(true);

        gridLayout_6->addWidget(pmFPushButton, 1, 0, 1, 1);

        gridLayout_4 = new QGridLayout();
        gridLayout_4->setObjectName(QString::fromUtf8("gridLayout_4"));
        abortPushButton = new QPushButton(inputTab);
        abortPushButton->setObjectName(QString::fromUtf8("abortPushButton"));
        abortPushButton->setEnabled(false);

        gridLayout_4->addWidget(abortPushButton, 0, 0, 1, 1);

        runPushButton = new QPushButton(inputTab);
        runPushButton->setObjectName(QString::fromUtf8("runPushButton"));
        runPushButton->setEnabled(true);

        gridLayout_4->addWidget(runPushButton, 0, 1, 1, 1);


        gridLayout_6->addLayout(gridLayout_4, 0, 0, 1, 1);


        verticalLayout_3->addLayout(gridLayout_6);

        line = new QFrame(inputTab);
        line->setObjectName(QString::fromUtf8("line"));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);

        verticalLayout_3->addWidget(line);


        horizontalLayout_19->addLayout(verticalLayout_3);


        verticalLayout_4->addLayout(horizontalLayout_19);


        gridLayout_2->addLayout(verticalLayout_4, 0, 0, 1, 1);

        tabWidget->addTab(inputTab, QString());
        logTab = new QWidget();
        logTab->setObjectName(QString::fromUtf8("logTab"));
        gridLayout_9 = new QGridLayout(logTab);
        gridLayout_9->setObjectName(QString::fromUtf8("gridLayout_9"));
        logTextEdit = new QTextEdit(logTab);
        logTextEdit->setObjectName(QString::fromUtf8("logTextEdit"));

        gridLayout_9->addWidget(logTextEdit, 0, 0, 1, 1);

        tabWidget->addTab(logTab, QString());
        outputTab = new QWidget();
        outputTab->setObjectName(QString::fromUtf8("outputTab"));
        gridLayout_3 = new QGridLayout(outputTab);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        tabWidget->addTab(outputTab, QString());

        gridLayout_7->addWidget(tabWidget, 0, 0, 1, 1);


        retranslateUi(WHAMWidgetForm);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(WHAMWidgetForm);
    } // setupUi

    void retranslateUi(QWidget *WHAMWidgetForm)
    {
        WHAMWidgetForm->setWindowTitle(QCoreApplication::translate("WHAMWidgetForm", "Form", nullptr));
#if QT_CONFIG(statustip)
        tabWidget->setStatusTip(QString());
#endif // QT_CONFIG(statustip)
        inputGroupBox->setTitle(QCoreApplication::translate("WHAMWidgetForm", "Energies:", nullptr));
        energy2Label->setText(QCoreApplication::translate("WHAMWidgetForm", "Energy 2 Path:", nullptr));
        useColEnergy2Label->setText(QCoreApplication::translate("WHAMWidgetForm", "use col:", nullptr));
        energy2PushButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Open", nullptr));
        energyLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "Energy Path:", nullptr));
        useColEnergyLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "use col:", nullptr));
        energyPushButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Open", nullptr));
        typeLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "Type: ", nullptr));
        varConstLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "Variables:", nullptr));
        useColVarConstLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "use col:", nullptr));
        varConstPushButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Open", nullptr));
        forceConstLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "Force Constant:", nullptr));
        useColForceConstLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "use col:", nullptr));
        forceConstPushButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Open", nullptr));
        groupBox->setTitle(QCoreApplication::translate("WHAMWidgetForm", "Temperature:", nullptr));
        tempeatureCheckBox->setText(QCoreApplication::translate("WHAMWidgetForm", "Temperature File", nullptr));
        tempPushButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Open", nullptr));
        guessLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "Guess:", nullptr));
        tempLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "Temperature (K)", nullptr));
        unitlabel->setText(QCoreApplication::translate("WHAMWidgetForm", "Energy Unit:", nullptr));
        label->setText(QCoreApplication::translate("WHAMWidgetForm", "# Bins", nullptr));
        maxIterationLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "max. iteration", nullptr));
        scfLabel->setText(QCoreApplication::translate("WHAMWidgetForm", "SCF:", nullptr));
        directSCFRadioButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Direct", nullptr));
        mdiisSCFRadioButton->setText(QCoreApplication::translate("WHAMWidgetForm", "MDIIS", nullptr));
        newtonSCFRadioButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Newton\342\200\223Raphson", nullptr));
        pmFPushButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Calculate PMF", nullptr));
        abortPushButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Abort", nullptr));
#if QT_CONFIG(shortcut)
        abortPushButton->setShortcut(QCoreApplication::translate("WHAMWidgetForm", "Ctrl+D", nullptr));
#endif // QT_CONFIG(shortcut)
        runPushButton->setText(QCoreApplication::translate("WHAMWidgetForm", "Run", nullptr));
#if QT_CONFIG(shortcut)
        runPushButton->setShortcut(QCoreApplication::translate("WHAMWidgetForm", "Ctrl+Space", nullptr));
#endif // QT_CONFIG(shortcut)
        tabWidget->setTabText(tabWidget->indexOf(inputTab), QCoreApplication::translate("WHAMWidgetForm", "Input", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(logTab), QCoreApplication::translate("WHAMWidgetForm", "Log", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(outputTab), QCoreApplication::translate("WHAMWidgetForm", "Output", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WHAMWidgetForm: public Ui_WHAMWidgetForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WHAMFORM_H

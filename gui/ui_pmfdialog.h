/********************************************************************************
** Form generated from reading UI file 'pmfdialog.ui'
**
** Created by: Qt User Interface Compiler version 6.1.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PMFDIALOG_H
#define UI_PMFDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QAbstractButton>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>

QT_BEGIN_NAMESPACE

class Ui_pmfDialogForm
{
public:
    QGridLayout *gridLayout;
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout_2;
    QVBoxLayout *verticalLayout_6;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_2;
    QLabel *v1Label;
    QLineEdit *v1LineEdit;
    QHBoxLayout *horizontalLayout_17;
    QLabel *useColV1PMFLabel;
    QComboBox *useColV1PMFComboBox;
    QPushButton *v1PushButton;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_10;
    QLabel *v2Label;
    QLineEdit *v2LineEdit;
    QHBoxLayout *horizontalLayout_18;
    QLabel *useColV2PMFLabel;
    QComboBox *useColV2PMFComboBox;
    QPushButton *v2PushButton;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *pmfDialogForm)
    {
        if (pmfDialogForm->objectName().isEmpty())
            pmfDialogForm->setObjectName(QString::fromUtf8("pmfDialogForm"));
        pmfDialogForm->resize(669, 329);
        gridLayout = new QGridLayout(pmfDialogForm);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        groupBox_2 = new QGroupBox(pmfDialogForm);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        gridLayout_2 = new QGridLayout(groupBox_2);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        verticalLayout_4 = new QVBoxLayout();
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        v1Label = new QLabel(groupBox_2);
        v1Label->setObjectName(QString::fromUtf8("v1Label"));

        horizontalLayout_2->addWidget(v1Label);

        v1LineEdit = new QLineEdit(groupBox_2);
        v1LineEdit->setObjectName(QString::fromUtf8("v1LineEdit"));

        horizontalLayout_2->addWidget(v1LineEdit);

        horizontalLayout_17 = new QHBoxLayout();
        horizontalLayout_17->setObjectName(QString::fromUtf8("horizontalLayout_17"));
        useColV1PMFLabel = new QLabel(groupBox_2);
        useColV1PMFLabel->setObjectName(QString::fromUtf8("useColV1PMFLabel"));

        horizontalLayout_17->addWidget(useColV1PMFLabel);

        useColV1PMFComboBox = new QComboBox(groupBox_2);
        useColV1PMFComboBox->setObjectName(QString::fromUtf8("useColV1PMFComboBox"));

        horizontalLayout_17->addWidget(useColV1PMFComboBox);


        horizontalLayout_2->addLayout(horizontalLayout_17);

        v1PushButton = new QPushButton(groupBox_2);
        v1PushButton->setObjectName(QString::fromUtf8("v1PushButton"));

        horizontalLayout_2->addWidget(v1PushButton);


        verticalLayout_4->addLayout(horizontalLayout_2);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_4->addItem(verticalSpacer);

        horizontalLayout_10 = new QHBoxLayout();
        horizontalLayout_10->setObjectName(QString::fromUtf8("horizontalLayout_10"));
        v2Label = new QLabel(groupBox_2);
        v2Label->setObjectName(QString::fromUtf8("v2Label"));

        horizontalLayout_10->addWidget(v2Label);

        v2LineEdit = new QLineEdit(groupBox_2);
        v2LineEdit->setObjectName(QString::fromUtf8("v2LineEdit"));

        horizontalLayout_10->addWidget(v2LineEdit);

        horizontalLayout_18 = new QHBoxLayout();
        horizontalLayout_18->setObjectName(QString::fromUtf8("horizontalLayout_18"));
        useColV2PMFLabel = new QLabel(groupBox_2);
        useColV2PMFLabel->setObjectName(QString::fromUtf8("useColV2PMFLabel"));

        horizontalLayout_18->addWidget(useColV2PMFLabel);

        useColV2PMFComboBox = new QComboBox(groupBox_2);
        useColV2PMFComboBox->setObjectName(QString::fromUtf8("useColV2PMFComboBox"));

        horizontalLayout_18->addWidget(useColV2PMFComboBox);


        horizontalLayout_10->addLayout(horizontalLayout_18);

        v2PushButton = new QPushButton(groupBox_2);
        v2PushButton->setObjectName(QString::fromUtf8("v2PushButton"));

        horizontalLayout_10->addWidget(v2PushButton);


        verticalLayout_4->addLayout(horizontalLayout_10);


        verticalLayout_6->addLayout(verticalLayout_4);


        gridLayout_2->addLayout(verticalLayout_6, 0, 0, 1, 1);


        gridLayout->addWidget(groupBox_2, 0, 0, 1, 1);

        buttonBox = new QDialogButtonBox(pmfDialogForm);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Cancel|QDialogButtonBox::Ok);

        gridLayout->addWidget(buttonBox, 1, 0, 1, 1);


        retranslateUi(pmfDialogForm);
        QObject::connect(buttonBox, &QDialogButtonBox::accepted, pmfDialogForm, qOverload<>(&QDialog::accept));
        QObject::connect(buttonBox, &QDialogButtonBox::rejected, pmfDialogForm, qOverload<>(&QDialog::reject));

        QMetaObject::connectSlotsByName(pmfDialogForm);
    } // setupUi

    void retranslateUi(QDialog *pmfDialogForm)
    {
        pmfDialogForm->setWindowTitle(QCoreApplication::translate("pmfDialogForm", "Dialog", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("pmfDialogForm", "PMF", nullptr));
        v1Label->setText(QCoreApplication::translate("pmfDialogForm", "Variable 1 Path:", nullptr));
        useColV1PMFLabel->setText(QCoreApplication::translate("pmfDialogForm", "use col:", nullptr));
        v1PushButton->setText(QCoreApplication::translate("pmfDialogForm", "Open", nullptr));
        v2Label->setText(QCoreApplication::translate("pmfDialogForm", "Variable 2 Path:", nullptr));
        useColV2PMFLabel->setText(QCoreApplication::translate("pmfDialogForm", "use col:", nullptr));
        v2PushButton->setText(QCoreApplication::translate("pmfDialogForm", "Open", nullptr));
    } // retranslateUi

};

namespace Ui {
    class pmfDialogForm: public Ui_pmfDialogForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PMFDIALOG_H

#include "adddialog.h"

#include <QComboBox>


int g_uniqueModuleId;
int g_defaultStatus = -1;

AddDialog::AddDialog(QSqlRelationalTableModel *method, QWidget *parent)
    : QDialog(parent)
{
    m_method = method;

    m_comboBox = new QComboBox;

    addItem();

    m_listTitle = new QVector<QString>(m_method->rowCount());
    m_listTitle->clear();
    getListName();


    m_titleEditor = new QLineEdit;
    m_titleEditor->setMaxLength(50);

    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok
                                         | QDialogButtonBox::Cancel);

    m_buttonBox->button( QDialogButtonBox::Ok )->setEnabled(false);

    QVBoxLayout *layout = new QVBoxLayout;

    layout->addWidget(m_comboBox);
    layout->addWidget(m_titleEditor);
    layout->addWidget(m_buttonBox);
    setLayout(layout);

    connect(m_comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AddDialog::comboChanged);
    connect(m_titleEditor, &QLineEdit::textChanged, this, &AddDialog::textChanged);
    connect(m_buttonBox, &QDialogButtonBox::accepted, this, &AddDialog::okButton);
    connect(m_buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    m_titleEditor->setFocus(Qt::OtherFocusReason);
    setWindowTitle(tr("Add Method"));
    window()->layout()->setSizeConstraint( QLayout::SetFixedSize );
}

void AddDialog::addItem()
{
    QSqlTableModel *methodModel = m_method->relationModel(2);
    for (int i = 1; i < methodModel->rowCount(); i++) {
        QSqlRecord record =  methodModel->record(i);
        m_comboBox->addItem(methodModel->index(i, 1).data().toString());
    }
}

int AddDialog::generateModuleId()
{
    g_uniqueModuleId += 1;
    return g_uniqueModuleId;
}

void AddDialog::getListName()
{
    QSqlTableModel *methodModel = m_method;
    for (int i = 0; i < m_method->rowCount(); i++) {
            QSqlRecord record =  methodModel->record(i);
            m_listTitle->append(methodModel->index(i,1).data().toString());
    }
}

bool AddDialog::compareChar()
{
    if (m_listTitle->empty()) return true;

    for(QString &s : *m_listTitle) {
        if (s.compare(m_titleEditor->text()) == 0)
            return false;
    }
    return true;
}

void AddDialog::textChanged()
{
    if (m_titleEditor->text().count() < 3)
        m_buttonBox->button( QDialogButtonBox::Ok )->setEnabled(false);
    else if (!compareChar())
        m_buttonBox->button( QDialogButtonBox::Ok )->setEnabled(false);
    else
        m_buttonBox->button( QDialogButtonBox::Ok )->setEnabled(true);

}

void AddDialog::comboChanged()
{
    m_titleEditor->setFocus(Qt::OtherFocusReason);
}

void AddDialog::okButton()
{
    int nextId = generateModuleId();

    QString comboSelectionText = m_comboBox->currentText();

    QSqlRecord record = m_method->record();

    QSqlField f1("methodid", QVariant::Int);
    QSqlField f2("title", QVariant::String);
    QSqlField f3("moduleid", QVariant::Int);
    QSqlField f4("status", QVariant::Int);

    f1.setValue(QVariant(m_comboBox->currentIndex()+1));
    f2.setValue(QVariant(m_titleEditor->text()));
    f3.setValue(QVariant(nextId));
    f4.setValue(QVariant(g_defaultStatus));
    record.append(f1);
    record.append(f2);
    record.append(f3);
    record.append(f4);

//    qDebug() << record;
//    qDebug() << f1.value() << f2.value() << f3.value();

    m_method->insertRecord(-1, record);

    accept();
}

#ifndef ADDDIALOG_H
#define ADDDIALOG_H

#include <QtWidgets>
#include <QtSql>
#include <QComboBox>

class AddDialog : public QDialog
{
    Q_OBJECT

public:
    AddDialog(QSqlRelationalTableModel *method, QWidget *parent = nullptr);

private:
    QSqlRelationalTableModel *m_method;
    QDialogButtonBox *m_buttonBox;
    QComboBox *m_comboBox;
    QLineEdit *m_titleEditor;
    QVector<QString> *m_listTitle;

    void addItem();
    int generateModuleId();
    void getListName();
    bool compareChar();
    QModelIndex indexOfMethod(const QString &method);

private slots:
    void textChanged();
    void comboChanged();
    void okButton();

};

#endif // ADDDIALOG_H

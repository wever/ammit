#ifndef FINDFILEDIALOG_H
#define FINDFILEDIALOG_H

#include <QDialog>
#include <QSettings>
#include <QLineEdit>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QComboBox>
#include <QLabel>
#include <QDialogButtonBox>
#include <QCheckBox>

class FindFileDialog : public QDialog
{
    Q_OBJECT
public:
    FindFileDialog(QLineEdit *lineEdit);

private:
    void findFiles();
    void showFiles(const QStringList &files);

    void createButtons();
    void createComboBoxes();
    void createFilesTree();
    void createLabels();
    void createCheckBox();
    void createLayout();

    QSettings m_findDialogSettings; // Will be using application informations
                              // for correct location of your settings

    QStringList m_blockList;

    QTreeWidget *m_foundFilesTree;

    QLineEdit *m_lineEdit;

    QComboBox *m_directoryComboBox;
    QComboBox *m_fileNameComboBox;

    QLabel *m_totalSelectedLabel;
    QCheckBox *m_recursiveCheckBox;

    QLabel *m_directoryLabel;
    QLabel *m_fileNameLabel;

    QDialogButtonBox *m_buttonBox;

    QToolButton *m_browseButton;

private slots:
    void browse();
    void update();
    void selectFiles();
    void refreshSelection();

};

#endif // FINDFILEDIALOG_H

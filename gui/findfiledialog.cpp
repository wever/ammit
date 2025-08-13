#include "findfiledialog.h"

#include <QList>
#include <QDir>
#include <QHBoxLayout>
#include <QToolButton>
#include <QFileDialog>
#include <QDirIterator>
#include <QDebug>
#include <QPushButton>

const QString DEFAULT_DIR_KEY("default_dir");


FindFileDialog::FindFileDialog(QLineEdit *lineEdit)
    :QDialog(lineEdit)
{
    m_blockList << "png" << "mp3" << "mp4" << "pdf" << "avi"
                << "so" << "tar" << "gz" << "zip" << "jpeg"
                << "jpg" << "doc" << "docx";

    m_lineEdit = lineEdit;

    createButtons();
    createComboBoxes();
    createFilesTree();
    createLabels();
    createCheckBox();
    createLayout();

    m_directoryComboBox->addItem(QDir::toNativeSeparators(m_findDialogSettings.value(DEFAULT_DIR_KEY).toString()));
    m_directoryComboBox->addItem(QDir::toNativeSeparators(QDir::currentPath()));
    m_fileNameComboBox->addItem("*");
    findFiles();

    setWindowTitle(tr("Find Files"));

}

void FindFileDialog::browse()
{

    QString currentDirectory = m_directoryComboBox->currentText();
    QString newDirectory = QFileDialog::getExistingDirectory(this, tr("Select Directory"), m_findDialogSettings.value(DEFAULT_DIR_KEY).toString());

    if (!newDirectory.isEmpty()) {
        m_directoryComboBox->addItem(QDir::toNativeSeparators(newDirectory));
        m_directoryComboBox->setCurrentIndex(m_directoryComboBox->count() - 1);
        update();
        m_foundFilesTree->setFocus();
        //QDir::setCurrent(newDirectory);
        m_findDialogSettings.setValue(DEFAULT_DIR_KEY,newDirectory);
        m_recursiveCheckBox->setCheckState(Qt::Unchecked);
    }
}

void FindFileDialog::update()
{
    findFiles();
    m_buttonBox->button(QDialogButtonBox::Ok)->setEnabled(m_foundFilesTree->topLevelItemCount() > 0);
}

void FindFileDialog::findFiles()
{
//    QRegularExpression filePattern(m_fileNameComboBox->currentText() + "*");
//    filePattern.setPatternSyntax(QRegExp::Wildcard);

    QString wildCard = m_fileNameComboBox->currentText();
    if (!wildCard.endsWith('*'))
        wildCard += '*';
    QRegularExpression filePattern(QRegularExpression::wildcardToRegularExpression(wildCard));

    QDir directory(m_directoryComboBox->currentText());

    QStringList matchingFiles;

    QDir::Filters dirFilters = QDir::Files | QDir::NoSymLinks | QDir::NoDotAndDotDot;
    QDirIterator::IteratorFlags flags = QDirIterator::NoIteratorFlags;

    if(m_recursiveCheckBox->isChecked()) {
        flags.setFlag(QDirIterator::Subdirectories);
    }

    QDirIterator it(directory.path(), dirFilters, flags);
    while (it.hasNext()) {
        QString file = it.next();
        if(it.fileInfo().isDir()) continue;
        if(m_blockList.contains(it.fileInfo().suffix())) continue;
        QString fileName = directory.relativeFilePath(it.fileInfo().filePath());
        if (filePattern.match(it.fileInfo().fileName()).hasMatch())
            matchingFiles << fileName;
    }

    /*
    const QStringList allFiles = directory.entryList(QDir::Files | QDir::NoSymLinks);
    for (const QString &file : allFiles) {
        if (filePattern.exactMatch(file))
            matchingFiles << file;
    }
    */
    showFiles(matchingFiles);
}

void FindFileDialog::showFiles(const QStringList &files)
{
    m_foundFilesTree->clear();

    for (int i = 0; i < files.count(); ++i) {
        QTreeWidgetItem *item = new QTreeWidgetItem(m_foundFilesTree);
        item->setText(0, files[i]);
    }

    if (files.count() > 0)
        m_foundFilesTree->setCurrentItem(m_foundFilesTree->topLevelItem(0));
}

void FindFileDialog::selectFiles()
{
    QString path = m_directoryComboBox->currentText() + QDir::separator();

    QList<QTreeWidgetItem *> itemList;
    itemList = m_foundFilesTree->selectedItems();

    QStringList stringList;
    foreach(QTreeWidgetItem *item, itemList)
    {
       QString fileName = item->text(0);
       stringList << path + fileName;
    }

    QString str;
    str = stringList.join(";");

    m_lineEdit->setMaxLength(1000);

    int lineEditMaxLength = m_lineEdit->maxLength();

    if(str.count() > lineEditMaxLength) m_lineEdit->setMaxLength(str.count());

    m_lineEdit->setText(str);

    close();
}

void FindFileDialog::refreshSelection()
{
    int totalCount = m_foundFilesTree->selectedItems().count();
    m_totalSelectedLabel->setText(QString::number(totalCount));
    qDebug() << totalCount;

}

void FindFileDialog::createButtons()
{
    m_browseButton = new QToolButton(this);
    m_browseButton->setText(tr("..."));
    connect(m_browseButton, SIGNAL(clicked()), this, SLOT(browse()));

    m_buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok
                                     | QDialogButtonBox::Cancel, this);

    connect(m_buttonBox, SIGNAL(accepted()), this, SLOT(selectFiles()));
    connect(m_buttonBox, SIGNAL(rejected()), this, SLOT(reject()));
}

void FindFileDialog::createComboBoxes()
{
    m_directoryComboBox = new QComboBox(this);
    m_fileNameComboBox = new QComboBox(this);

    m_fileNameComboBox->setEditable(true);
    m_fileNameComboBox->setSizePolicy(QSizePolicy::Expanding,
                                    QSizePolicy::Preferred);

    m_directoryComboBox->setMinimumContentsLength(30);
    m_directoryComboBox->setSizeAdjustPolicy(
                QComboBox::AdjustToContents);
    m_directoryComboBox->setSizePolicy(QSizePolicy::Expanding,
                                       QSizePolicy::Preferred);

    connect(m_fileNameComboBox, SIGNAL(editTextChanged(QString)),
            this, SLOT(update()));
    connect(m_directoryComboBox, SIGNAL(currentIndexChanged(QString)),
            this, SLOT(update()));
}

void FindFileDialog::createFilesTree()
{
    m_foundFilesTree = new QTreeWidget(this);
    m_foundFilesTree->setColumnCount(1);
    m_foundFilesTree->setHeaderLabels(QStringList(tr("Matching Files")));
    m_foundFilesTree->setRootIsDecorated(false);
    m_foundFilesTree->setSelectionMode(QAbstractItemView::ExtendedSelection);

    connect(m_foundFilesTree, SIGNAL(itemActivated(QTreeWidgetItem*,int)),
            this, SLOT(selectFiles()));
    connect(m_foundFilesTree, SIGNAL(itemSelectionChanged()),
            this, SLOT(refreshSelection()));
}

void FindFileDialog::createLabels()
{
    m_directoryLabel = new QLabel(tr("Search in:"), this);
    m_fileNameLabel = new QLabel(tr("File name (including wildcards):"), this);

    m_totalSelectedLabel = new QLabel(tr(""), this);

}

void FindFileDialog::createCheckBox()
{
    m_recursiveCheckBox = new QCheckBox("&Recursive", this);
    m_recursiveCheckBox->setCheckState(Qt::Unchecked);

    connect(m_recursiveCheckBox, SIGNAL(stateChanged(int )), this, SLOT(update()));
}

void FindFileDialog::createLayout()
{
    QHBoxLayout *fileLayout = new QHBoxLayout;
    fileLayout->addWidget(m_fileNameLabel);
    fileLayout->addWidget(m_fileNameComboBox);

    QHBoxLayout *directoryLayout = new QHBoxLayout;
    directoryLayout->addWidget(m_directoryLabel);
    directoryLayout->addWidget(m_directoryComboBox);
    directoryLayout->addWidget(m_browseButton);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addLayout(fileLayout);
    mainLayout->addLayout(directoryLayout);
    mainLayout->addWidget(m_foundFilesTree);

    QHBoxLayout *buttonsLayout = new QHBoxLayout;
    buttonsLayout->addWidget(m_recursiveCheckBox);
    buttonsLayout->addWidget(m_totalSelectedLabel);
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(m_buttonBox);

    mainLayout->addLayout(buttonsLayout);
    setLayout(mainLayout);
}

#include "readfiles.h"
#include "util.h"

#include <algorithm>

#include <QDebug>
#include <QtCore>
#include <QRegularExpressionMatchIterator>

ReadFiles::ReadFiles(QDir dir):
    m_dir(dir),
    m_nTrajectory(0)
{
    QStringList files = m_dir.entryList();
    QFileInfo checkIsFile(m_dir.absolutePath());

    if (checkIsFile.isFile())
    {
            fileList.append(checkIsFile);
            multipleFiles=false;
    }
    else if (files.count() > 1)
    {
        sortFiles();
        multipleFiles=true;
    }
    else if (files.count() == 1)
    {
        fileList.append(m_dir.entryInfoList().first());
        multipleFiles=false;
    }
    else
    {
        throw std::runtime_error("I didn't understand path/file!!!!");
    }
}

int ReadFiles::checkData()
{
    QVector<int> listCol;
    QVector<int> listRow;

    if (multipleFiles) {
        qDebug() << "MULTIPLE"<< fileList;;

        int nCol = 0;

        foreach(QFileInfo fileInfo, fileList) {
            QFile readFile(fileInfo.absoluteFilePath());

            if(!readFile.open(QIODevice::ReadOnly | QIODevice::Text))
            {
                qDebug() << "Can't open " << fileInfo.absoluteFilePath() << readFile.errorString();
                return 1;
            }

            int nRow = 0;

            QTextStream in(&readFile);
            while (!in.atEnd()) {
                QString line = in.readLine();

                if (line.startsWith("#") || line.startsWith("@")) continue;

                QStringList strList = line.split(QRegExp("[a-z A-Z ,\t;]"), Qt::SkipEmptyParts);
                if (strList.isEmpty()) continue;

                if (strList.count() > 2) {
                    qWarning() << "The file " << fileInfo.absoluteFilePath() << "has more than one "
                                                                              "column for multiple files!!";
                    qDebug() << "StringList Count: " << strList;
                    return 1;
                }
                nRow++;
            }
            snapshot.append(nRow);

            nCol++;
//            readFile.close();
        }
        m_nTrajectory = nCol;

        if ( std::equal(snapshot.begin() + 1, snapshot.end(), snapshot.begin())) {
            m_nSnapshot = snapshot.at(0);
        }
        else {
            qDebug() << "Something were wrong with files rows!";
            return 1;
        }
    }
    else {
        qDebug() << "SINGLE" << fileList;
        emit(logText(QString("SINGLE")));

        QFile readFile(fileList.at(0).absoluteFilePath());

        int nRow = 0;

        if(!readFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Can't open " << fileList.at(0).absoluteFilePath() << readFile.errorString();
            return 1;
        }
        QTextStream in(&readFile);
        while (!in.atEnd())
        {
            QString line = in.readLine();

            if (line.startsWith("#") || line.startsWith("@")) continue;

            QStringList strList = line.split(QRegExp("[ ,\t;]"), Qt::SkipEmptyParts);
            if (strList.isEmpty()) continue;

            int nCol =0;
            foreach(QString s, strList) {
                nCol += 1;
            }
            nRow++;
            listCol.append(nCol);
        }

//        readFile.close();

        bool checkEqualNCol = std::equal(listCol.begin() + 1, listCol.end(), listCol.begin());
        if (!checkEqualNCol) {
            qDebug() << "Inconsistent numbers of columns...\n"
                        "IF there are different numbers of snapshots for "
                        "each trajectory, please put them in different files.";
            return 1;
        }
        m_nTrajectory = listCol.at(0);
        snapshot.fill(nRow, m_nTrajectory);
        m_nSnapshot = nRow;

    }

    foreach(int i, snapshot) {
        qInfo() << "SNAPSHOT: " << i << "# TRAJECTORY: " << m_nTrajectory;
    }
    return 0;
}

int ReadFiles::sortFiles()
{
    QFileInfoList tmpFileList = m_dir.entryInfoList();
    std::vector<double> tmpList;

    foreach(QFileInfo fileInfo, tmpFileList)
    {

        QRegularExpression regex("([0-9]+$)");
        QRegularExpressionMatch matche = regex.match(fileInfo.baseName());
        if (matche.hasMatch())
        {
            tmpList.push_back(matche.captured(0).toDouble());
        }
        else
        {
            qWarning() << "Some Files Do Not Have Numbering...\nChange Folder or"
                          " Deselect the File(" << fileInfo.absoluteFilePath() << ")";
            return 1;
        }
    }

    auto idx = sort_indexes(tmpList);
    for (auto& it : idx)
    {
        fileList.append(tmpFileList.at(it));
    }
    return 0;
}


int ReadFiles::readFile(Matrix2D<double> *matrix)
{
    if (multipleFiles) {
        qDebug() << "MULTIPLE"<< fileList;

        int nFile = 0;
        foreach(QFileInfo fileInfo, fileList) {
            qDebug() << "Reading..."<< fileInfo.absoluteFilePath();

            QFile readFile(fileInfo.absoluteFilePath());
            if(!readFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
                qDebug() << "Can't open " << fileInfo.absoluteFilePath() << readFile.errorString();
                return 1;
            }

            int row = 0;
            QTextStream in(&readFile);
            while (!in.atEnd())
            {
                QString line = in.readLine();

                if (line.startsWith("#") || line.startsWith("@")) continue;

                QStringList strList = line.split(QRegExp("[ ,\t;]"), Qt::SkipEmptyParts);
                if (strList.isEmpty()) continue;

                if (strList.count() > 2) {
                    qDebug() <<  "Multiple columns in multiple files!!! "
                              << fileInfo.absoluteFilePath();
                    return 1;
                }
                else if (strList.count() == 2) {
                    matrix->at(nFile,row) = strList.at(1).toDouble();
                }
                else {
                    matrix->at(nFile,row) = strList.at(0).toDouble();
                }

                row++;
            }
            if (row != snapshot[nFile]) {
                qDebug() <<  "Somethying were wrong with row in file!!! "
                          << fileInfo.absoluteFilePath();
                return 1;
            }
            nFile++;
        }
        if (nFile != m_nTrajectory) {
            qDebug() << "Something were wrong with number of files in multiple files!!!";
            return 1;
        }
    }
    else {
        qDebug() << "SINGLE" << fileList;

        QFile readFile(fileList.at(0).absoluteFilePath());
        if(!readFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Can't open " << fileList.at(0).absoluteFilePath() << readFile.errorString();
            return 1;
        }

        int row = 0;

        QTextStream in(&readFile);
        while (!in.atEnd())
        {
            QString line = in.readLine();

            if (line.startsWith("#") || line.startsWith("@")) continue;

            //\\d*(\t|,|;|\\s)\\d*
            QStringList strList = line.split(QRegExp("[ ,\t;]"), Qt::SkipEmptyParts);
            if (strList.isEmpty()) continue;

            for (int col = 0; col < m_nTrajectory; ++col) {
                matrix->at(col,row) = strList.at(col).toDouble();
                if ((col == m_nTrajectory-1) && (col != strList.count()-1)) {
                    qDebug() <<  "Somethying were wrong with row in file!!! "
                              << fileList.at(0).absoluteFilePath() << "...line "
                              << line << col << m_nTrajectory;
                    return 1;
                }
            }
            row++;
        }
        if (row != snapshot.at(0)) {
            qDebug() << "Something were wrong with number of files in multiple files!!!";
            return 1;
        }
    }
    qDebug() << "FILE READ!!!";
    return 0;
}

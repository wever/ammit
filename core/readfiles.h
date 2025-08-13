#ifndef READFILES_H
#define READFILES_H

#include<QDirIterator>
#include "matrix2d.h"


#include <QObject>

/*! \brief Class for reading files or multiple files.
 *         Brief description continued.
 *
 *  Class for reading files or multiple files given one folder and a wildcard.
 */
class ReadFiles : public QObject
{
    Q_OBJECT
public:
    //*! A constructor.
    /*!
     *   A more elaborate description of the constructor.
     */
    ReadFiles(QDir dir);
    int readFile(Matrix2D<double> *matrix);
    int checkData();

    const int& getNTrajectory() const {return m_nTrajectory;}
    const QVector<int>& getVecSnapshot() const {return snapshot;}
    const int& getNSnapshot() const {return m_nSnapshot;}

//    int getNSnapshot() const { return m_nSnapshot; }
//    int getNMeasurement() const { return m_nTrajectory; }

signals:
    void logText(QString str);

private:
    //! A private variable.
    /*!
     *  Information about input file directories.
     */
    QDir m_dir;

    //! A function variable.
    /*!
     *  Details.
     *  @param .
     *  @return success or failure.
    */
    int sortFiles();

    //! A pointer variable.
    /*!
     *  Details.
     */
    double *arrVarVector2D;

    //! A private variable.
    /*!
     *  Container for list of filename(s).
     */
    QList<QFileInfo> fileList;

    //! A private variable.
    /*!
     *  If there is one file `false` or more `true`.
     */
    bool multipleFiles;

//    QVector<int> m_nSnapshot;
    QVector<int> snapshot;

    //! A private variable.
    /*!
     *  Number of trajectory snapshots.
     */
    int m_nSnapshot;

    //! A private variable.
    /*!
     *  Number of different trajectories (e.g. number of replicas).
     */
    int m_nTrajectory;
};

#endif // READFILES_H

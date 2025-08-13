#ifndef CORE_H
#define CORE_H

#include "histogram.h"
#include "matrix2d.h"
#include <QDir>

class Core : public QObject
{
    Q_OBJECT
public:
    Core(QString energyStr, QString v1Str, QString v2Str, QStringList filters, int nBins,
         QString umbrellaStr, double targetTemp, double dampWHAM, QString tempStr, bool isTempDependent,
         bool isGuessfk, const std::string units, int maxIt, double etol);

    ~Core();

    int checkAllFiles();
    int readAllFiles();
    int calcHistograms();

    int makeReducedPotential();
//    int calcFreeEnergy();

    Matrix2D<double> *m_energyData;
    Matrix2D<double> *m_enerReduced;
    Matrix2D<double> *m_v1Data;
    Matrix2D<double> *m_v2Data;
    Matrix2D<double> *m_umbrellaData;
    Matrix2D<double> *m_tempData;
    Matrix2D<double> *m_fk;
    Matrix2D<int> *m_Nk;

    Matrix2D<double> *m_beta;
    double m_betaTarget;

    Histogram *m_histEnergy;
    Histogram *m_histV1;
    Histogram *m_histV2;

    int m_nTrajectory;
    int m_nSnapshot;
    int m_nBins;

    bool m_isGuessfk;

    double m_targetTemp;
    double m_dampWHAM;
    int m_maxIt;
    double m_etol;

private:
    QString m_energyStr;
    QString m_v1Str;
    QString m_v2Str;
    QStringList m_filters;
    QString m_umbrellaStr;
    QString m_tempStr;
    bool m_isTempDependent;

    std::string m_units;

    QDir dir;

    QVector<QVector<int>> checkData;

    int checkInputFiles(QString strPath);
    int readInputFiles(QString strPath, Matrix2D<double> *m);
    int checkDir(QDir *directory);

    void translate2MinCols(Matrix2D<double> *m);

    void calcMultiBeta();
    void calcBeta();

};

#endif // CORE_H

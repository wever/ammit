#ifndef MBAR_H
#define MBAR_H

#include "core.h"
#include "histogram2d.h"

#include <QObject>

class MBAR : public QObject
{
    Q_OBJECT
public:
    MBAR(Core *core);

    double update_mbar(Matrix2D<double> *logZ);
    void guessLogZ(Matrix2D<double> *logZ);
    void shift2Zero(Matrix2D<double> *logZ, int loopValue);
    void getLogW();

    int mbar_scf();
    int mbar_scf2();

    int mbar_calcPMFHist();

    Matrix2D<double> *m_logZ;
    Matrix2D<double> *m_res;

private:
    Core *m_core;

    inline double logAdd(double a , double b);

    Matrix2D<double> *m_logW;
    Matrix2D<double> *m_theta;
    Matrix2D<double> *m_logDen;
    Matrix2D<double> *m_logDen2;
    Matrix2D<double> *m_logTotalRow;

};

#endif // MBAR_H

#ifndef WHAM_H
#define WHAM_H

#include "core.h"
#include "histogram.h"


#include <QObject>

class WHAM : public QObject
{
    Q_OBJECT
public:
    WHAM(Core *core);

    double update_wham(Matrix2D<double> *logZ);
    void guessLnZ(Matrix2D<double> *logZ);
    void getLogZ(Matrix2D<double> *logZ);
    void shift2Zero(Matrix2D<double> *logZ, int loopValue);

    int wham_scf();
    int wham_scf2();

    Matrix2D<double> *m_logZ;
    Matrix2D<double> *m_res;

private:
    Core *m_core;

    inline double logAdd(double a , double b);
    void calcLogHist();


    Matrix2D<double> *m_logTotalBin;
    Matrix2D<double> *m_logDOS;
    Matrix2D<double> *m_logTotalRow;
};

#endif // WHAM_H

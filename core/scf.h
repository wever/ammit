#ifndef SCF_H
#define SCF_H

#include "mbar.h"
#include "wham.h"

#include "matrix2d.h"


#include <QObject>

class SCF : public QObject
{
    Q_OBJECT
public:
    SCF(Core *core);
    ~SCF();

    int doSCF(MBAR *mbar);
    int doSCF(WHAM *wham);

private:
    void initializaFk(Matrix2D<double> &f, Matrix2D<double> &res, Matrix2D<double> &mat);

    MBAR *m_mbar;
    WHAM *m_wham;

    int m_nbasis;
    int m_maxBasis;

    int m_maxIteration;

    double m_minErr;
    double m_tol;

    Matrix2D<double> *m_fkImp;


    Matrix2D<double> *m_fDiis;
    Matrix2D<double> *m_resDiis;
    Matrix2D<double> *m_lastFk;
    Matrix2D<double> *m_mat;
    Matrix2D<double> *m_mat2;
    Matrix2D<double> *m_coef;
};

#endif // SCF_H

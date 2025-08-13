#include "scf.h"
#include "util.h"
#include "core.h"

#include <QDebug>

SCF::SCF(Core *core)
{
    m_tol = core->m_etol;
    m_nbasis = 1;
    m_maxBasis = 12;
    m_maxIteration = core->m_maxIt;
    m_fDiis= new Matrix2D<double>(core->m_nTrajectory, m_maxBasis+1);
    m_resDiis = new Matrix2D<double>(core->m_nTrajectory, m_maxBasis+1);

    m_fkImp = new Matrix2D<double>(core->m_nTrajectory);


    m_mat = new Matrix2D<double>(m_maxBasis, m_maxBasis);
    m_coef = new Matrix2D<double>(m_maxBasis+1);

}

SCF::~SCF()
{
    if (!(m_fDiis == nullptr))
    {
        qDebug() << QString("Deallocating tring matrix f");
        delete m_fDiis;
    }

    if (!(m_resDiis == nullptr))
    {
        qDebug() << QString("Deallocating residue matrix f");
        delete m_resDiis;
    }
    if (!(m_fkImp == nullptr))
    {
        qDebug() << QString("Deallocating best matrix f");
        delete m_fkImp;
    }
    if (!(m_mat == nullptr))
    {
        qDebug() << QString("Deallocating DIIS matrix");
        delete m_mat;
    }
    if (!(m_coef == nullptr))
    {
        qDebug() << QString("Deallocating coef matrix");
        delete m_coef;
    }
}

int SCF::doSCF(MBAR *mbar)
{
    double err;
    err = mbar->update_mbar(mbar->m_logZ);
    m_minErr = err;
    bool isNormalize = true;
    int nStep = 0;

    int maxIdxRes;

    for (int it=0; it < m_maxIteration; it++) {
        std::cout << "MDIIS..." << typeid(mbar).name() << std::endl;
        std::cout << "\n\nit.: " << it  << "\tnBasis: " << m_nbasis << "\tERROR: " << err << "\t" << "(" << m_tol << ")" << std::endl << std::endl;

        Matrix2D<double> coef_diis =Matrix2D<double>(m_nbasis+1);

        Matrix2D<double> mat_diis =Matrix2D<double>(m_nbasis, m_nbasis);
        Matrix2D<double> mat2_diis =Matrix2D<double>(m_nbasis+1, m_nbasis+1);

        if (it == 0) {

            for(int i=0;i<mbar->m_logZ->getCol();i++) {
                m_fDiis->at(i,0) = mbar->m_logZ->at(i);
                m_resDiis->at(i,0) = mbar->m_res->at(i);
            }
            m_mat->at(0,0) = dotRow(mbar->m_res, 0, mbar->m_res, 0, isNormalize);
        }

        coef_diis.at(m_nbasis) = -1.0;

        for (int i = 0; i < m_nbasis; i++ ) {
            for (int j = 0; j < m_nbasis; j++ ) {
                mat_diis.at(i,j) = m_mat->at(i,j);
                mat2_diis.at(i,j) = mat_diis.at(i,j);
            }
        }

        for (int i = 0; i < m_nbasis+1; i++ ) {
           mat2_diis.at(i,m_nbasis) = -1.0;
           mat2_diis.at(m_nbasis,i) = -1.0;
         }

        std::cout << "MAT:" << std::endl;
        std::cout << m_mat;
        std::cout << "MAT2:" << std::endl;
        std::cout << mat2_diis;

         mat2_diis.at(m_nbasis,m_nbasis) = 0.0;


         solveLinearEq(mat2_diis, coef_diis);

         std::cout << "coef(AFTER)" << std::endl;
         std::cout << coef_diis;
         for (int i=0;i<mbar->m_logZ->getCol();i++) m_fDiis->at(i,m_nbasis) = 0.0;


         std::cout << "F AND RES BEFORE" << std::endl;
         std::cout << m_fDiis;
         std::cout << m_resDiis;


         for (int i=0;i<m_nbasis;i++) {
             for (int j=0;j<mbar->m_logZ->getCol();j++) {
//             m_fDiis->at(i,m_nbasis) += m_core->m_dampWHAM*m_resDiis->at(i);
             m_fDiis->at(j,m_nbasis) += coef_diis.at(i)*(m_fDiis->at(j,i) + 1.0*m_resDiis->at(j,i));
//             std::cout << m_fDiis->at(j,m_nbasis) << coef_diis.at(i) << "\t" << m_resDiis->at(j,i) <<"\t" << m_fDiis->at(j,i) << std::endl;

             }
         }

//         std::cout << "fk_diis(AFTER)" << std::endl;
//         std::cout << m_fDiis;
//         std::cout << "res_diis(AFTER)" << std::endl;
//         std::cout << m_resDiis;

         for (int i=1;i<mbar->m_logZ->getCol();i++) {
             m_fDiis->at(i,m_nbasis) -=m_fDiis->at(0,m_nbasis);
             mbar->m_logZ->at(i) = m_fDiis->at(i,m_nbasis);
//             m_resDiis->at(i,m_nbasis) -= m_resDiis->at(0,m_nbasis);
  //           mbar->m_res->at(i) = m_resDiis->at(i,m_nbasis);
         }
         mbar->m_logZ->at(0) = 0.0;
         m_fDiis->at(0,m_nbasis) = 0.0;
        // mbar->m_res->at(0) = 0.0;
         //res_diis.at(0,m_nbasis) = 0.0;




         err = mbar->update_mbar(mbar->m_logZ);


         std::cout << "LAST F AND LAST" << std::endl;
         std::cout << mbar->m_logZ;
         std::cout << mbar->m_res;



         std::cout << "ERROR: " << err << "\t" << "ERROR MIN.: " << m_minErr << std::endl;

         if (err < m_minErr) {
             *(m_fkImp) = *(mbar->m_logZ);
             m_minErr = err;
         }

//         std::cout << "PRINTING DIAGONAL MAT:" << std::endl;
         maxIdxRes = 0;
         double maxRes;
         for(int i=1;i<m_nbasis;i++) {
//             std::cout << mat_diis.at(i,i) << std::endl;
             if (mat_diis.at(i,i) > mat_diis.at(maxIdxRes, maxIdxRes)) maxIdxRes=i;
         }

         maxRes = mat_diis.at(maxIdxRes, maxIdxRes);

         Matrix2D<double> dotProdMatrix = *(mbar->m_res) * *(mbar->m_res);
         double dotProd = dotProdMatrix.sum()/mbar->m_logZ->getCol();

         std::cout << "maxidx.: " << maxIdxRes << "\t" << "MAX: " << maxRes << "\t" << "DOT: " << dotProd << std::endl;

         if (dotProd >= maxRes) {
             std::cout << "dotProd >= maxRes" << std::endl;
             if (m_nbasis >=2) {
                 std::cout << "m_nbasis>=2" << std::endl;
                 if (m_nbasis-1 != maxRes) {
                     for (int i=0;i<mbar->m_logZ->getCol();i++) {
//                         std::cout << "fk_diis.at(i, maxIdxRes)= " << m_fDiis->at(i, maxIdxRes) << "\t"
//                                   << "fk_diis.at(i,m_nbasis-1) = " << m_fDiis->at(i,m_nbasis-1);
                         m_fDiis->at(i, maxIdxRes) = m_fDiis->at(i,m_nbasis-1);
                         m_resDiis->at(i,maxIdxRes) = m_resDiis->at(i,m_nbasis-1);
                     }
                     m_mat->fill(-1.0);
                     for (int i=0;i<m_nbasis-1;i++) {
                         for (int j=0;j<m_nbasis-1;j++) {
                             m_mat->at(i,j) = mat_diis.at(i,j);
                         }
                     }
                     for (int i=0;i<m_nbasis-1;i++) {
                         if ( i == maxRes) continue;
                         m_mat->at(maxIdxRes, i) = mat_diis.at(i,m_nbasis-1);
                         m_mat->at(i, maxIdxRes) = mat_diis.at(m_nbasis-1, i);
                     }
                      m_mat->at(maxIdxRes, maxIdxRes) = mat_diis.at(m_nbasis-1, m_nbasis-1);
                 }
                 std::cout << "MAT nB--:" << std::endl;
                 std::cout << m_mat;
                 m_nbasis--;
                 continue;
             }
             else {
                 m_mat->fill(-1.0);
                 std::cout << "m_nbasis<2" << std::endl;
                 for(int i=0;i<mbar->m_logZ->getCol();i++) {
                     m_fDiis->at(i,0) = mbar->m_logZ->at(i);
                     m_resDiis->at(i,0) = mbar->m_res->at(i);
                 }
                 m_mat->at(0,0) = dotRow(mbar->m_res, 0, mbar->m_res, 0, isNormalize);
                 continue;
             }
         }

         std::cout << "dotProd < maxRes" << std::endl;
         m_mat->fill(-1.0);
         for (int i=0;i<m_nbasis;i++) {
             for (int j=0;j<m_nbasis;j++) {
                 m_mat->at(i,j) = mat_diis.at(i,j);
             }
         }
         if (m_nbasis < m_maxBasis) {
             maxIdxRes = m_nbasis;
             m_nbasis++;
         }



         for (int i=0;i<mbar->m_logZ->getCol();i++) {
             m_fDiis->at(i, maxIdxRes) = mbar->m_logZ->at(i);
             m_resDiis->at(i,maxIdxRes) = mbar->m_res->at(i);
//             std::cout << m_fDiis->at(i, maxIdxRes) << "\t"
//                       << m_resDiis->at(i,maxIdxRes) << std::endl;
         }


         for (int i=0;i<m_nbasis;i++) {
             double sumDot = 0.0;
             for (int j=0;j<mbar->m_logZ->getCol();j++) {
                 sumDot += m_resDiis->at(j, i)*mbar->m_res->at(j);
             }
             sumDot /= mbar->m_logZ->getCol();
             std::cout <<"dot\t" << i << "\t" << m_nbasis << std::endl;
//             double dot = dotRow(res_diis, i, wham->m_res, 0, isNormalize);
             m_mat->at(i, maxIdxRes) = sumDot;
             m_mat->at(maxIdxRes, i) = sumDot;
         }
         std::cout << "mat" << std::endl;
         std::cout << m_mat;

         if (err < m_tol) {
          nStep = it;
          break;
         }
    }
    if (err < m_tol) {
        std::cout << "CONVERGED AFTER " << nStep << " STEPS!!!" << std::endl;
    }
    else {
        std::cout << "!!!NOT CONVERGED!!!" << std::endl;

    }

    *(mbar->m_logZ) = *(m_fkImp);
//    mbar->getLogZ(mbar->m_logZ);
    return 0;
}

int SCF::doSCF(WHAM *wham)
{
    double err;
    err = wham->update_wham(wham->m_logZ);
    m_minErr = err;
    bool isNormalize = true;
    int nStep = 0;

    int maxIdxRes;

    for (int it=0; it < m_maxIteration; it++) {
        std::cout << "MDIIS..." << typeid(wham).name() << std::endl;
        std::cout << "\n\nit.: " << it  << "\tnBasis: " << m_nbasis << "\tERROR: " << err << "\t" << "(" << m_tol << ")" << std::endl << std::endl;

        Matrix2D<double> coef_diis =Matrix2D<double>(m_nbasis+1);

        Matrix2D<double> mat_diis =Matrix2D<double>(m_nbasis, m_nbasis);
        Matrix2D<double> mat2_diis =Matrix2D<double>(m_nbasis+1, m_nbasis+1);

        if (it == 0) {

            for(int i=0;i<wham->m_logZ->getCol();i++) {
                m_fDiis->at(i,0) = wham->m_logZ->at(i);
                m_resDiis->at(i,0) = wham->m_res->at(i);
            }
            m_mat->at(0,0) = dotRow(wham->m_res, 0, wham->m_res, 0, isNormalize);
        }

        coef_diis.at(m_nbasis) = -1.0;

        for (int i = 0; i < m_nbasis; i++ ) {
            for (int j = 0; j < m_nbasis; j++ ) {
                mat_diis.at(i,j) = m_mat->at(i,j);
                mat2_diis.at(i,j) = mat_diis.at(i,j);
            }
        }

        for (int i = 0; i < m_nbasis+1; i++ ) {
           mat2_diis.at(i,m_nbasis) = -1.0;
           mat2_diis.at(m_nbasis,i) = -1.0;
         }

        std::cout << "MAT:" << std::endl;
        std::cout << m_mat;
        std::cout << "MAT2:" << std::endl;
        std::cout << mat2_diis;

         mat2_diis.at(m_nbasis,m_nbasis) = 0.0;


         solveLinearEq(mat2_diis, coef_diis);

         std::cout << "coef(AFTER)" << std::endl;
         std::cout << coef_diis;
         for (int i=0;i<wham->m_logZ->getCol();i++) m_fDiis->at(i,m_nbasis) = 0.0;


         std::cout << "F AND RES BEFORE" << std::endl;
         std::cout << m_fDiis;
         std::cout << m_resDiis;


         for (int i=0;i<m_nbasis;i++) {
             for (int j=0;j<wham->m_logZ->getCol();j++) {
//             m_fDiis->at(i,m_nbasis) += m_core->m_dampWHAM*m_resDiis->at(i);
             m_fDiis->at(j,m_nbasis) += coef_diis.at(i)*(m_fDiis->at(j,i) + 1.0*m_resDiis->at(j,i));
//             std::cout << m_fDiis->at(j,m_nbasis) << coef_diis.at(i) << "\t" << m_resDiis->at(j,i) <<"\t" << m_fDiis->at(j,i) << std::endl;

             }
         }

//         std::cout << "fk_diis(AFTER)" << std::endl;
//         std::cout << m_fDiis;
//         std::cout << "res_diis(AFTER)" << std::endl;
//         std::cout << m_resDiis;

         for (int i=1;i<wham->m_logZ->getCol();i++) {
             m_fDiis->at(i,m_nbasis) -=m_fDiis->at(0,m_nbasis);
             wham->m_logZ->at(i) = m_fDiis->at(i,m_nbasis);
//             m_resDiis->at(i,m_nbasis) -= m_resDiis->at(0,m_nbasis);
  //           wham->m_res->at(i) = m_resDiis->at(i,m_nbasis);
         }
         wham->m_logZ->at(0) = 0.0;
         m_fDiis->at(0,m_nbasis) = 0.0;
        // wham->m_res->at(0) = 0.0;
         //res_diis.at(0,m_nbasis) = 0.0;




         err = wham->update_wham(wham->m_logZ);


         std::cout << "LAST F AND LAST" << std::endl;
         std::cout << wham->m_logZ;
         std::cout << wham->m_res;



         std::cout << "ERROR: " << err << "\t" << "ERROR MIN.: " << m_minErr << std::endl;

         if (err < m_minErr) {
             *(m_fkImp) = *(wham->m_logZ);
             m_minErr = err;
         }

//         std::cout << "PRINTING DIAGONAL MAT:" << std::endl;
         maxIdxRes = 0;
         double maxRes;
         for(int i=1;i<m_nbasis;i++) {
//             std::cout << mat_diis.at(i,i) << std::endl;
             if (mat_diis.at(i,i) > mat_diis.at(maxIdxRes, maxIdxRes)) maxIdxRes=i;
         }

         maxRes = mat_diis.at(maxIdxRes, maxIdxRes);

         Matrix2D<double> dotProdMatrix = *(wham->m_res) * *(wham->m_res);
         double dotProd = dotProdMatrix.sum()/wham->m_logZ->getCol();

         std::cout << "maxidx.: " << maxIdxRes << "\t" << "MAX: " << maxRes << "\t" << "DOT: " << dotProd << std::endl;

         if (dotProd >= maxRes) {
             std::cout << "dotProd >= maxRes" << std::endl;
             if (m_nbasis >=2) {
                 std::cout << "m_nbasis>=2" << std::endl;
                 if (m_nbasis-1 != maxRes) {
                     for (int i=0;i<wham->m_logZ->getCol();i++) {
//                         std::cout << "fk_diis.at(i, maxIdxRes)= " << m_fDiis->at(i, maxIdxRes) << "\t"
//                                   << "fk_diis.at(i,m_nbasis-1) = " << m_fDiis->at(i,m_nbasis-1);
                         m_fDiis->at(i, maxIdxRes) = m_fDiis->at(i,m_nbasis-1);
                         m_resDiis->at(i,maxIdxRes) = m_resDiis->at(i,m_nbasis-1);
                     }
                     m_mat->fill(-1.0);
                     for (int i=0;i<m_nbasis-1;i++) {
                         for (int j=0;j<m_nbasis-1;j++) {
                             m_mat->at(i,j) = mat_diis.at(i,j);
                         }
                     }
                     for (int i=0;i<m_nbasis-1;i++) {
                         if ( i == maxRes) continue;
                         m_mat->at(maxIdxRes, i) = mat_diis.at(i,m_nbasis-1);
                         m_mat->at(i, maxIdxRes) = mat_diis.at(m_nbasis-1, i);
                     }
                      m_mat->at(maxIdxRes, maxIdxRes) = mat_diis.at(m_nbasis-1, m_nbasis-1);
                 }
                 std::cout << "MAT nB--:" << std::endl;
                 std::cout << m_mat;
                 m_nbasis--;
                 continue;
             }
             else {
                 m_mat->fill(-1.0);
                 std::cout << "m_nbasis<2" << std::endl;
                 for(int i=0;i<wham->m_logZ->getCol();i++) {
                     m_fDiis->at(i,0) = wham->m_logZ->at(i);
                     m_resDiis->at(i,0) = wham->m_res->at(i);
                 }
                 m_mat->at(0,0) = dotRow(wham->m_res, 0, wham->m_res, 0, isNormalize);
                 continue;
             }
         }

         std::cout << "dotProd < maxRes" << std::endl;
         m_mat->fill(-1.0);
         for (int i=0;i<m_nbasis;i++) {
             for (int j=0;j<m_nbasis;j++) {
                 m_mat->at(i,j) = mat_diis.at(i,j);
             }
         }
         if (m_nbasis < m_maxBasis) {
             maxIdxRes = m_nbasis;
             m_nbasis++;
         }



         for (int i=0;i<wham->m_logZ->getCol();i++) {
             m_fDiis->at(i, maxIdxRes) = wham->m_logZ->at(i);
             m_resDiis->at(i,maxIdxRes) = wham->m_res->at(i);
//             std::cout << m_fDiis->at(i, maxIdxRes) << "\t"
//                       << m_resDiis->at(i,maxIdxRes) << std::endl;
         }


         for (int i=0;i<m_nbasis;i++) {
             double sumDot = 0.0;
             for (int j=0;j<wham->m_logZ->getCol();j++) {
                 sumDot += m_resDiis->at(j, i)*wham->m_res->at(j);
             }
             sumDot /= wham->m_logZ->getCol();
             std::cout <<"dot\t" << i << "\t" << m_nbasis << std::endl;
//             double dot = dotRow(res_diis, i, wham->m_res, 0, isNormalize);
             m_mat->at(i, maxIdxRes) = sumDot;
             m_mat->at(maxIdxRes, i) = sumDot;
         }
         std::cout << "mat" << std::endl;
         std::cout << m_mat;

         if (err < m_tol) {
          nStep = it;
          break;
         }
    }
    if (err < m_tol) {
        std::cout << "CONVERGED AFTER " << nStep << " STEPS!!!" << std::endl;
    }
    else {
        std::cout << "!!!NOT CONVERGED!!!" << std::endl;

    }

    *(wham->m_logZ) = *(m_fkImp);
    wham->getLogZ(wham->m_logZ);
    return 0;
}

void SCF::initializaFk(Matrix2D<double> &f, Matrix2D<double> &res, Matrix2D<double> &mat)
{
    for(int i=0;i<f.getCol();i++) {
        m_fDiis->at(i,0) = f.at(i);
        m_resDiis->at(i,0) = res.at(i);
    }
    bool isNormalize = true;
    mat.at(0,0) = dotRow(res, 0, res, 0, isNormalize);

}

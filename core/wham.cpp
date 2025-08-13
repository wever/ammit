#include "wham.h"
#include "core.h"
#include "constants.h"
#include "scf.h"


WHAM::WHAM(Core *core) :
    m_core(core)
{

    m_logZ = new Matrix2D<double>(core->m_nTrajectory);
    m_logDOS = new Matrix2D<double>(core->m_nBins);
    m_logTotalBin = new Matrix2D<double>(core->m_nBins);
    m_logTotalRow= new Matrix2D<double>(core->m_nTrajectory);
    m_res = new Matrix2D<double>(core->m_nTrajectory);

    core->calcHistograms();
    std::cout << "CALCULATING LOG HISTOGRAMS..." << std::endl;

    calcLogHist();

    if (m_core->m_isGuessfk) guessLnZ(m_logZ);

    std::cout << m_logZ << std::endl << std::endl;
    std::cout << m_logDOS << std::endl << std::endl;
    std::cout << m_logTotalBin << std::endl << std::endl;
    std::cout << m_logTotalRow << std::endl << std::endl;
/*
    int j = 0;
    for (int i=0; i < 1400;i++) {
        j+=core->m_histEnergy->m_histTotal->at(i);
        std::cout << "h[" << i << "] = " << core->m_histEnergy->m_histTotal->at(i) << "\tj: " << j << std::endl << std::endl;
    }
    */
    update_wham(m_logZ);

    delete m_core->m_energyData;
    m_core->m_energyData = nullptr;
    delete m_core->m_v1Data;
    m_core->m_v1Data = nullptr;
    delete m_core->m_v2Data;
    m_core->m_v2Data = nullptr;

}

double WHAM::update_wham(Matrix2D<double> *logZ )
{
    std::cout << "UPDATING WHAM..." << std::endl;
    double logDen;

    for (int i=0;i<m_core->m_nBins;i++) {
        if (m_logTotalBin->at(i) <= constants::minLog) {
            m_logDOS->at(i) = constants::minLog;
            continue;
        }
        logDen =  constants::minLog;
        for (int j=0;j<m_core->m_nTrajectory;j++) {
             /*std::cout << "logDen= " << logDen << std::endl;
             std::cout << "i=" << i << "\tj= " << j << "\thistTotal" << m_core->m_histEnergy->m_histTotal->at(i) << "\tlogHTot= " << m_logTotalRow->at(j) << "\tbeta= " <<
                          foraBeta <<"\thistEnergy=" << m_core->m_histEnergy->m_histCenters->at(i)
                       <<"\tfk= " << m_logZ->at(j) << "\tlogDen= " << logDen <<"\tsumA: "
                       <<m_logTotalRow->at(j) - foraBeta*m_core->m_histEnergy->m_histCenters->at(i) -logZ->at(j)<< "\tsumAC: "
                       <<m_logTotalRow->at(j) - foraBeta*m_core->m_histEnergy->m_histCenters->at(i) -logZ->at(j)
                         + std::log(1.0 + std::exp(-(m_logTotalRow->at(j) -foraBeta*m_core->m_histEnergy->m_histCenters->at(i)-logZ->at(j) - logDen))) << std::endl;
*/
            logDen = logAdd(logDen, m_logTotalRow->at(j)
                            -m_core->m_beta->at(j)*m_core->m_histEnergy->m_histCenters->at(i)
                            -logZ->at(j));


        }
        m_logDOS->at(i) = m_logTotalBin->at(i) - logDen;
    }

    shift2Zero(m_logDOS, m_core->m_nBins);
//    for (int i=0;i<m_core->m_nBins;i++) {
//        std::cout << i << "\tlnDos[" << i << "]: " << std::setprecision(20) << m_logDOS->at(i) << "\tlog(totalBin):" <<  std::log(m_core->m_histEnergy->m_histTotal->at(i)) <<  "\thistsum):" << m_core->m_histEnergy->m_histogram->sum()<< std::endl;
//    }
    getLogZ(m_res);

    for (int i=0;i<m_core->m_nTrajectory;i++) {
//        std::cout << "logZ[" << i <<"]= " << logZ->at(i)
//                  << "res[" << i <<"]= " << m_res->at(i) << std::endl;
    }

    double err = 0.0;
    for (int i=0;i<m_core->m_nTrajectory;i++) {
        m_res->at(i) -= m_logZ->at(i);
        double absDiff = std::abs(m_res->at(i));
        if (absDiff > err) err = absDiff;
    }

    for (int i=0;i<m_core->m_nTrajectory;i++) {
//        std::cout << "res[" << i <<"]= " << m_res->at(i) << std::endl;
    }

    return err;
}

void WHAM::guessLnZ(Matrix2D<double> *logZ)
{
//    lnZ->at(0) = 0.0;
    double dBeta;
    double dLnZ;
    double sumHist;

    for (int i=1; i<m_core->m_nTrajectory;i++) {
        dBeta = m_core->m_beta->at(i) - m_core->m_beta->at(i-1);
        dLnZ = constants::minLog;
        sumHist = 0.0;

        for (int j=0;j<m_core->m_nBins;j++) {
            if (m_core->m_histEnergy->m_histogram->at(i,j) <= 0) continue;
            sumHist += m_core->m_histEnergy->m_histogram->at(i,j);
            dLnZ = logAdd(dLnZ, std::log(m_core->m_histEnergy->m_histogram->at(i,j)) + dBeta*m_core->m_histEnergy->m_histCenters->at(j));
            /*std::cout << "i=" << i << "\tj= " << j << "\th= " << m_core->m_histEnergy->m_histogram->at(i,j) << "\tcenter= " <<
                         m_core->m_histEnergy->m_histCenters->at(j) <<"\tsumHist=" << sumHist
                      <<"\tdlnz= " << dLnZ << std::endl;*/

        }

        logZ->at(i) = logZ->at(i-1) + (sumHist > 0 ? std::log(sumHist) - dLnZ : 0);
//        std::cout << "lnz=" << lnZ->at(i) << std::endl;
    }
    shift2Zero(logZ, m_core->m_nTrajectory);
     for (int i=0;i<m_core->m_nTrajectory;i++) {
         std::cout << "GUESS lnZ[" << i << "]" << logZ->at(i) << std::endl;
     }
}

void WHAM::getLogZ(Matrix2D<double> *logZ)
{
    for (int i=0;i<m_core->m_nTrajectory;i++) {
        logZ->at(i) = constants::minLog;
        for (int j=0;j<m_core->m_nBins;j++) {
            if(m_logDOS->at(j) <= constants::minLog) continue;
            logZ->at(i) = logAdd(logZ->at(i), m_logDOS->at(j)
                                 -m_core->m_beta->at(i)*m_core->m_histEnergy->m_histCenters->at(j));
        }
//        std::cout << "logZ[" << i << "]= " << logZ->at(i) << std::endl;
    }
    shift2Zero(logZ, m_core->m_nTrajectory);
    for (int i=0;i<m_core->m_nTrajectory;i++) {
        std::cout << "GET lnZ[" << i << "]" << std::setprecision(12) << logZ->at(i) << std::endl;
    }
}

void WHAM::shift2Zero(Matrix2D<double> *logX, int loopValue)
{
    for (int i=1;i<loopValue;i++) {
        if (logX->at(i) > constants::minLog) logX->at(i) -=  logX->at(0);
    }
    logX->at(0) = 0.0;
}

int WHAM::wham_scf()
{
//    SCF scf;
    double err = 0.0;
    for (int i=0;i<m_core->m_maxIt;i++) {
//        scf.doSCF(m_res, m_logZ);
        err = update_wham(m_logZ);

        if (m_core->m_dampWHAM > 0) {
            for (int i=0;i<m_core->m_nTrajectory;i++) {
                m_logZ->at(i) += m_core->m_dampWHAM*m_res->at(i);
            }
            shift2Zero(m_logZ, m_core->m_nTrajectory);
        }

        std::cout << "\r" << "SCF STEP: " << i << std::endl;
        std::cout << "\r" << "SCF ERROR: " << err << "\t(tol.: " << m_core->m_etol << ")" << std::endl;

        if (err < m_core->m_etol) {
            for (int i=0;i<m_core->m_nTrajectory;i++) {
                std::cout << "fk[" << i << "] = " << m_logZ->at(i) << std::endl;
            }
            std::cout << "CONVERGED AFTER " << i << " ITERACTIONS!! \nERROR: " << err << std::endl;
            return 0;
        }
    }
    return 1;

}

int WHAM::wham_scf2()
{
    SCF scf(m_core);
    scf.doSCF(this);
}

inline double WHAM::logAdd(double a, double b)
{
    double c;
    /* ensure a >= b */
    if (a < b) {
        c = a; a = b; b = c;
    }
      return ((c = a - b) > constants::maxExpDiff) ? a : a + log(1.0 + std::exp(-c));
}

void WHAM::calcLogHist()
{
    std::cout << "CALCULATING HISTOGRAM LOGARITHM..." << std::endl;
    Matrix2D<int> sumRows = m_core->m_histEnergy->m_histogram->sumRows();
    Matrix2D<int> sumCols = m_core->m_histEnergy->m_histogram->sumCols();
    for (int i=0;i<m_core->m_nTrajectory;i++) {
        for (int j=0;j<m_core->m_nBins;j++) {
            if (m_core->m_histEnergy->m_histTotal->at(j) <= 0) {
                m_logTotalBin->at(j) = constants::minLog;
                continue;
            }
//            std::cout << "i: " << i << "\tj: " << j << "\tsumCol" << sumCols.getCol() << "\tsumrows: " << sumRows.getCol() << std::endl;
            m_logTotalBin->at(j) = std::log(m_core->m_histEnergy->m_histTotal->at(j));
        }
        m_logTotalRow->at(i) += std::log(sumRows.at(i));
    }
    std::cout << m_logTotalBin;
    std::cout << m_logTotalRow;
}

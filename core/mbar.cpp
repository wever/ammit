#include "mbar.h"
#include "core.h"
#include "constants.h"
#include "scf.h"


MBAR::MBAR(Core *core) :
    m_core(core)
{

    m_logZ = new Matrix2D<double>(core->m_nTrajectory);
    m_logW = new Matrix2D<double>(core->m_nTrajectory, core->m_nSnapshot);
    m_logDen= new Matrix2D<double>(core->m_nTrajectory, core->m_nSnapshot);
    m_logDen2= new Matrix2D<double>(core->m_nTrajectory, core->m_nSnapshot);
    m_logTotalRow= new Matrix2D<double>(core->m_nTrajectory);
    m_res = new Matrix2D<double>(core->m_nTrajectory);
    m_theta = new Matrix2D<double>(core->m_nTrajectory,core->m_nTrajectory);

    if (m_core->m_isGuessfk) guessLogZ(m_logZ);

    std::cout << m_logZ << std::endl << std::endl;
    std::cout << m_logW << std::endl << std::endl;
    std::cout << m_logDen << std::endl << std::endl;
    std::cout << m_logTotalRow << std::endl << std::endl;

//    update_mbar(m_logZ);

    /*
    delete m_core->m_energyData;
    m_core->m_energyData = nullptr;
    delete m_core->m_v1Data;
    m_core->m_v1Data = nullptr;
    delete m_core->m_v2Data;
    m_core->m_v2Data = nullptr;
    */

}

double MBAR::update_mbar(Matrix2D<double> *logZ )
{
    std::cout << "UPDATING MBAR..." << std::endl;
    double logSum;
    double energy;
    double err = 0.0;

    for (int i=0;i<m_core->m_nTrajectory;i++) {
        for (int j=0;j<m_core->m_nSnapshot;j++) {

            energy = m_core->m_energyData->at(i,j);
            logSum =  constants::minLog;
            for (int k=0;k<m_core->m_nTrajectory;k++) {

             /*std::cout << "logSum= " << logSum << std::endl;
             std::cout << "i=" << i << "\tj= " << j << "\thistTotal" << m_core->m_histEnergy->m_histTotal->at(i) << "\tlogHTot= " << m_logTotalRow->at(j) << "\tbeta= " <<
                          foraBeta <<"\thistEnergy=" << m_core->m_histEnergy->m_histCenters->at(i)
                       <<"\tfk= " << m_logZ->at(j) << "\tlogSum= " << logSum <<"\tsumA: "
                       <<m_logTotalRow->at(j) - foraBeta*m_core->m_histEnergy->m_histCenters->at(i) -logZ->at(j)<< "\tsumAC: "
                       <<m_logTotalRow->at(j) - foraBeta*m_core->m_histEnergy->m_histCenters->at(i) -logZ->at(j)
                         + std::log(1.0 + std::exp(-(m_logTotalRow->at(j) -foraBeta*m_core->m_histEnergy->m_histCenters->at(i)-logZ->at(j) - logSum))) << std::endl;
*/
            logSum = logAdd(logSum, std::log(m_core->m_energyData->getCol())
                            - m_core->m_beta->at(k)*energy
                            - logZ->at(k));


        }
        m_logDen->at(i, j) = logSum;
//        std::cout << "logSum[" << i << "," << j << "] = " << m_logW->at(i, j) << "lntot: " << std::log(m_core->m_energyData->getCol()) << std::endl;
        }
    }
    for (int i=0;i<m_core->m_nTrajectory;i++) {
        logSum =  constants::minLog;
        for (int j=0;j<m_core->m_nTrajectory;j++) {
            for (int k=0;k<m_core->m_nSnapshot;k++) {
                energy = m_core->m_energyData->at(j,k);
                logSum = logAdd(logSum, - m_core->m_beta->at(i)*energy
                                - m_logDen->at(j, k));
            }
        }
        m_res->at(i) = logSum;
//        std::cout << "res[" << i << "] = " << m_res->at(i) - m_logZ->at(i) << std::endl;
    }
    shift2Zero(m_res, m_core->m_nTrajectory);
    shift2Zero(m_logZ, m_core->m_nTrajectory);

    for (int i=0;i<m_core->m_nTrajectory;i++) {
        m_res->at(i) -= m_logZ->at(i);
        std::cout << "res[" << i << "] = " << m_res->at(i) - m_logZ->at(i) << std::endl;
        double absDiff = std::abs(m_res->at(i));
        if (absDiff > err) err = absDiff;
    }


//    shift2Zero(m_logDOS, m_core->m_nBins);
//    for (int i=0;i<m_core->m_nBins;i++) {
//        std::cout << i << "\tlnDos[" << i << "]: " << std::setprecision(20) << m_logDOS->at(i) << "\tlog(totalBin):" <<  std::log(m_core->m_histEnergy->m_histTotal->at(i)) <<  "\thistsum):" << m_core->m_histEnergy->m_histogram->sum()<< std::endl;
//    }



    for (int i=0;i<m_core->m_nTrajectory;i++) {
//        std::cout << "res[" << i <<"]= " << m_res->at(i) << std::endl;
    }

    return err;
}

void MBAR::guessLogZ(Matrix2D<double> *logZ)
{
//    lnZ->at(0) = 0.0;
    double dBeta;
    double dLogZ;
    double energy = 0.0;;

    for (int i=1; i<m_core->m_nTrajectory;i++) {
        dBeta = m_core->m_beta->at(i) - m_core->m_beta->at(i-1);
        dLogZ = constants::minLog;
        energy = 0.0;


        for (int j=0;j<m_core->m_nSnapshot;j++) {
            energy = m_core->m_energyData->at(i,j);;
            dLogZ = logAdd(dLogZ, dBeta*energy);
            /*std::cout << "i=" << i << "\tj= " << j << "\th= " << m_core->m_histEnergy->m_histogram->at(i,j) << "\tcenter= " <<
                         m_core->m_histEnergy->m_histCenters->at(j) <<"\tsumHist=" << sumHist
                      <<"\tdlnz= " << dLnZ << std::endl;*/

        }

        logZ->at(i) = logZ->at(i-1) + (m_core->m_nSnapshot > 0 ? std::log(m_core->m_nSnapshot) - dLogZ : 0);
//        std::cout << "lnz=" << lnZ->at(i) << std::endl;
    }
    shift2Zero(logZ, m_core->m_nTrajectory);
     for (int i=0;i<m_core->m_nTrajectory;i++) {
         std::cout << "GUESS lnZ[" << i << "]" << logZ->at(i) << std::endl;
     }
}

void MBAR::shift2Zero(Matrix2D<double> *logX, int loopValue)
{
    for (int i=1;i<loopValue;i++) {
        if (logX->at(i) > constants::minLog) logX->at(i) -=  logX->at(0);
    }
    logX->at(0) = 0.0;
}

void MBAR::getLogW()
{
    std::cout << "MBAR, GETTING LOG W..." << std::endl;
    double logSum;
    double energy;
    *(m_logZ) *= -1.0;
    m_logW->fill(0);
    m_logDen2->fill(1000);

    for (int i=0;i<m_core->m_nTrajectory;i++) {
        for (int j=0;j<m_core->m_nSnapshot;j++) {

            energy = m_core->m_energyData->at(i,j);
            logSum =  constants::minLog;
            for (int k=0;k<m_core->m_nTrajectory;k++) {

            logSum = logAdd(logSum,std::log(m_core->m_energyData->getCol())
                            + m_logZ->at(k)
                            + m_core->m_betaTarget * energy
                            - m_core->m_beta->at(k) * energy);


        }
            m_logW->at(i,j) = logSum;
        }
    }


    std::cout << "LOG W..." << std::endl;
    std::cout << m_logW;
    std::cout << "SUM ROW LOG W..." << std::endl;
    std::cout << m_logW->sumRows();
    std::cout << "SUM COL LOG W..." << std::endl;
    std::cout << m_logW->sumCols();
    std::cout << "logDen..." << std::endl;
    std::cout << m_logDen;
    std::cout << "energy * beta..." << std::endl;
    *(m_core->m_energyData) *=  m_core->m_betaTarget;
    std::cout << *(m_core->m_energyData);
    std::cout << "ENERGY..." << std::endl;

//
}

int MBAR::mbar_scf()
{
//    SCF scf;
    double err = 0.0;
    for (int i=0;i<1;i++) {
//        scf.doSCF(m_res, m_logZ);
        err = update_mbar(m_logZ);
        for (int i=0;i<m_core->m_nTrajectory;i++) {
            std::cout << "logZ[" << i <<"]= " << m_logZ->at(i)
                      << "\tres[" << i <<"]= " << m_res->at(i) << std::endl;
        }
        if (m_core->m_dampWHAM > 0) {
            for (int i=0;i<m_core->m_nTrajectory;i++) {
                m_logZ->at(i) += m_core->m_dampWHAM*m_res->at(i);
            }
            shift2Zero(m_logZ, m_core->m_nTrajectory);
        }
        for (int i=0;i<m_core->m_nTrajectory;i++) {
            std::cout << "logZ[" << i <<"]= " << m_logZ->at(i)
                      << "\tres[" << i <<"]= " << m_res->at(i) << std::endl;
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

int MBAR::mbar_scf2()
{
    SCF scf(m_core);
    scf.doSCF(this);
    std::cout << m_logZ;
}

int MBAR::mbar_calcPMFHist()
{
    int bins = 5;
    std::cout << "MBAR, CALCULATING PMF... " << std::endl;
    Histogram2D histPMF =  Histogram2D(m_core->m_v1Data, m_core->m_v2Data, bins);
    Matrix2D<double> fi = Matrix2D<double>(bins*m_core->m_nBins);
    std::cout << "MBAR, CALCULATING PMF... " << std::endl;

    int indexHist;
    fi.fill(constants::minLog);
    int n = 0;
    for (int i=0;i<m_core->m_nTrajectory;i++) {
        for (int j=0;j<m_core->m_nSnapshot;j++) {
            indexHist = histPMF.m_histIndex->at(i,j);
            fi.at(indexHist) = logAdd(fi.at(indexHist), -m_logW->at(i,j));
        }
    }
    for(int a=0; a<bins;a++) {
        for(int b=0; b<bins;b++) {
            int c = a*bins+b;
            std::cout << c << "\t" << histPMF.m_histogram->at(a,b) << "\t" << fi.at(c) << std::endl;
        }
    }
    std::cout << fi;
    fi *= -1.0;
    fi.calcExtremum();
    fi -= fi.getMin();
    double minFi = fi.getMin();
    for(int a=0; a<bins;a++) {
        for(int b=0; b<bins;b++) {
            int c = a*bins+b;
            std::cout << c << "\t" << histPMF.m_histogram->at(a,b) << "\t" << fi.at(c) << std::endl;
        }
    }
    std::cout << fi;
}

inline double MBAR::logAdd(double a, double b)
{
    double c;
    /* ensure a >= b */
    if (a < b) {
        c = a; a = b; b = c;
    }
      return ((c = a - b) > constants::maxExpDiff) ? a : a + log(1.0 + std::exp(-c));
}

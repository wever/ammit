#include "histogram.h"
#include <iomanip>
#include <QtDebug>

Histogram::Histogram(Matrix2D<double> *m, int bins):
    m_histogram(nullptr),
    m_histTotal(nullptr),
    m_histEdges(nullptr),
    m_histCenters(nullptr),
    m_histAve(nullptr),
    m_histVariance(nullptr),
    m_histIndex(nullptr),

    m_nBins(bins),
    m_nRows(m->getRow())
{
    m->calcExtremum();
    m_minEdge = m->getMin();
    m_maxEdge = m->getMax();

    /*/ ///////////////////////////
    m_minEdge = -8194;
    m_maxEdge = -3438;
    m_nBins = 1188;
    */
    m_widthBin = (m_maxEdge - m_minEdge)/m_nBins;


    m_histogram = new Matrix2D<int>(m_nRows, m_nBins);
    m_histTotal = new Matrix2D<int>(m_nBins);
    m_histEdges = new Matrix2D<double>(m_nBins+1);
    m_histCenters = new Matrix2D<double>(m_nBins);
    m_histAve = new Matrix2D<double>(m_nRows);
    m_histVariance = new Matrix2D<double>(m_nRows);
//    histIndex.allocateMatrix(m->getCol(), m->getRow());

    calcHistEdges();
    calcHistCenters();
    calcHistogram(m);
    calcHistAverages();

    if (false) {
        for (int i = 0; i<m_nRows; ++i) {
            for (int j = 0; j<getNBins(); ++j) {
                std::cout << "HISTOGRAM:" << std::setw(7) << m_histogram->at(i,j)
                          << std::setw(10) << "EDGES:" << std::setw(15)
                          << m_histEdges->at(j) << std::setw(3) << " - "
                          << std::setw(10) << m_histEdges->at(j+1) << std::setw(10) << j << std::endl;
            }
            std::cout << std::endl << std::endl;
        }
        for (int j = 0; j<getNBins(); ++j) {
            std::cout << "HISTOGRAM TOTAL:" << std::setw(7) << m_histTotal->at(j)
                      << std::setw(10) << "EDGES:" << std::setw(15)
                      << m_histEdges->at(j) << std::setw(3) << " - "
                      << std::setw(10) << m_histEdges->at(j+1) << std::setw(10) << j << std::endl;
        }
        std::cout << std::endl << std::endl;
    }
    if (true) {
        for (int i = 0; i<m_nRows; ++i) {
            std::cout << "HISTOGRAM AVG.:" << std::setw(7) << i << std::setw(12) << m_histAve->at(i)
                      << std::setw(3) << "(" << std::sqrt(m_histVariance->at(i)) << ")" << std::endl;
        }
    }
}

Histogram::~Histogram()
{
    if (!(m_histAve == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Averages");
        delete m_histAve;
    }
    if (!(m_histVariance == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Variancies");
        delete m_histVariance;
    }
    if (!(m_histogram == nullptr))
    {
        qDebug() << QString("Deallocating Histogram");
        delete m_histogram;
    }
    if (!(m_histTotal== nullptr))
    {
        qDebug() << QString("Deallocating Total Histogram");
        delete m_histTotal;
    }
    if (!(m_histEdges == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Edges");
        delete m_histEdges;
    }
    if (!(m_histCenters == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Centers");
        delete m_histCenters;
    }
    if (!(m_histIndex == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Indices");
        delete m_histIndex;
    }
}

int Histogram::calcHistogram(Matrix2D<double> *m)
{
    qDebug() << "CREATING HISTOGRAM2...";
    int N = m->getRow();
    int M = m->getCol();

    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < M; ++col) {
            int n = (int)((m->element(row,col) - m_minEdge)/m_widthBin -0.00001);
//            std::cout << "bins: " << m_nBins << "\tn: " << n << "\tvalue: " << m->element(row,col) << std::endl;
            m_histogram->at(row,n) += 1;
            m_histTotal->at(n) += 1;
        }
    }
    if (m_histogram->sum() != m->getRow() * m->getCol()) {
        std::cout << "ERROR: POPULATION HISTOGRAM != POPULATION OF MATRIX M!!!" << std::endl;
        throw std::runtime_error("ERROR: POPULATION HISTOGRAM != POPULATION OF MATRIX M!!!");
        return 1;
    }
    return 0;
}

int Histogram::calcHistogram_slow(Matrix2D<double> *m)
{
    qDebug() << "CREATING HISTOGRAM...";
    int N = m->getRow();
    int M = m->getCol();

    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < M; ++col) {
            for (int n=m_nBins; n>0; --n) {
                if (m->element(row,col) >= m_histEdges->element(n-1)){
                    m_histogram->at(row,n-1) += 1;
                    m_histTotal->at(n-1) += 1;
                    break;
                }
            }
        }
    }
    if (m_histogram->sum() != m->getRow() * m->getCol()) {
        std::cout << "ERROR: POPULATION HISTOGRAM != POPULATION OF MATRIX M!!!" << std::endl;
        throw std::runtime_error("ERROR: POPULATION HISTOGRAM != POPULATION OF MATRIX M!!!");
        return 1;
    }
    return 0;
}

void Histogram::calcHistEdges()
{
    for (int i=0; i<=m_nBins; ++i) {
        m_histEdges->at(i) = m_minEdge + i*m_widthBin;
//        Debug() << "histogram edges: " << histEdges(i);
    }
}

void Histogram::calcHistCenters()
{
    for (int i=0; i<m_nBins; ++i) {
        m_histCenters->at(i) = (m_histEdges->at(i) + m_histEdges->at(i+1))*0.5;
    }
}

void Histogram::calcHistAverages()
{
    Matrix2D<int> sumRows = m_histogram->sumRows();
    for (int i=0; i<m_nRows; ++i) {
        for (int j=0; j<m_nBins; ++j) {
            m_histAve->at(i) += m_histCenters->at(j) * m_histogram->at(i,j);
            m_histVariance->at(i) += m_histCenters->at(j) * m_histCenters->at(j)
                    * m_histogram->at(i,j);
        }
        if (sumRows.at(i) > 0) {
            m_histAve->at(i) /= sumRows.at(i);

            m_histVariance->at(i) =  m_histVariance->at(i) - m_histAve->at(i) * m_histAve->at(i) * sumRows.at(i);
            if (sumRows.at(i) > 1) m_histVariance->at(i) /= (sumRows.at(i) - 1);
        }
    }

}

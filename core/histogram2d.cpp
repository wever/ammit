#include "histogram2d.h"
#include <iomanip>
#include <QtDebug>

Histogram2D::Histogram2D(Matrix2D<double> *m1, Matrix2D<double> *m2,int bins):
    m_histogram(nullptr),
    m_histEdges1(nullptr),
    m_histEdges2(nullptr),
    m_histCenters1(nullptr),
    m_histCenters2(nullptr),
    m_histIndex(nullptr),
    m_histIndex2(nullptr),
    m_nBins(bins),
    m_nRows1(m1->getRow()),
    m_nRows2(m2->getRow()),
    m_nCols1(m1->getCol()),
    m_nCols2(m2->getCol())
{
    assert((m_nRows1 == m_nRows2 && m_nCols1 == m_nCols2) && "For histogram2D matrix must be same size.");

    m1->calcExtremum();
    m_minEdge1 = m1->getMin();
    m_maxEdge1 = m1->getMax();

    m2->calcExtremum();
    m_minEdge2 = m2->getMin();
    m_maxEdge2 = m2->getMax();

    m_widthBin1 = (m_maxEdge1 - m_minEdge1)/m_nBins;
    m_widthBin2 = (m_maxEdge2 - m_minEdge2)/m_nBins;


    m_histogram = new Matrix2D<int>(m_nBins, m_nBins);
    m_histEdges1 = new Matrix2D<double>(m_nBins+1);
    m_histEdges2 = new Matrix2D<double>(m_nBins+1);
    m_histCenters1 = new Matrix2D<double>(m_nBins);
    m_histCenters2 = new Matrix2D<double>(m_nBins);
    m_histIndex = new Matrix2D<int>(m_nRows1, m_nCols2);
    m_histIndex2 = new Matrix2D<int>(m_nRows1, m_nCols2);

    calcHistEdges();
    calcHistCenters();
    calcHistogram(m1, m2);

    if (true) {
        for (int i = 0; i<m_nBins; ++i) {
            for (int j = 0; j<m_nBins; ++j) {
                std::cout << "HISTOGRAM:" << std::setw(7) << m_histogram->at(i,j)
                          << std::setw(10) << "EDGES:" << std::setw(15)
                          << m_histCenters1->at(i) << std::setw(3) << " - "
                          << std::setw(10) << m_histCenters1->at(j) << std::setw(10) << j << std::endl;
            }
            std::cout << std::endl << std::endl;
        }
        std::cout << m_histIndex;
        std::cout << m_histIndex2;
    }
}

Histogram2D::~Histogram2D()
{
    if (!(m_histogram == nullptr))
    {
        qDebug() << QString("Deallocating Histogram");
        delete m_histogram;
    }
    if (!(m_histEdges1 == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Edges");
        delete m_histEdges1;
    }
    if (!(m_histEdges2 == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Edges");
        delete m_histEdges2;
    }
    if (!(m_histCenters1 == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Centers");
        delete m_histCenters1;
    }
    if (!(m_histCenters2 == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Centers");
        delete m_histCenters2;
    }
    if (!(m_histIndex == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Indices");
        delete m_histIndex;
    }
    if (!(m_histIndex2 == nullptr))
    {
        qDebug() << QString("Deallocating Histogram Indices");
        delete m_histIndex2;
    }
}

int Histogram2D::calcHistogram(Matrix2D<double> *m1, Matrix2D<double> *m2)
{
    qDebug() << "CREATING HISTOGRAM2...";

    for (int row = 0; row<m_nRows1; ++row) {
        for (int col = 0; col < m_nCols1; ++col) {
                    int n2 = (int)((m2->element(row, col) - m_minEdge2)/m_widthBin2 -0.00001);
                    int n1 = (int)((m1->element(row, col) - m_minEdge1)/m_widthBin1 -0.00001);
                    m_histogram->at(n1,n2) += 1;
                    m_histIndex->at(row,col) = n1*m_nBins + n2;
                    m_histIndex2->at(row,col) = n2;
                }
    }
    if (m_histogram->sum() != m_nRows1 * m_nCols2) {
        std::cout << "ERROR: POPULATION HISTOGRAM != POPULATION OF MATRIX M!!!" << std::endl;
        throw std::runtime_error("ERROR: POPULATION HISTOGRAM != POPULATION OF MATRIX M!!!");
        return 1;
    }
    return 0;
}

void Histogram2D::calcHistEdges()
{
    for (int i=0; i<=m_nBins; ++i) {
        m_histEdges1->at(i) = m_minEdge1 + i*m_widthBin1;
        m_histEdges2->at(i) = m_minEdge2 + i*m_widthBin2;
    }
}

void Histogram2D::calcHistCenters()
{
    for (int i=0; i<m_nBins; ++i) {
        m_histCenters1->at(i) = (m_histEdges1->at(i) + m_histEdges1->at(i+1))*0.5;
        m_histCenters2->at(i) = (m_histEdges2->at(i) + m_histEdges2->at(i+1))*0.5;
    }
}

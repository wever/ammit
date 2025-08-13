#ifndef HISTOGRAM2D_H
#define HISTOGRAM2D_H

#include "matrix2d.h"

#include <QObject>

class Histogram2D : public QObject
{
    Q_OBJECT
public:
    Histogram2D(Matrix2D<double> *m1, Matrix2D<double> *m2, int bins=10);
    ~Histogram2D();

    int  calcHistogram(Matrix2D<double> *m1, Matrix2D<double> *m2);

    const int& getNBins() const {return m_nBins;}
    const double& getMinEdge1() const {return m_minEdge1;}
    const double& getMaxEdge1() const {return m_maxEdge1;}
    const double& widthBins1() const {return m_widthBin1;}

    const double& getMinEdge2() const {return m_minEdge2;}
    const double& getMaxEdge2() const {return m_maxEdge2;}
    const double& widthBins2() const {return m_widthBin2;}

    Matrix2D<int> *m_histogram;
    Matrix2D<double> *m_histEdges1;
    Matrix2D<double> *m_histEdges2;
    Matrix2D<double> *m_histCenters1;
    Matrix2D<double> *m_histCenters2;
    Matrix2D<int> *m_histIndex;
    Matrix2D<int> *m_histIndex2;

private:
    void calcHistEdges();
    void calcHistCenters();

    double m_minEdge1;
    double m_maxEdge1;
    double m_minEdge2;
    double m_maxEdge2;

    double m_widthBin1;
    double m_widthBin2;

    int m_nBins;
    int m_nRows1;
    int m_nRows2;
    int m_nCols1;
    int m_nCols2;
};

#endif // HISTOGRAM2D_H

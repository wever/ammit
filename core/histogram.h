#ifndef HISTOGRAM_H
#define HISTOGRAM_H

#include "matrix2d.h"

#include <QObject>

class Histogram : public QObject
{
    Q_OBJECT
public:
    Histogram(Matrix2D<double> *m, int bins=10);
    ~Histogram();

    int  calcHistogram(Matrix2D<double> *m);
    int  calcHistogram_slow(Matrix2D<double> *m);

    const int& getNBins() const {return m_nBins;}
    const double& getMinEdge() const {return m_minEdge;}
    const double& getMaxEdge() const {return m_maxEdge;}
    const double& widthBins() const {return m_widthBin;}


    Matrix2D<int> *m_histogram;
    Matrix2D<int> *m_histTotal;
    Matrix2D<double> *m_histEdges;
    Matrix2D<double> *m_histCenters;
    Matrix2D<double> *m_histAve;
    Matrix2D<double> *m_histVariance;
    Matrix2D<int> *m_histIndex;


private:
    void calcHistEdges();
    void calcHistCenters();
    void calcHistAverages();

    double m_minEdge;
    double m_maxEdge;

    double m_widthBin;

    int m_nBins;
    int m_nRows;
};

#endif // HISTOGRAM_H

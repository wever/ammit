#ifndef MATRIX2D_H
#define MATRIX2D_H

#include <stdlib.h>
#include <stdio.h>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits>
#include <assert.h>     /* assert */
#include<cmath>
#include <utility>
#include <algorithm>    // std::minmax
#include <numeric>      // std::accumulate

/*! \brief Class dealing with datas like 1D/2D matrix.
 *         Brief description continued.
 *
 * Class for managment matrix and some others functions.
 */
template <typename T>
class Matrix2D
{
public:
    //*! Default constructor.
    /*!
     *   Make a contiguous memory allocation for 2D system.
     */
    Matrix2D();
    explicit Matrix2D(int N, int M);
    explicit Matrix2D(int N);
    Matrix2D(Matrix2D<T> const &m);
    Matrix2D<T>& operator=(Matrix2D<T> const &m1);
    Matrix2D<T>* operator=(Matrix2D<T> const *m1);

//    Matrix2D(const Matrix2D &m);

    //! A destructor.
    /*!
     * A more elaborate description of the destructor.
    */
    ~Matrix2D<T>();

    void calcExtremum();

    const int& getRow() const {return nRows;}
    const int& getCol() const {return nCols;}

    const T& getMin() const {return min;}
    const T& getMax() const {return max;}

    void fill(T a);

    T &at(const int &row, const int &col) ;
    T &at(const int &col) ;

    const T &element(int row, int col) const;
    const T &element(int col) const;

    void setInf2Zero();

    void calcExp();

    Matrix2D<T> dot(Matrix2D<T> *m);

    Matrix2D<T> sumRows();
    Matrix2D<T> sumCols();

    T getMaxNumericValue();
    T getMinNumericValue();

    Matrix2D<T> maxRows();
    Matrix2D<T> maxCols();

    Matrix2D<T> minRows();
    Matrix2D<T> minCols();

    Matrix2D<T> getSumRows();
    Matrix2D<T> getSumCols();

    template<typename E>
    friend std::ostream& operator<< (std::ostream &ostr, const Matrix2D<E> &m);

    template<typename E>
    friend std::ostream& operator<< (std::ostream &ostr, const Matrix2D<E> *m);

    template<typename E>
    friend Matrix2D<E> operator+(const Matrix2D<E> &m1, const Matrix2D<T> &m2);

    template<typename E>
    friend void operator+=(Matrix2D<E> &m1, const E e);

    template<typename E>
    friend void operator-=(Matrix2D<E> &m1, const E e);
    template<typename E>
    friend void operator-=(Matrix2D<E> &m1, const Matrix2D<E> &m2);

    template<typename E>
    friend void operator*=(Matrix2D<E> &m1, const E e);
    template<typename E>
    friend void operator*=(Matrix2D<E> *m1, const E e);

    template<typename E>
    friend Matrix2D<E> operator*(Matrix2D<E> &m1, Matrix2D<E>& m2);
    template<typename E>
    friend Matrix2D<E> operator*(Matrix2D<E> &m1, const int e);
    template<typename E>
    friend Matrix2D<E> operator*(const int e, Matrix2D<E> &m1);
    template<typename E>
    friend Matrix2D<E> operator*(const double e, Matrix2D<E> &m1);
    template<typename E>
    friend Matrix2D<E> operator*(Matrix2D<E> &m1, const double e);

    template<typename E>
    friend Matrix2D<E> operator/(Matrix2D<E> &m1, Matrix2D<E>& m2);
    template<typename E>
    friend Matrix2D<E> operator/(Matrix2D<E> &m1, const int e);
    template<typename E>
    friend Matrix2D<E> operator/(const int e, Matrix2D<E> &m1);
    template<typename E>
    friend Matrix2D<E> operator/(const double e, Matrix2D<E> &m1);
    template<typename E>
    friend Matrix2D<E> operator/(Matrix2D<E> &m1, const double);

    template<typename E>
    friend Matrix2D<E> operator+(Matrix2D<E> &m1, Matrix2D<E>& m2);

    template<typename E>
    friend Matrix2D<E> operator-(Matrix2D<E> &m1, Matrix2D<E>& m2);

    T sum() const;

    void free();


private:     
    void setRow(const int &N) {nRows = N;}
    void setCol(const int &M) {nCols = M;}

    void allocateMatrix();

    int nRows;
    int nCols;

    T min;
    T max;
    T *matrix;

    const void *matrixAddress;
};

template <typename T>
Matrix2D<T>::Matrix2D():
    nRows(0),
    nCols(0),
    matrix(NULL)
{

}

template <typename T>
Matrix2D<T>::Matrix2D(int N, int M):
    nRows(N),
    nCols(M),
    matrix(NULL)
{
    allocateMatrix();

    //http://www.trevorsimonton.com/blog/2016/11/16/transfer-2d-array-memory-to-cuda.html
}

template <typename T>
Matrix2D<T>::Matrix2D(int M):
    nRows(1),
    nCols(M),
    matrix(NULL)
{
    allocateMatrix();

    //http://www.trevorsimonton.com/blog/2016/11/16/transfer-2d-array-memory-to-cuda.html
}

template <typename T>
Matrix2D<T>::Matrix2D(const Matrix2D<T> &m)
{
    this->nRows = m.nRows;
    this->nCols = m.nCols;

    if (!(this->matrix == NULL)) this->free();

    this->matrix = NULL;

    this->allocateMatrix();

    std::memcpy(this->matrix,m.matrix,nRows*nCols*sizeof(T));
}

template <typename T>
void Matrix2D<T>::allocateMatrix()
{
    if (!matrix && nRows > 0 && nCols > 0)
    {
    //     matrix = (T *)malloc(nRows * nCols * sizeof(T));
        matrix = (T *)std::calloc(nRows * nCols, sizeof(T));
    }
    else {
        std::cout << "Memory already allocated or zero sized!!!" << std::endl;
        throw std::bad_alloc();
    }

    if(matrix == NULL)
        {
            std::cout << "Memory cannot be allocated! Probably there are "
                         "no contiguous memory avaiable!!!" << std::endl;
            throw std::bad_alloc();
        }

    matrixAddress = static_cast<const void*>(matrix);
    std::cout << "Allocating matrix" << std::endl;

}

template <typename T>
void Matrix2D<T>::calcExtremum()
{
    if (matrix == NULL) {
        std::cout << "Cannot calculate extremum without allocate matrix!" << std::endl;
        throw std::bad_alloc();
    }
    else {
        std::pair<T*, T*> minmax = std::minmax_element(matrix, matrix+nRows*nCols);
        min = *(minmax.first);
        max = *(minmax.second);
    }
}

template <typename T>
Matrix2D<T>::~Matrix2D()
{
    if (!(matrix == NULL))
    {
        std::cout <<"Deallocating matrix" << std::endl;
        std::free(matrix);
        matrix = NULL;
    }
}

template <typename T>
void Matrix2D<T>::fill(T a)
{
    for (int row = 0; row < nRows; row++) {
        for (int col = 0; col < nCols; col++) {
            *(matrix + (row*nCols) + col) = a;
        }
    }
}

template <typename T>
T& Matrix2D<T>::at(const int &row, const int &col)
{
//    std::cout << col << nCols << row << nRows;
    assert((col < nCols && col>= 0 && nCols > 0) && "Wrong index for matrix.");
    assert((row < nRows && row>= 0 && nRows > 0) && "Wrong index for matrix.");
    return *(this->matrix + (row*nCols) + col);
}

template <typename T>
T& Matrix2D<T>::at(const int &col)
{
//    std::cout << col << "\t" << nCols << "\t" << nRows << std::endl;
    assert((col < nCols && nCols > 0 && col >= 0 && nRows==1) && "Wrong index for matrix.");
    return *(this->matrix + col);
}

template <typename T>
const T &Matrix2D<T>::element(int row, int col) const
{
    assert((col < nCols && col>= 0 && nCols > 0) && "Wrong index for matrix.");
    assert((row < nRows && row>= 0 && nRows > 0) && "Wrong index for matrix.");
    return *(this->matrix + (row*nCols) + col);
}

template <typename T>
const T &Matrix2D<T>::element(int col) const
{
    assert((col < nCols && nCols > 0 && col >= 0 && nRows==1) && "Wrong index for matrix.");
    return *(this->matrix + col);
}

template <typename T>
void Matrix2D<T>::setInf2Zero()
{
    T zero = 0;
    for (int row = 0; row < nRows; row++) {
        for (int col = 0; col < nCols; col++) {
            if(std::isinf(*(matrix + (row*nCols) + col))) {
                *(this->matrix + (row*nCols) + col) = zero;
            }
        }
    }
}

template<typename T>
void Matrix2D<T>::calcExp()
{
    int rows = this->getRow();
    int cols = this->getCol();
    int NM = rows*cols;

    for (int nm = 0; nm < NM; ++nm) {
        *(this->matrix + nm) = std::exp(*(this->matrix + nm));
    }
}

template<typename T>
Matrix2D<T> Matrix2D<T>::dot(Matrix2D<T> *m)
{
    int rows = this->getRow();
    int cols = this->getCol();
    Matrix2D<T> dotMatrix(rows, 1);
//    for (int row = 0; row < rows; row++) {
//        for (int col = 0; col < cols; col++) {
//            dotMatrix.at(row,0) += *(this->matrix + (row*cols) + col);
//        }
//    }
    return dotMatrix;
}

template<typename T>
Matrix2D<T> Matrix2D<T>::sumRows()
{
    int rows = this->getRow();
    int cols = this->getCol();
    Matrix2D<T> sumRowsMatrix(rows);
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            sumRowsMatrix.at(row) += *(this->matrix + (row*cols) + col);
        }
    }
    return sumRowsMatrix;
}

template<typename T>
Matrix2D<T> Matrix2D<T>::sumCols()
{
    int rows = this->getRow();
    int cols = this->getCol();
    Matrix2D<T> sumColsMatrix(cols);
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            sumColsMatrix.at(col) += *(this->matrix + (row*cols) + col);
        }
    }
    return sumColsMatrix;
}

template<typename T>
Matrix2D<T> Matrix2D<T>::maxRows()
{
    T maximum;
    int rows = this->getRow();
    int cols = this->getCol();
    Matrix2D<T> maxRowsMatrix(this->nRows);

    for (int row = 0; row < rows; row++) {
        maximum = *(this->matrix + (row*cols));
        for (int col = 1; col < cols; col++) {
            T num = *(this->matrix + (row*cols) + col);
            if( num > maximum) maximum = num;
        }
        maxRowsMatrix.at(row) = maximum;
    }
    return maxRowsMatrix;
}

template<typename T>
Matrix2D<T> Matrix2D<T>::minRows()
{
    T minimum;
    int rows = this->getRow();
    int cols = this->getCol();
    Matrix2D<T> minRowsMatrix(this->nRows);

    for (int row = 0; row < rows; row++) {
        minimum = *(this->matrix + (row*cols));
        for (int col = 1; col < cols; col++) {
            T num = *(this->matrix + (row*cols) + col);
            if( num < minimum) minimum= num;
        }
        minRowsMatrix.at(row) = minimum;
    }
    return minRowsMatrix;
}

template<typename T>
Matrix2D<T> Matrix2D<T>::maxCols()
{
    T maximum;
    int rows = this->getRow();
    int cols = this->getCol();
    Matrix2D<T> maxColsMatrix(this->nCols);

    for (int col = 0; col < cols; col++) {
        maximum = *(this->matrix + col);
        for (int row = 1; row < rows; row++) {
            T num = *(this->matrix + (row*cols) + col);
            if( num > maximum) maximum = num;
        }
        maxColsMatrix.at(col) = maximum;
    }
    return maxColsMatrix;
}

template<typename T>
Matrix2D<T> Matrix2D<T>::minCols()
{
    T minimum;
    int rows = this->getRow();
    int cols = this->getCol();
    Matrix2D<T> minColsMatrix(this->nCols);

    for (int col = 0; col < cols; col++) {
        minimum = *(this->matrix + col);
        for (int row = 1; row < rows; row++) {
            T num = *(this->matrix + (row*cols) + col);
            if( num < minimum) minimum = num;
        }
        minColsMatrix.at(col) = minimum;
    }
    return minColsMatrix;
}

template<typename T>
Matrix2D<T> Matrix2D<T>::getSumCols()
{
    int rows = this->getRow();
    int cols = this->getCol();
    int NM = rows*cols;
    Matrix2D<T> sumColsMatrix(this->nCols);

    for (int nm = 0, incr=0; nm < NM; ++incr, nm+=cols) {
        *(sumColsMatrix.matrix + incr ) = std::accumulate(matrix +nm, matrix+2*nm,0);
    }
    return sumColsMatrix;
}

template<typename T>
T Matrix2D<T>::getMaxNumericValue()
{
    return std::numeric_limits<T>::max();
}

template<typename T>
T Matrix2D<T>::getMinNumericValue()
{
    return std::numeric_limits<T>::min();
}

template <typename E>
std::ostream& operator<< (std::ostream &ostr, const Matrix2D<E> &m)
{
    int nCutRow = 7;
    int nCutCol = 7;
    ostr.precision(5);
    int rows = m.getRow();
    int cols = m.getCol();
    for(int row=0; row<rows;++row) {
        for(int col=0; col<cols;++col) {
            if (((col < nCutCol) && (row < nCutRow)) ||
                    ((col < nCutCol) && (row >= rows - nCutRow)) ||
                    ((col >= cols - nCutCol) && (row < nCutRow)) ||
                    (col >= cols - nCutCol) && (row >= rows - nCutRow)) {
                ostr << std::setw(12) << m.element(row,col);
            }
            else if (((col == nCutCol) && (row < nCutRow + 3)) || ((col == nCutCol) && (row >= rows - nCutRow))) {
                ostr <<  std::setw(12) << "...";
            }
            else if ((row >= nCutRow) && (row < nCutRow + 3) && ((col >= cols - nCutCol) || (col < nCutCol))) {
                ostr <<  std::setw(12) << ".";
            }
            else {
                continue;
            }
        }
        if ((row < nCutRow + 3) || (row >= rows - nCutRow)) {
            ostr << std::endl;
        }
    }
    ostr << std::endl;
    return ostr;
}
template <typename E>
std::ostream& operator<< (std::ostream &ostr, const Matrix2D<E> *m)
{
    int nCutRow = 7;
    int nCutCol = 7;
    ostr.precision(5);
    int rows = m->getRow();
    int cols = m->getCol();
    for(int row=0; row<rows;++row) {
        for(int col=0; col<cols;++col) {
            if (((col < nCutCol) && (row < nCutRow)) ||
                    ((col < nCutCol) && (row >= rows - nCutRow)) ||
                    ((col >= cols - nCutCol) && (row < nCutRow)) ||
                    (col >= cols - nCutCol) && (row >= rows - nCutRow)) {
                ostr << std::setw(12) << m->element(row,col);
            }
            else if (((col == nCutCol) && (row < nCutRow + 3)) || ((col == nCutCol) && (row >= rows - nCutRow))) {
                ostr <<  std::setw(12) << "...";
            }
            else if ((row >= nCutRow) && (row < nCutRow + 3) && ((col >= cols - nCutCol) || (col < nCutCol))) {
                ostr <<  std::setw(12) << ".";
            }
            else {
                continue;
            }
        }
        if ((row < nCutRow + 3) || (row >= rows - nCutRow)) {
            ostr << std::endl;
        }
    }
    ostr << std::endl;
    return ostr;
}

template <typename T>
Matrix2D<T>& Matrix2D<T>::operator=(Matrix2D const &m)
{
    this->nRows = m.nRows;
    this->nCols = m.nCols;

    if (!( this->matrix == NULL)) this->free();

    this->matrix = NULL;

    this->allocateMatrix();

    std::memcpy(this->matrix,m.matrix,nRows*nCols*sizeof(T));

    return *this;
}
 /*   if (this != &m1) {

        nRows = m1.getRow();
        nCols = m1.getCol();
        int NM = nRows*nCols;

        if (!(matrix==NULL)){
            this->free();
        }

        this->allocateMatrix();

        std::cout << "Assignment operator" << "\tN: " << nRows << "M: " << nCols;
        //        memcpy(this->matrix, m1.matrix, sizeof(int)*nRows*nCols);
        for (int nm = 0; nm < NM; ++nm) {
            *(this->matrix + nm) = *(m1.matrix + nm);
        }
    }

    return *this;
}
*/
template <typename T>
Matrix2D<T>* Matrix2D<T>::operator=(Matrix2D const *m)
{
    this->nRows = m->nRows;
    this->nCols = m->nCols;

    if (!( this->matrix == NULL)) this->free();

    this->matrix = NULL;

    this->allocateMatrix();

    std::memcpy(this->matrix,m->matrix,nRows*nCols*sizeof(T));

    return this;
}
/*
    if (this != &m1) {

        nRows = m1->getRow();
        nCols = m1->getCol();
        int NM = nRows*nCols;

        if (!(matrix==NULL)){
            this->free();
        }

        this->allocateMatrix();

        std::cout << "Assignment operator" << "\tN: " << nRows << "M: " << nCols;
        //        memcpy(this->matrix, m1.matrix, sizeof(int)*nRows*nCols);
        for (int nm = 0; nm < NM; ++nm) {
            *(this->matrix + nm) = *(m1->matrix + nm);
        }
    }

    return this;
}
*/
template<typename E>
Matrix2D<E> operator*(Matrix2D<E> &m1, Matrix2D<E> &m2)
{
    int rows1 = m1.getRow();
    int cols1 = m1.getCol();
    int rows2 = m2.getRow();
    int cols2 = m2.getCol();

    assert((cols1 == cols2 && rows1 == rows2 ) && "Wrong index for matrix.");
    int NM = rows1*cols2;

    Matrix2D<E> multiMatrix(rows1, cols2);
    for (int nm = 0; nm < NM; ++nm) {
         *(multiMatrix.matrix + nm) = *(m1.matrix + nm) * *(m2.matrix + nm);
    }
    return multiMatrix;
}

template<typename E>
Matrix2D<E> operator*(Matrix2D<E> &m1, const int e)
{
    int rows = m1.getRow();
    int cols = m1.getCol();
    int NM = rows*cols;

    Matrix2D<E> multiMatrix(rows, cols);
    for (int nm = 0; nm < NM; ++nm) {
        *(multiMatrix->matrix + nm) = *(m1->matrix + nm) * e;
    }
    return multiMatrix;
}

template<typename E>
Matrix2D<E> operator*(const int e, Matrix2D<E> &m1)
{
    return m1*e;
}

template<typename E>
Matrix2D<E> operator*(Matrix2D<E> &m1, const double e)
{
    int rows = m1.getRow();
    int cols = m1.getCol();
    int NM = rows*cols;

    Matrix2D<E> multiMatrix(rows, cols);
    for (int nm = 0; nm < NM; ++nm) {
        *(multiMatrix->matrix + nm) = *(m1->matrix + nm) * e;
    }
    return multiMatrix;
}

template<typename E>
Matrix2D<E> operator*(const double e, Matrix2D<E> &m1)
{
    return m1*e;
}

template<typename E>
Matrix2D<E> operator/(Matrix2D<E> &m1, Matrix2D<E> &m2)
{
    int rows1 = m1.getRow();
    int cols1 = m1.getCol();
    int rows2 = m2.getRow();
    int cols2 = m2.getCol();

    assert((cols1 == cols2 && rows1 == rows2 ) && "Wrong index for matrix.");

    Matrix2D<E> subtracMatrix(rows1, cols2);
    for (int nm = 0; nm < rows1*cols2; nm++) {
        *(subtracMatrix.matrix + nm) = *(m1.matrix + nm) /
                *(m2.matrix + nm);
    }
    return subtracMatrix;
}

template<typename E>
Matrix2D<E> operator/(Matrix2D<E> &m1, const int e)
{
    int rows = m1->getRow();
    int cols = m1->getCol();
    int NM = rows*cols;

    Matrix2D<E> subtracMatrix(rows, cols);
    for (int nm = 0; nm < NM; ++nm) {
        *(subtracMatrix.matrix + nm) = *(m1.matrix + nm) / e;
    }
    return subtracMatrix;
}

template<typename E>
Matrix2D<E> operator/(const int e, Matrix2D<E> &m1)
{
    return m1/e;
}

template<typename E>
Matrix2D<E> operator/(Matrix2D<E> &m1, const double e)
{
    int rows = m1.getRow();
    int cols = m1.getCol();
    int NM = rows*cols;

    Matrix2D<E> divMatrix(rows, cols);
    for (int nm = 0; nm < NM; ++nm) {
        *(divMatrix.matrix + nm) = *(m1.matrix + nm) / e;
    }
    return divMatrix;
}

template<typename E>
Matrix2D<E> operator/(const double e, Matrix2D<E> &m1)
{
    return m1/e;
}

template<typename E>
Matrix2D<E> operator+(Matrix2D<E> &m1, Matrix2D<E> &m2)
{
    int rows1 = m1.getRow();
    int cols1 = m1.getCol();
    int rows2 = m2.getRow();
    int cols2 = m2.getCol();

    assert(cols1 == cols2 && "Wrong index for matrix.");
    assert(rows1 == rows2 && "Wrong index for matrix.");

    int NM = rows1*cols2;

    Matrix2D<E> sumMatrix(rows1, cols2);
    for (int nm = 0; nm < NM; ++nm) {
        *(sumMatrix.matrix + nm) = *(m1.matrix + nm) +
                *(m2.matrix + nm);
    }
    return sumMatrix;
}

template<typename E>
Matrix2D<E> operator-(Matrix2D<E> &m1, Matrix2D<E> &m2)
{
    int rows1 = m1.getRow();
    int cols1 = m1.getCol();
    int rows2 = m2.getRow();
    int cols2 = m2.getCol();

    assert(cols1 == cols2 && "Wrong index for matrix.");
    assert(rows1 == rows2 && "Wrong index for matrix.");

    int NM = rows1*cols2;

    Matrix2D<E> subtracMatrix(rows1, cols2);
    for (int nm = 0; nm < NM; ++nm) {
        *(subtracMatrix.matrix + nm) = *(m1.matrix + nm) -
                *(m2.matrix + nm);
    }
    return subtracMatrix;
}

template <typename E>
void operator+=(Matrix2D<E> &m1, E e)
{
    int rows = m1.getRow();
    int cols = m1.getCol();
    int NM = rows*cols;

    for (int nm = 0; nm < NM; ++nm) {
        *(m1.matrix + nm) += e;
    }
}

template <typename E>
void operator*=(Matrix2D<E> &m1, E e)
{
    int rows = m1.getRow();
    int cols = m1.getCol();
    int NM = rows*cols;

    for (int nm = 0; nm < NM; ++nm) {
        *(m1.matrix + nm) *= e;
    }
}

template <typename E>
void operator*=(Matrix2D<E> *m1, E e)
{
    int rows = m1->getRow();
    int cols = m1->getCol();
    int NM = rows*cols;

    for (int nm = 0; nm < NM; ++nm) {
        *(m1->matrix + nm) *= e;
    }
}

template <typename E>
void operator-=(Matrix2D<E> &m1, const E e)
{
    int rows = m1.getRow();
    int cols = m1.getCol();
    int NM = rows*cols;

    for (int nm = 0; nm < NM; ++nm) {
        *(m1.matrix + nm) -= e;
    }
}

template <typename E>
void operator-=(Matrix2D<E> &m1, const Matrix2D<E> &m2)
{
    int rows1 = m1.getRow();
    int cols1 = m1.getCol();
    int rows2 = m2.getRow();
    int cols2 = m2.getCol();

    assert(cols1 == cols2 && "Wrong index for matrix.");
    assert(rows1 == rows2 && "Wrong index for matrix.");

    int NM = rows1*cols2;

    for (int nm = 0; nm < NM; ++nm) {
        *(m1.matrix + nm) -= *(m2.matrix + nm);
    }
}

template <typename T>
void Matrix2D<T>::free()
{
    if (!(matrix == NULL))
    {
        std::cout << "Deallocating matrix" << std::endl;
        std::free(matrix);
        matrix = NULL;
    }
}

template <typename T>
T Matrix2D<T>::sum() const
{
    T sum = 0;
    int NM = nRows*nCols;

    for (int nm = 0; nm < NM; ++nm) {
        sum += *(this->matrix + nm);
    }
    return sum;
}

#endif // MATRIX2D_H

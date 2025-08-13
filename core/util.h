#ifndef UTIL_H
#define UTIL_H

#include<algorithm>
#include<vector>
#include<numeric>

#include "matrix2d.h"

template <typename T>
std::vector<size_t> sort_indexes(const std::vector<T> &v)
{

  // initialize original index locations
  std::vector<size_t> idx(v.size());
  std::iota(idx.begin(), idx.end(), 0);

  // sort indexes based on comparing values in v
  std::sort(idx.begin(), idx.end(),
       [&v](size_t i1, size_t i2) {return v[i1] < v[i2];});

  return idx;
}
template <typename T>
std::vector<T> sorted_array(const std::vector<T> &v, const std::vector<size_t>& i)
{
    std::vector<T> out;
    out.reserve(v.size());
    for (auto j: i) {
        out.emplace_back(v[j]);
    }
}

template <typename E>
E dot(Matrix2D<E> &m1, Matrix2D<E> &m2)
{
    int rows1 = m1.getRow();
    int cols1 = m1.getCol();
    int rows2 = m2.getRow();
    int cols2 = m2.getCol();

    assert(cols1 == cols2 && "Matrices must be same dimension.");
    assert(rows1 == rows2 && "Matrices must be same dimension.");

    E sumDot = 0;

    for (int col = 0; col < cols1; col++) {
        sumDot += *(m1.matrix + col) * *(m2.matrix + col);
    }

    return sumDot;
}

template <typename E>
E dot(Matrix2D<E> const  *m1,Matrix2D<E> const  *m2)
{
    int rows1 = m1->getRow();
    int cols1 = m1->getCol();
    int rows2 = m2->getRow();
    int cols2 = m2->getCol();
    E a = m1->matrix;

    assert(cols1 == cols2 && "Matrices must be same dimension.");
    assert(rows1 == rows2 && "Matrices must be same dimension.");

    E sumDot = 0;

    for (int col = 0; col < cols1; col++) {
        sumDot += *(m1->matrix + col) * *(m2->matrix + col);
    }

    return sumDot;
}

template <typename E>
E dotCol(Matrix2D<E> *m1, int idxCol1,
           Matrix2D<E> *m2, int idxCol2)
{
    int rows1 = m1->getRow();
    int rows2 = m2->getRow();

    assert(rows1 == rows2 && "Matrices must be same dimension.");

    E sumDot = 0;

    for (int row = 0; row < rows1; row++) {
        sumDot += m1->at(row,idxCol1) * m2->at(row,idxCol2);
    }

    return sumDot;
}

template <typename E>
E dotRow(Matrix2D<E> *m1, int idxRow1,
           Matrix2D<E> *m2, int idxRow2,
              bool normalize=false)
{
    int cols1 = m1->getCol();
    int cols2 = m2->getCol();

    assert(cols1==cols2 && "Matrices must be same dimension.");

    E sumDot = 0;

    for (int col = 0; col < cols1; col++) {
        sumDot += m1->at(idxRow1,col) * m2->at(idxRow2,col);
    }

    if (normalize) sumDot /= cols1;

    return sumDot;
}

template <typename E>
E dotRow(Matrix2D<E> *m1, int idxRow1,
           Matrix2D<E> &m2, int idxRow2,
              bool normalize=false)
{
    std::cout << "row1: " << m1->getRow() << "\t" << "row2: " << m2.getRow() << "\t"
              <<"col1: " << m1->getCol() << "\t" << "col2: " << m2.getCol() << std::endl;

    int cols1 = m1->getCol();
    int cols2 = m2.getCol();
    assert(cols1==cols2 && "Matrices must be same dimension.");

    E sumDot = 0;

    for (int col = 0; col < cols1; col++) {
        sumDot += m1->at(idxRow1,col) * m2.at(idxRow2,col);
    }

    if (normalize) sumDot /= cols1;

    return sumDot;
}

template <typename E>
double dotRow(Matrix2D<E> &m1, int idxRow1,
           Matrix2D<E> *m2, int idxRow2,
              bool normalize=false)
{
//    std::cout << "dot: pointer in second\t" << idxRow1 << "\t" << idxRow2 << std::endl;

    return dotRow(m2, idxRow2, m1, idxRow1,normalize);
}

template <typename E>
double dotRow(Matrix2D<E> &m1, int idxRow1,
           Matrix2D<E> &m2, int idxRow2,
              bool normalize=false)
{
    int cols1 = m1.getCol();
    int cols2 = m2.getCol();

    assert(cols1==cols2 && "Matrices must be same dimension.");

    E sumDot = 0;

    for (int col = 0; col < cols1; col++) {
        sumDot += m1.at(idxRow1,col) * m2.at(idxRow2,col);
    }

    if (normalize) sumDot /= cols1;

    return sumDot;
}

/** @brief Contains linear equations solvers */
template <typename E>
bool luDecomposition(Matrix2D<E> *m, Matrix2D<E> &permMatrix, int nb)
{
/*
        Solve Ax = b using Gaussian elimination and LU decomposition.
        A = LU   decompose A into lower and upper triangular matrices
        L(Ux) = b  substitute into original equation for A
        Let c = Ux and solve:
        Lc = b --> c = (L^-1)b  solve for c using "forward" substitution
        Ux = c --> x = (U^-1)c  solve for x using "backward" substitution
        then, LUx = b = Lc

        1º) Factor (from A find L and U)
        2º) Solve (from L and U and b find x)

        We go from b to с byforward elimination (that uses L) and we go from с to x by back-substitution (thatuses U).

        Lc = b
        Ux = c
        REF:
        [1] G. Strang, Linear Algebra and Its Applications, 2nd Ed., Orlando, FL, Academic Press, Inc., 1980
*/

    int rows = m->getRow();
    int cols = m->getCol();

    double det = 1.0;;

    int N = rows;

    assert(rows==cols && "For LU decomposition, matrix must be squared!!!");


    for(int i=0; i< N;++i) {
        permMatrix.at(i) = i;
    }

    for (int i = 1 ; i <= N - 1; i++) {
    // Find pivot element.
        for (int j = i + 1 ; j <= N; j++) {
            if (std::fabs(m->at(permMatrix.at(j-1),i-1)) > std::fabs(m->at(permMatrix.at(i-1),i-1)))  {
                // Switch the index for the p-1 pivot row if necessary.
                int t = permMatrix.at(i-1);
                permMatrix.at(i-1) = permMatrix.at(j-1);
                permMatrix.at(j-1) = t;
                det = -det;
            }
        }

        if (m->at(permMatrix.at(i-1),i-1) == 0) {
        // The matrix is singular.
        return false;
        }
        // Multiply the diagonal elements.
        det = det * m->at(permMatrix.at(i-1),i-1);
        // Form multiplier.
        for (int j = i + 1 ; j <= N; j++) {
            m->at(permMatrix.at(j-1),i-1) /= m->at(permMatrix.at(i-1),i-1);
            // Eliminate [p-1].
            for (int k = i + 1 ; k <= N; k++)
                m->at(permMatrix.at(j-1),k-1) -= m->at(permMatrix.at(j-1),i-1) * m->at(permMatrix.at(i-1),k-1);
        }
    }
    det = det * m->at(permMatrix.at(N-1),N-1);

    std::cout << m;
    std::cout << permMatrix;
    return det != 0.0;
}

/** @brief Contains linear equations solvers */
template <typename E>
int solveLinearEq(Matrix2D<E> *A, Matrix2D<E> *B, bool normalize=false, double etol=1e-16)
{
/*
        Solve Ax = b using Gaussian elimination and LU decomposition.
        A = LU   decompose A into lower and upper triangular matrices
        L(Ux) = b  substitute into original equation for A
        Let c = Ux and solve:
        Lc = b --> c = (L^-1)b  solve for c using "forward" substitution
        Ux = c --> x = (U^-1)c  solve for x using "backward" substitution
        then, LUx = b = Lc

        1º) Factor (from A find L and U)
        2º) Solve (from L and U and b find x)

        We go from b to с byforward elimination (that uses L) and we go from с to x by back-substitution (thatuses U).

        Lc = b
        Ux = c
        REF:
        [1] G. Strang, Linear Algebra and Its Applications, 2nd Ed., Orlando, FL, Academic Press, Inc., 1980
*/


    int rows = A->getRow();
    int cols = B->getCol();

     assert(rows==cols && "For linear equation solvers, matrix A and B must be same size!!!");

     int N = rows;

    // Normalizing functions (rows) -> avoid big numbers
     if (normalize) {
         E max;
         E tempMax;
         for (int i=0;i<N;i++) {
             max = 0.0;
             for (int j=0;j<N;j++) {
                 tempMax = std::abs(A->at(i,j));
                 if (tempMax > max) max = tempMax;
             }

            if (max < etol) return 1;

            tempMax = 1.0/max;
            for (int j=0;j<N;j++) {
                A->at(i,j) *= tempMax;
            }
            B->at(i) *= tempMax;
         }
     }

     Matrix2D<E> permMatrix = Matrix2D<E>(N);

     luDecomposition(A, permMatrix, 3);

    // forward substitution to solve for Ly = B
    // L with diagonal = 1.0
    Matrix2D<E> y = Matrix2D<E>(N);
    std::cout << "FOWARD SUBSTITUTION..." << std::endl;
    for (int i=0;i<N;i++) {
        y.at(i) = B->at(permMatrix.at(i));
        for (int j=0;j<i;j++) {
            y.at(i) -= y.at(j)*A->at(permMatrix.at(i),j);
        }
    }

    std::cout << "Backward..." << std::endl;
    Matrix2D<E> x = Matrix2D<E>(N);
   // backward substitution to solve for y = Ux
    for (int i=N-1;i>=0;i--) {
        x.at(i) = y.at(i);
        for (int j=i+1;j<N;j++) {
            x.at(i) -= x.at(j)*A->at(permMatrix.at(i),j);
        }
         x.at(i) /= A->at(permMatrix.at(i),i);
    }

    *(B) = x;

    return 0;
}





////////////////////////////
/** @brief Contains linear equations solvers */
template <typename E>
bool luDecomposition(Matrix2D<E> &m, Matrix2D<E> &permMatrix, int nb)
{
/*
        Solve Ax = b using Gaussian elimination and LU decomposition.
        A = LU   decompose A into lower and upper triangular matrices
        L(Ux) = b  substitute into original equation for A
        Let c = Ux and solve:
        Lc = b --> c = (L^-1)b  solve for c using "forward" substitution
        Ux = c --> x = (U^-1)c  solve for x using "backward" substitution
        then, LUx = b = Lc

        1º) Factor (from A find L and U)
        2º) Solve (from L and U and b find x)

        We go from b to с byforward elimination (that uses L) and we go from с to x by back-substitution (thatuses U).

        Lc = b
        Ux = c
        REF:
        [1] G. Strang, Linear Algebra and Its Applications, 2nd Ed., Orlando, FL, Academic Press, Inc., 1980
*/

    int rows = m.getRow();
    int cols = m.getCol();

    double det = 1.0;;

    int N = rows;

    assert(rows==cols && "For LU decomposition, matrix must be squared!!!");


    for(int i=0; i< N;++i) {
        permMatrix.at(i) = i;
    }

    for (int i = 1 ; i <= N - 1; i++) {
    // Find pivot element.
        for (int j = i + 1 ; j <= N; j++) {
            if (std::fabs(m.at(permMatrix.at(j-1),i-1)) > std::fabs(m.at(permMatrix.at(i-1),i-1)))  {
                // Switch the index for the p-1 pivot row if necessary.
                int t = permMatrix.at(i-1);
                permMatrix.at(i-1) = permMatrix.at(j-1);
                permMatrix.at(j-1) = t;
                det = -det;
            }
        }

        if (m.at(permMatrix.at(i-1),i-1) == 0) {
        // The matrix is singular.
        return false;
        }
        // Multiply the diagonal elements.
        det = det * m.at(permMatrix.at(i-1),i-1);
        // Form multiplier.
        for (int j = i + 1 ; j <= N; j++) {
            m.at(permMatrix.at(j-1),i-1) /= m.at(permMatrix.at(i-1),i-1);
            // Eliminate [p-1].
            for (int k = i + 1 ; k <= N; k++)
                m.at(permMatrix.at(j-1),k-1) -= m.at(permMatrix.at(j-1),i-1) * m.at(permMatrix.at(i-1),k-1);
        }
    }
    det = det * m.at(permMatrix.at(N-1),N-1);

    std::cout << m;
    std::cout << permMatrix;
    return det != 0.0;
}

/** @brief Contains linear equations solvers */
template <typename E>
int solveLinearEq(Matrix2D<E> &A, Matrix2D<E> &B, bool normalize=false, double etol=1e-16)
{
/*
        Solve Ax = b using Gaussian elimination and LU decomposition.
        A = LU   decompose A into lower and upper triangular matrices
        L(Ux) = b  substitute into original equation for A
        Let c = Ux and solve:
        Lc = b --> c = (L^-1)b  solve for c using "forward" substitution
        Ux = c --> x = (U^-1)c  solve for x using "backward" substitution
        then, LUx = b = Lc

        1º) Factor (from A find L and U)
        2º) Solve (from L and U and b find x)

        We go from b to с byforward elimination (that uses L) and we go from с to x by back-substitution (thatuses U).

        Lc = b
        Ux = c
        REF:
        [1] G. Strang, Linear Algebra and Its Applications, 2nd Ed., Orlando, FL, Academic Press, Inc., 1980
*/


    int rows = A.getRow();
    int cols = B.getCol();

     assert(rows==cols && "For linear equation solvers, matrix A and B must be same size!!!");

     int N = rows;

    // Normalizing functions (rows) -> avoid big numbers
     if (normalize) {
         E max;
         E tempMax;
         for (int i=0;i<N;i++) {
             max = 0.0;
             for (int j=0;j<N;j++) {
                 tempMax = std::abs(A.at(i,j));
                 if (tempMax > max) max = tempMax;
             }

            if (max < etol) return 1;

            tempMax = 1.0/max;
            for (int j=0;j<N;j++) {
                A.at(i,j) *= tempMax;
            }
            B.at(i) *= tempMax;
         }
     }

     Matrix2D<E> permMatrix = Matrix2D<E>(N);

     luDecomposition(A, permMatrix, 3);

    // forward substitution to solve for Ly = B
    // L with diagonal = 1.0
    Matrix2D<E> y = Matrix2D<E>(N);
    std::cout << "FOWARD SUBSTITUTION..." << std::endl;
    for (int i=0;i<N;i++) {
        y.at(i) = B.at(permMatrix.at(i));
        for (int j=0;j<i;j++) {
            y.at(i) -= y.at(j)*A.at(permMatrix.at(i),j);
        }
    }

    std::cout << "Backward..." << std::endl;
    Matrix2D<E> x = Matrix2D<E>(N);
   // backward substitution to solve for y = Ux
    for (int i=N-1;i>=0;i--) {
        x.at(i) = y.at(i);
        for (int j=i+1;j<N;j++) {
            x.at(i) -= x.at(j)*A.at(permMatrix.at(i),j);
        }
         x.at(i) /= A.at(permMatrix.at(i),i);
    }

    B = x;

    return 0;
}


#endif // UTIL_H

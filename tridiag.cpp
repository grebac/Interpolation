#include <iostream>

#include "tridiag.h"

using namespace std;
// résoud n'importe quel système tridiag
bool tridiag(const double a[], const double b[], const double c[], double x[], const double r[], int N)
{
    int j;
    bool sing;
    double beta;
    double *gamma = new double[N];

    beta = b[0];
    sing = (beta == 0.);    //0.=> double

    if (!sing)  // si la matrice n'est pas singulière
        x[0] = r[0] / beta;

    for (j = 1; ((j < N) && (!sing)); j++) // g[0] = 0 && G[N-1] = 0. But we MUST pass and array with g[0] and G[N-1]
    {
        gamma[j] = c[j - 1] / beta;
        beta = b[j] - a[j] * gamma[j];
        sing = (beta == 0.);
        if (!sing)
        {
            x[j] = (r[j] - a[j] * x[j - 1]) / beta;
        }
    }

    if (!sing)
        for (j = N - 2; j >= 0; j--)
        {
            x[j] = x[j] - gamma[j + 1] * x[j + 1];
        }
    delete[] gamma;

    return sing;
}

/**
 * @brief Calculate G values based on S T U and V
 * @param S: Under-diagonal values.
 * @param T: Diagonal values.
 * @param U: Upper-diagonal values.
 * @param Output G: Second dirivative values.
 * @param V: ..
 * @param Total element count.
 */
bool tridiag(const std::vector<double>& a, const std::vector<double>& b, const std::vector<double>& c, std::vector<double>& x, const std::vector<double> &r, int N)
// c'est une autre option: utiliser des vecteurs
// l'une ou l'autre fonction est choisie en fonction du type des arguments
// c'est pour ça que les deux fonctions ont le même nom !
// celle-ci va appeler l'autre
{
    return tridiag(a.data(),b.data(),c.data(),x.data(),r.data(),N);
}

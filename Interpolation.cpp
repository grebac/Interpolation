#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>

#include "interpolation.h"
#include "tridiag.h"

using namespace std;

/**
 * @brief Efficiently identifies, for a given X, the closest observed X value. Used in the CubicSpline Algorithm.
 * @param Input X array. Observed x values.
 * @param X count.
 * @param X value to process.
 */
int locate(const vector<double> &xa, int N, double x)
{
    int i=0;    // i peut aller de 0 à N-1 en comptant le décallage produit par le vecteur
    int imin=0;
    int imax=0;
    int imid=0; // important de laisser un entier et pas un double (*)
    /*
    METHODE DE LA BISSECTION
    ¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨¨                                                */
    // deux cas particuliers d'extrapolation
    if(x<xa.at(0))  // x est avant la première valeur de x connue
    {
        return -1;  // plus efficace de mettre return que i=-1 car là, on sort direct de la fct sans évaluer les conditions suivantes
    }

    else if (x>=xa.at(N-1))    // x est après la dernière valeur de x connue
    {
        return N-1;
    }

    else
    {
        imin=0; // indice minimal du vecteur
        imax=N-1;   // indice maximal du vecteur

        do
        {
            imid=(imax+imin)/2; // diviser l'intervalle en deux parties pas forcément égales (*)
            // ((*):si imax+imin est impair, la moitié n'est pas un entier, mais comme on a définit imid en int, imid=entier le plus proche ou juste en-dessous (?))
            if(x<xa.at(imid))  // si x est dans le premier sous-intervalle...
            {
                imax=imid;  //... on garde le sous-intervalle "de gauche"
            }
            else    // sinon, c'est que x est dans le deuxième sous-intervalle
            {
                imin=imid;  //... on garde le sous-intervalle "de droite"
            }
        }
        while(imax-imin>1);  // jusqu'à-ce qu'on arrive à un intervaller de taille 1

        i=imin; // imin et pas imax car on prend la première valeur de l'intervalle

    }

    return i;   // indice du premier élément de l'intervalle dans lequel se trouve x
}


/**
 * @brief Calculate the *g* values. These values represent the overall shape of the function that passes through. We decide to create a spline cubic function, *g* values are the second degree derivative for each point.
 * @param Input X values. Given X value that were actually observed.
 * @param Input Y values.
 * @param Output g values.
 * @param Input coordinate counts.
 */
void compute_gj(const vector<double> &xa, const vector<double> &ya, vector<double> &g, int N)
{
    // Based on theory, we must calculate from g[1] to g[N-2]. {0, g[1], g[2], .., g[N-2], 0}
    // M is the number of *g* values we calculate based on s,t,u and v
    int M = N - 2;

    // Representation is odd with indexes here
    //  MATHEMATICAL S [s0, s1, s2, ..,     sN-1]   -> Formulas are based on this representation 
    //  C++          S     [s0, s1, ..,     sN-1]   -> C++ requires this representation
    vector <double> s(M,0);
    vector <double> t(M,0);
    vector <double> u(M,0);
    vector <double> v(M,0);
    vector <double> g_temp(M, 0);

    // i represents the index of the C++ array
    for(int i=0;i<M;i++)
    {
        // j represents the mathematical index (allows to follow the formula)
        int j = i + 1;

        s.at(i)=(xa.at(j)-xa.at(j-1))/6;
        t.at(i)=(xa.at(j+1)-xa.at(j-1))/3;
        u.at(i)=(xa.at(j+1)-xa.at(j))/6;
        v.at(i)=((ya.at(j+1)-ya.at(j))/(xa.at(j+1)-xa.at(j)))-((ya.at(j)-ya.at(j-1))/(xa.at(j)-xa.at(j-1)));    
    }

    // Tridiag receives the compact matrice (it does not want to recieve g[0] and g[N-1] because they already equal 0. It would be a waste).
    tridiag(s,t,u,g_temp,v,M);

    // Fill g with values
    for (int i = 0; i < M; i++) {
        g.at(i+1) = g_temp.at(i);
        cout << g.at(i + 1) << endl;
    }
}

/*
FONCTION 3: calculer la valeur de la fonction en x
**************************************************                                                                                                       */
double cubicspline(const vector<double> &xa, const vector<double> &ya, const vector<double> &g, int N, double x)
{
    int j=locate(xa,N,x);

    // Security for edge cases
    if (j < 0) return ya[0];
    if (j >= N - 1) return ya[N - 1];

    
    double A=(xa.at(j+1)-x)/(xa.at(j+1)-xa.at(j));
    double B=1-A;
    double C=((pow(A,3)-A)*pow(xa.at(j+1)-xa.at(j),2)/6);
    double D=((pow(B,3)-B)*pow(xa.at(j+1)-xa.at(j),2)/6);

    double f=A*ya.at(j)+B*ya.at(j+1)+C*g.at(j)+D*g.at(j+1);

    return f;
}







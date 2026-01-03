#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <cstdlib>

#include "interpolation.h"
#include "tridiag.h"
#include "Matrixlib.h"

#define XToFind 100

using namespace std;

void FillPointsFromFile(vector<double>&, int, string);
void SplitXY(vector<double>&, vector<double>&, vector<double>&, int);
void ArrayXToFind(vector<double>&, vector<double>&, int);
void SaveCSV(const vector<double>&, const vector<double>&, string);

int main()
{
    int M=0;
    int N=11;

    vector<double> P(2*N,0);    // coordonnées des points => 11 points dans l'exercice
                                // doit-on faire de manière générale ?
    vector<double> xa(N,0);      // liste des abcisses
    vector<double> ya(N,0);      // liste des ordonnées

    vector<double> Rx(XToFind);   // pour écrire les x où on cherche les y=f(x) dans l'exercice
    vector<double> Ry(XToFind);

    vector<double> g(N);
    double t=0;
    double x0=0;


    // Read data
    FillPointsFromFile(P, N, "data2.txt");

    // Split X and Y data
    SplitXY(P, xa, ya, N);
    
    // Create list of Abcises to calculate
    ArrayXToFind(Rx, xa, XToFind);

    // Find GJ once
    compute_gj(xa,ya,g,N);

    // Process every *Rx* value
    for (int i = 0; i < XToFind; i++) {
        Ry.at(i) = cubicspline(xa, ya, g, N, Rx.at(i));
    }

    // Console Display
    for (int i = 0; i < XToFind; i++) {
        cout << "Rx(" << i << "): " << Rx.at(i) << " | Yx: " << Ry.at(i) << endl;
    }

    // File output
    SaveCSV(xa, ya, "input.csv");
    SaveCSV(Rx, Ry, "output.csv");

    return 0;
}

/**
 * @brief Reads a specificly formated file for coordinates. Data come in tulpes -> (data[0] = x0; data[1] = y0; data[2] = x1;..)
 * @param Array to fill.
 * @param Number of Tulpes.
 */
void FillPointsFromFile(vector<double>& P, int N, string filename) {
    ifstream points(filename);

    if (!points.is_open())
    {
        cout << "Erreur: impossible d'ouvrir le fichier " << endl;
        throw new exception("Couldn't open file");
    }

    while (points.good())
    {
        for (int i = 0; i < 2 * N; i++)
        {
            points >> P.at(i);
        }

    }

    points.close();
}

/**
 * @brief Splits raw data into X and Y vectors. Data come in tulpes -> (data[0] = x0; data[1] = y0; data[2] = x1;..)
 * @param Raw data array.
 * @param X array.
 * @param Y array.
 * @param N How many tulpes there are.
 */
void SplitXY(vector<double>& data, vector<double>& x, vector<double>& y, int N) {
    for (int f = 0; f < N; f++)
    {
        x.at(f) = data.at(2 * f);
        y.at(f) = data.at(2 * f + 1);
    }
}

/**
 * @brief Creates the array of X values to find based on a given X array. Split *NbX* X values between X0 and Xn.
 * @param Output array with *NbX* values.
 * @param Input array.
 * @param Count of intput X.
 */
void ArrayXToFind(vector<double> &Rx, vector<double> &x, int NbX) {
    double xFirst = x.at(0);
    double xLast = x.at(x.size() - 1);
    double h = (xLast - xFirst) / NbX;

    for (int i = 0; i < NbX; i++) {
        Rx.at(i) = xFirst + (h * i);
    }
}

/**
 * @brief Outputs results to a csv file. You can plot points in excel.
 */
void SaveCSV(const vector<double>& x, const vector<double>& y,string filename) {
    ofstream csv(filename);
    csv << "X,Y\n";
    for (int i = 0; i < x.size(); i++) {
        csv << to_string(x[i]) << "," << to_string(y[i]) << "\n";
    }
    csv.close();
}
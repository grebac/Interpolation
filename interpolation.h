#ifndef INTERPOLATION_H_INCLUDED
#define INTERPOLATION_H_INCLUDED

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

int locate(const vector<double> &xa, int N, double x);

void compute_gj(const vector<double> &xa, const vector<double> &ya, vector<double> &g, int N);

double cubicspline(const vector<double> &xa, const vector<double> &ya, const vector<double> &g, int N, double x);









#endif // INTERPOLATION_H_INCLUDED

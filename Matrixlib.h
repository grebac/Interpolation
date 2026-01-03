#ifndef MATRIXLIB_H_INCLUDED
#define MATRIXLIB_H_INCLUDED

#include <vector>
#include <string>

using namespace std;
//1
void show_mat(const vector <double> &A, int M, int N);

//2
bool read_mat(string path, vector <double> &A, int &M, int &N);

//3
bool write_mat(string path, const vector <double> &A, int M, int N);

//4
bool chek_mat(const vector<double> &A,const vector <double> &B, double eps);

//5
void scalr_mult_inplace(vector <double> &A, double x);

//6
vector <double> scalr_mult(const vector <double> &A, double x);

//7
vector<double> sum (const vector <double> &A,const vector <double> &B);

//8
vector <double> subs(const vector<double>&A,const vector<double>&B);

//9
double trace(const vector <double>&A, int N);

//10
void transpose_inplace(vector <double> &A, int N);

//11
vector <double> transpose(const vector <double> &A, int N);

//12
vector <double> transpose(const vector <double> &A, int M, int N);

//13
vector <double> prod_mat(const vector <double> &A, const vector <double> &B, int M, int P, int N);

//14
vector <double> submat(const vector <double> &A, int N, int i, int j);

//15
double det(const vector <double> &A, int N);

//16
vector <double> comatrix(const vector <double> &A, int N);

//17
bool inverse(const vector <double> &A, vector <double> &Ainv, int N);

#endif // MATRIXLIB_H_INCLUDED

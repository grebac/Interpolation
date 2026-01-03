#include <vector>

bool tridiag(const double a[], const double b[], const double c[], double x[], const double r[], int N);
bool tridiag(const std::vector<double>& a, const std::vector<double>& b, const std::vector<double>& c, std::vector<double>& x, const std::vector<double> &r, int N);
// FORME GENERALE !! Il faut avoir tronqué les vecteurs avant de les mettre dans la fct tridaig
/*
Solves the tridiagonal linear system

	( b1 c1 0 ............................ 0 ) ( x1     )   ( r1     )
	( a2 b2 c2 0  ........................ 0 ) ( x2     )   ( r2     )
	( 0  a3 b3 c3 0 ...................... 0 ) ( x3     )   ( r3     )
	( .     .   .   .						 ) ( .      )   ( .      )
	( .       .     .     .					 ) ( .      ) = ( .      )
	( .         .      .      .				 ) ( .      )   ( .      )
	( 0 ...... 0 a(N-2) b(N-2) c(N-2)      0 ) ( x(N-2) )   ( r(N-2) )
	( 0 ............. 0 a(N-1) b(N-1) c(N-1) ) ( x(N-1) )   ( r(N-1) )
	( 0 .................... 0     aN     bN ) ( xN     )   ( rN     )

a, b, c, x and r are each a unidimensional table or vector (with dimension N)
b[0] represents b1, ... b[N-1] represents bN
a[1] represents a2, ... a[N-1] represents aN
c[0] represents c1, ... c[N-2] represents c(N-1)

Returns TRUE if the tridiagonal matrix is singular and FALSE if it is not.
*/

#include "Matrixlib.h"

#include <iostream>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

//**1**// ok
// afficher dans la console
void show_mat(const vector <double> &A, int M, int N)
{
    for(int k=0; k<M*N; k++)
    {
        cout << A.at(k) << "\t";
        if((k+1)%N==0)// fin de la ligne
        {
            cout << "\n";
        }
    }
}

//**2**//
// lire dans un fichier
bool read_mat(string path, vector <double> &A, int &M, int &N)
{
    ifstream lecture(path); // pas besoin de remettre les guillemets

    if(!lecture.is_open())
    {
        cout << "Erreur: impossible d'ouvrir le fichier" << endl;
        return EXIT_FAILURE;
    }

    //while(lecture.good())// pourquoi est-ce qu'il me lit tout deux fois ???
    //{
    lecture >> M;
    lecture >> N;

    int t=(M*N);

    for (int i=0; i<t; i++) // pour prendre chaque élément de la matrice et le stocker dans le vecteur A
    {
        double V=0;
        lecture >> V;
        A.push_back(V);
        //cout << A.at(i) << "\t";  //juste pour vérifier
    }

    //}     // bon, comme ça, ça à l'air de marcher: le vecteur fait bien une taille normale
    lecture.close();


    return true;    // on mettre return false ?
}

//**3**//
// écrire dans un fichier
bool write_mat(string path, const vector<double> &A, int M, int N)
{
    ofstream ecriture(path,ios::trunc); // pas besoin de remettre les guillemets

    if(!ecriture.is_open())
    {
        cout << "Erreur: impossible d'ouvrir le fichier" << endl;
        return false;
    }

    //M=A.at(0); => non, les valeurs de M et N sont données
    ecriture << M << "\t";
    //N=A.at(1);
    ecriture << N << "\n";

    int T=0;
    for (int i=0; i<(M*N); i++) // pour prendre chaque élément du vecteur A et l'afficher sous forme matricielle
    {
        T=A.at(i);
        ecriture << T << "\t";
        if((i)%N==N-1)   // si on est au bout de la ligne
        {
            ecriture << "\n";
        }
    }

    //ecriture << endl; => pour si on met "app"

    ecriture.close();
    return true;
}

//**4**//
bool chek_mat(const vector<double> &A,const vector <double> &B, double eps)
{
    // problème: quand on compare des vecteurs de matrice, on perd l'info des dmensions, il se peut donc que deux matrices soient égales en nombres masi pas en colonnes/lignes
    int T_A=A.size();    //taille du vecteur A
    int T_B=B.size();

    if(T_A!=T_B)
    {
        cout << "Les deux matrices ne font pas la meme taille, elles sont donc differentes.";
        return false;
    }
    // ça marchait mais c'est faussé: si les matrices font 3x5 et 5x3 par ex, il ne va rien dire alors qu'elle ne font pas la m�me taille
    // en attandant de trouver une meilleures solution, je laisse ça...
    /*if(A.at(0)!=B.at(0)||A.at(1)!=B.at(1))
    {
        cout << "Les deux matrices ne font pas la meme taille.";
        return false;
    }*/
    // Ne marche pas car la premi�re valeur du vecteur, c'est direct le premier nombre de la matrice, ce n'est pas le nombre de colonnes !

    for(int i=0; i<T_A; i++)
    {
        if(abs(A.at(i)-B.at(i))>eps)//plus grand->return false
        {
            cout << "Les deux matrices sont differentes";       // que faire d'autre pour faire comprendre que ce n'est pas les m�mes ? Quand je ne met rien, juste RETURN FALSE, rien ne s'affiche !!
            return false;
        }
    }
    cout << "Les deux matrices sont bien egales a la precision de " << eps << endl;
    return true;
}

//**5**//
void scalr_mult_inplace(vector <double> &A, double x)// modofie directement les valeurs dans le vecteur A mais pas dans le ficher
{
    int t=A.size();

    for(int i=0; i<t; i++)
    {
        A.at(i)*=x;
    }
}

//**6**// ok
vector <double> scalr_mult(const vector <double> &A, double x)
{
    int t=A.size();
    vector <double> B(t);   // nouveau vecteur B de t cases

    for(int i=0; i<t; i++)
    {
        B.at(i)=A.at(i)*x;
    }
    return B;
}

//**7**// ok
vector<double> sum (const vector <double> &A,const vector <double> &B)
{
    int t_A=A.size();
    int t_B=B.size();

    vector <double> C(t_A);

    if(t_A!=t_B)
    {
        cout << "Les deux matrices ne font pas la meme taille !";

        //return EXIT_FAILURE;  //->pourquoi �a ne marche pas ?
        //Que faut-il faire pour ne pas ex�cuter les instructions suivantes quand il y a un probl�me ?
    }
    else
    {
        for(int i=0; i<t_A; i++)
        {
            C.at(i)=A.at(i)+B.at(i);
        }
    }
    return C;
}

//**8**// ok
vector <double> subs(const vector<double>&A,const vector<double>&B)
{
    int t_A=A.size();
    int t_B=B.size();

    if(t_A!=t_B)
    {
        cout << "Les deux matrices ne font pas la meme taille !";

        //return EXIT_FAILURE;  ->pourquoi �a ne marche pas ?
        //Que faut-il faire pour ne pas ex�cuter les instructions suivantes quand il y a un probl�me ?

    }

    vector <double> C(t_A);
    for(int i=0; i<t_A-1; i++)
    {
        C.at(i)=A.at(i)-B.at(i);
    }
    return C;
}

//**9**// ok
double trace(const vector <double>&A, int N) // ATTENTION: que pour des matrices carr�es !
{
    int t_A=A.size();
    double t=0;     // somme des �l�ments diag
    for(int i=0; i<t_A; i+=N+1)
    {
        t+=A.at(i);
    }
    return t;
}

//**10**// ok
void transpose_inplace(vector <double> &A, int N)
{
    vector <double> B=A; // pour garder les �l�ments de A

    for(int i=0; i<N; i++)
    {
        for(int j=0; j<N; j++)
        {
            A.at(i*N+j)=B.at(j*N+i);
        }
    }

}

//**11**// ok
vector <double> transpose(const vector <double> &A, int N)
{
    vector <double> B=A; // pour garder les �l�ments de A

    for(int i=0; i<N; i++)
    {
        for(int j=0; j<N; j++)
        {
            B.at(i*N+j)=A.at(j*N+i);
        }
    }
    return B;
}

//**12**//      PROBLEME
vector <double> transpose(const vector <double> &A, int M, int N)
{
    vector <double> B=A; // pour garder les �l�ments de A

    for(int i=0; i<N; i++)
    {
        for(int j=0; j<M; j++)
        {
            B.at(i*N+j)=A.at(j*N+i);
        }
    }
    return B;
}


//**13**//
vector <double> prod_mat(const vector <double> &A, const vector <double> &B, int M, int P, int N)
{
    /*for(int a=0; a<M*P; a++)    // diff�rents termes de chaque somme pour 1 �l�m de C
        {
            cout << A.at(a) << endl;
        }
    for(int b=0; b<P*N; b++)    // diff�rents termes de chaque somme pour 1 �l�m de C
        {
            cout << B.at(b) << endl;
        }
    */

    vector <double> C(M*N); // la taille est le produit des lignes et des colonnes


    for(int i=0; i<M; i++) // �l�ment suivant de C
    {
        for(int j=0; j<N; j++)    // diff�rents termes de chaque somme pour 1 �l�m de C
        {
            for(int k=0; k<P; k++)  // pour plusieurs colonnes de B pour une ligne de A
            {
                C.at(i*N+j)+=A.at(i*P+k)*B.at(j+k*N);

                cout << C.at(j) << "\t";
                if((k+1)%N==0)// fin de la ligne
                {
                    cout << "\n";
                }
            }
            cout << endl;
        }
        cout << endl;
    }


    return C;
}


//**14**// ok
vector <double> submat(const vector <double> &A, int N, int i, int j)
{
    vector <double> B/*(pow((N-1),2),0)*/; // sous-matrice carr�e de taille N-1
    //vector <double> C((N-1)^2);

    if(N==1)
    {
        return A;
    }

    else
    {
        for(int h=0; h<N; h++)  // lignes
        {
            /*if(h!=(i-1)*N+h&&h<(i+N-1))  //si h n'est pas sur la ligne i ni sur la colonne j...
            {
                B.push_back(A.at(h));
                //cout << A.at(h)<< "\t" ;
            }*/
            for(int k=0; k<N; k++)  // colonnes
            {
                if(h!=i&&k!=j)
                {
                    B.push_back(A.at(h*N+k));
                    //cout << A.at(h*N+k) << "\t";
                }
            }


        }
        return B;
    }

}

//**15**// ok       (vieux probl�me: soit avec un rappel de la fonction elle-m�me, soit avec les deux boucles)
// Bon. Finalement, �a marche en rappelalnt la fonction, mais je ne comprends pas pourquoi vu qu'on r�initialise � chaque fois � 0 ! (� creuser une prochaine fois...)
double det(const vector <double> &A, int N)
{
    double d=0;
    vector <double> B=A;

    if(N==1)
    {
        d=B.at(0);
    }
    else if(N==2)
    {
        d=B.at(0)*B.at(3)-B.at(2)*B.at(1);
    }
    else
    {
        for(int j=0; j<N; j++) // parcourir toutes les colonnes de la premi�re ligne
        {
            int s=0;    // signe
            if(j%2==0)  // pas le plus rapide ni compacte, mais �a marche (plus efficace: pow(-1,j) dans le calcul du det
                s=1;

            else
                s=-1;

            d+=B.at(j)*s*det(submat(B,N,0,j),N-1);

        }
    }


    return d;
}

//**16**// ok
vector <double> comatrix(const vector <double> &A, int N)
{
    vector <double> cof(N*N);
    vector <double> B=A;

    for(int i=0; i<N; i++)
    {
        for(int j=0; j<N; j++)
        {
            double D=det(submat(B,N,i,j),N-1);
            cof.at(i*N+j)=pow(-1,i+j+2)*D;
            //cout << "le determinant est: " << D << "\t" ;
            //cout << cof.at(i*N+j) << "\n";
        }
    }

    return cof;
}


//**17**// ok
bool inverse(const vector <double> &A, vector <double> &Ainv, int N)
{
    double D=det(A,N);
    cout << "le determinant est: " << D << endl;

    if(D!=0)
    {
        vector <double> C=comatrix(A,N);
        vector <double> T=transpose(C,N,N);

        for(int j=0; j<(N*N); j++)
        {
            Ainv.at(j)=T.at(j)/D;
        }

        return false;
    }


    else
    {
        return true;
    }

}




















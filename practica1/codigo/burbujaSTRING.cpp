/**
   @file Ordenación por burbuja
*/

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <climits>
#include <cassert>
#include <fstream>
#include <string>


using namespace std;

/* ************************************************************ */
/*  Método de ordenación por burbuja  */

inline void burbuja(string T[], int num_elem);
static void burbuja_lims(string T[], int inicial, int final);

inline void burbuja(string T[], int num_elem)
{
    burbuja_lims(T, 0, num_elem);
}

static void burbuja_lims(string T[], int inicial, int final)
{
    int i, j;
    string aux;
    for (i = inicial; i < final - 1; i++)
        for (j = final - 1; j > i; j--)
            if (T[j] < T[j - 1])
            {
                aux = T[j];
                T[j] = T[j - 1];
                T[j - 1] = aux;
            }
}

int main(int argc, char * argv[])
{

    if (argc != 3)
    {
        cerr << "Formato " << argv[0] << " <num_elem>" << endl;
        return -1;
    }

    int n = atoi(argv[1]);

    string * T = new string[n];
    assert(T);

    srand(time(0));
    ifstream fich;
    fich.open(argv[2]);
    if(fich){
        for (int i = 0; i < n; i++){
            fich >> T[i];
        }
    }

    const int TAM_GRANDE = 2000;
    const int NUM_VECES = 100;

    if (n > TAM_GRANDE) {
        clock_t t_antes = clock();

        burbuja(T, n);

        clock_t t_despues = clock();

        cout << n << "  " << ((double) (t_despues - t_antes)) / CLOCKS_PER_SEC
             << endl;
    } else {
        string *U = new string[n];
        assert(U);

        for (int i = 0; i < n; i++)
            U[i] = T[i];

        clock_t t_antes_vacio = clock();
        for (int veces = 0; veces < NUM_VECES; veces++) {
            for (int i = 0; i < n; i++)
                U[i] = T[i];
        }
        clock_t t_despues_vacio = clock();

        clock_t t_antes = clock();
        for (int veces = 0; veces < NUM_VECES; veces++) {
            for (int i = 0; i < n; i++)
                U[i] = T[i];
            burbuja(U, n);
        }
        clock_t t_despues = clock();
        cout << n << " \t  "
             << ((double) ((t_despues - t_antes) -
                           (t_despues_vacio - t_antes_vacio))) /
                (CLOCKS_PER_SEC * NUM_VECES)
             << endl;

        delete[] U;
    }

    delete[] T;

    return 0;
};

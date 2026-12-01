/**
   @file Ordenacion por insercion
*/

#include <iostream>
#include <ctime>
#include <cstdlib>
#include <cassert>
#include <string>
#include <algorithm>
#include <fstream>

using namespace std;

/* ************************************************************ */
/*  Metodo de ordenacion por insercion  */

/**
   @brief Ordena un vector por el metodo de insercion.

   @param T: vector de elementos. Debe tener num_elem elementos.
             Es MODIFICADO.
   @param num_elem: numero de elementos. num_elem > 0.

   Cambia el orden de los elementos de T de forma que los dispone
   en sentido creciente de menor a mayor.
   Aplica el algoritmo de insercion.
*/
inline static
void insercion(string T[], int num_elem);


/**
   @brief Ordena parte de un vector por el metodo de insercion.

   @param T: vector de elementos. Tiene un numero de elementos
                   mayor o igual a final. Es MODIFICADO.
   @param inicial: Posicion que marca el incio de la parte del
                   vector a ordenar.
   @param final: Posicion detras de la ultima de la parte del
                   vector a ordenar.
                   inicial < final.

   Cambia el orden de los elementos de T entre las posiciones
   inicial y final - 1 de forma que los dispone en sentido creciente
   de menor a mayor.
   Aplica el algoritmo de insercion.
*/
static void insercion_lims(string T[], int inicial, int final);


/**
   Implementacion de las funciones
**/

inline static void insercion(string T[], int num_elem) {
    insercion_lims(T, 0, num_elem);
}


static void insercion_lims(string T[], int inicial, int final) {
    int i, j;
    string aux;
    for (i = inicial + 1; i < final; i++) {
        j = i;
        while ((T[j] < T[j - 1]) && (j > 0)) {
            aux = T[j];
            T[j] = T[j - 1];
            T[j - 1] = aux;
            j--;
        };
    };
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

    const int TAM_GRANDE = 10000;
    const int NUM_VECES = 1000;

    if (n > TAM_GRANDE)
    {
        clock_t t_antes = clock();

        insercion(T, n);

        clock_t t_despues = clock();

        cout << n << "  " << ((double)(t_despues - t_antes)) / CLOCKS_PER_SEC
             << endl;
    } else {
        string * U = new string[n];
        assert(U);

        for (int i = 0; i < n; i++)
            U[i] = T[i];

        clock_t t_antes_vacio = clock();
        for (int veces = 0; veces < NUM_VECES; veces++)
        {
            for (int i = 0; i < n; i++)
                U[i] = T[i];
        }
        clock_t t_despues_vacio = clock();

        clock_t t_antes = clock();
        for (int veces = 0; veces < NUM_VECES; veces++)
        {
            for (int i = 0; i < n; i++)
                U[i] = T[i];
            insercion(U, n);
        }


        for (int i = 0; i < n; i++)
            cout << U[i] << "     ";
        cout << endl;
        clock_t t_despues = clock();
        cout << n << " \t  "
             << ((double) ((t_despues - t_antes) -
                           (t_despues_vacio - t_antes_vacio))) /
                (CLOCKS_PER_SEC * NUM_VECES)
             << endl;

        delete [] U;
    }

    delete [] T;

    return 0;
};

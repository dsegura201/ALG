/**
   @file Ordenacion por montones
*/


#include <iostream>
using namespace std;
#include <ctime>
#include <cstdlib>
#include <climits>
#include <cassert>






/* ************************************************************ */
/*  Método de ordenación por montones  */

/**
   @brief Ordena un vector por el método de montones.

   @param T: vector de elementos. Debe tener num_elem elementos.
             Es MODIFICADO.
   @param num_elem: número de elementos. num_elem > 0.

   Cambia el orden de los elementos de T de forma que los dispone
   en sentido creciente de menor a mayor.
   Aplica el algoritmo de ordenación por montones.
*/
inline static
void heapsort(int T[], int num_elem);



/**
   @brief Reajusta parte de un vector para que sea un montón.

   @param T: vector de elementos. Debe tener num_elem elementos.
             Es MODIFICADO.
   @param num_elem: número de elementos. num_elem > 0.
   @param k: índice del elemento que se toma como raíz

   Reajusta los elementos entre las posiciones k y num_elem - 1
   de T para que cumpla la propiedad de un montón (APO),
   considerando al elemento en la posición k como la raíz.
*/
static void reajustar(int T[], int num_elem, int k);




/**
   Implementación de las funciones
**/


static void heapsort(int T[], int num_elem)
{
    int i;
    for (i = num_elem/2; i >= 0; i--)
        reajustar(T, num_elem, i);
    for (i = num_elem - 1; i >= 1; i--)
    {
        int aux = T[0];
        T[0] = T[i];
        T[i] = aux;
        reajustar(T, i, 0);
    }
}


static void reajustar(int T[], int num_elem, int k)
{
    int j;
    int v;
    v = T[k];
    bool esAPO = false;
    while ((k < num_elem/2) && !esAPO)
    {
        j = k + k + 1;
        if ((j < (num_elem - 1)) && (T[j] < T[j+1]))
            j++;
        if (v >= T[j]){
            esAPO = true;
        }else{
            T[k] = T[j];
            k = j;
        }
    }
    T[k] = v;
}



int main(int argc, char *argv[]) {
    if (argc != 2) {
        cerr << "Formato " << argv[0] << " <num_elem>" << endl;
        return -1;
    }

    int n = atoi(argv[1]);

    int *T = new int[n];
    assert(T);

    srandom(time(0));

    for (int i = 0; i < n; i++) {
        T[i] = random();
    };


    const int TAM_GRANDE = 2000;
    const int NUM_VECES = 100;

    if (n > TAM_GRANDE) {
        clock_t t_antes = clock();

        heapsort(T, n);

        clock_t t_despues = clock();

        cout << n << "  " << ((double) (t_despues - t_antes)) / CLOCKS_PER_SEC
             << endl;
    } else {
        int *U = new int[n];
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
            heapsort(U, n);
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

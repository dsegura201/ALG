/**
   @file Ordenación rápida (quicksort).
*/

#include <iostream>
using namespace std;
#include <cassert>
#include <climits>
#include <cstdlib>
#include <ctime>

/* ************************************************************ */
/*  Método de ordenación rápida  */

/**
   @brief Ordena un vector por el método quicksort.

   @param T: vector de elementos. Debe tener num_elem elementos.
             Es MODIFICADO.
   @param num_elem: número de elementos. num_elem > 0.

   Cambia el orden de los elementos de T de forma que los dispone
   en sentido creciente de menor a mayor.
   Aplica el algoritmo quicksort.
*/
template <typename Q> inline static void quicksort(Q T[], int num_elem);

/**
   @brief Ordena parte de un vector por el método quicksort.

   @param T: vector de elementos. Tiene un número de elementos
                   mayor o igual a final. Es MODIFICADO.
   @param inicial: Posición que marca el incio de la parte del
                   vector a ordenar.
   @param final: Posición detrás de la última de la parte del
                   vector a ordenar.
           inicial < final.

   Cambia el orden de los elementos de T entre las posiciones
   inicial y final - 1 de forma que los dispone en sentido creciente
   de menor a mayor.
   Aplica el algoritmo quicksort.
*/
template <typename Q> static void quicksort_lims(Q T[], int inicial, int final);

/**
   @brief Ordena un vector por el método de inserción.

   @param T: vector de elementos. Debe tener num_elem elementos.
             Es MODIFICADO.
   @param num_elem: número de elementos. num_elem > 0.

   Cambia el orden de los elementos de T de forma que los dispone
   en sentido creciente de menor a mayor.
   Aplica el algoritmo de inserción.
*/
template <typename Q> inline static void insercion(Q T[], int num_elem);

/**
   @brief Ordena parte de un vector por el método de inserción.

   @param T: vector de elementos. Tiene un número de elementos
                   mayor o igual a final. Es MODIFICADO.
   @param inicial: Posición que marca el incio de la parte del
                   vector a ordenar.
   @param final: Posición detrás de la última de la parte del
                   vector a ordenar.
           inicial < final.

   Cambia el orden de los elementos de T entre las posiciones
   inicial y final - 1 de forma que los dispone en sentido creciente
   de menor a mayor.
   Aplica el algoritmo de inserción.
*/
template <typename Q> static void insercion_lims(Q T[], int inicial, int final);

/**
   @brief Redistribuye los elementos de un vector según un pivote.

   @param T: vector de elementos. Tiene un número de elementos
                   mayor o igual a final. Es MODIFICADO.
   @param inicial: Posición que marca el incio de la parte del
                   vector a ordenar.
   @param final: Posición detrás de la última de la parte del
                   vector a ordenar.
           inicial < final.
   @param pp: Posición del pivote. Es MODIFICADO.

   Selecciona un pivote los elementos de T situados en las posiciones
   entre inicial y final - 1. Redistribuye los elementos, situando los
   menores que el pivote a su izquierda, después los iguales y a la
   derecha los mayores. La posición del pivote se devuelve en pp.
*/
template <typename Q>
static void dividir_qs(Q T[], int inicial, int final, int &pp);

/**
   Implementación de las funciones
**/

template <typename Q> inline static void insercion(Q T[], int num_elem) {
	insercion_lims(T, 0, num_elem);
}

template <typename Q>
static void insercion_lims(Q T[], int inicial, int final) {
	int i, j;
	int aux;
	for (i = inicial + 1; i < final; i++) {
		j = i;
		while ((j > 0) && (T[j] < T[j - 1])) {
			aux = T[j];
			T[j] = T[j - 1];
			T[j - 1] = aux;
			j--;
		};
	};
}

const int UMBRAL_QS = 50;

template <typename Q> inline void quicksort(Q T[], int num_elem) {
	quicksort_lims(T, 0, num_elem);
}

template <typename Q>
static void quicksort_lims(Q T[], int inicial, int final) {
	int k;
	if (final - inicial < UMBRAL_QS) {
		insercion_lims(T, inicial, final);
	} else {
		dividir_qs(T, inicial, final, k);
		quicksort_lims(T, inicial, k);
		quicksort_lims(T, k + 1, final);
	};
}

template <typename Q>
static void dividir_qs(Q T[], int inicial, int final, int &pp) {
	int pivote, aux;
	int k, l;

	pivote = T[inicial];
	k = inicial;
	l = final;
	do {
		k++;
	} while ((T[k] <= pivote) && (k < final - 1));
	do {
		l--;
	} while (T[l] > pivote);
	while (k < l) {
		aux = T[k];
		T[k] = T[l];
		T[l] = aux;
		do
			k++;
		while (T[k] <= pivote);
		do
			l--;
		while (T[l] > pivote);
	};
	aux = T[inicial];
	T[inicial] = T[l];
	T[l] = aux;
	pp = l;
};

int main(int argc, char *argv[]) {

	if (argc != 2) {
		cerr << "Formato " << argv[0] << " <num_elem>" << endl;
		return -1;
	}

	int n = atoi(argv[1]);

	int *T = new int[n];
	assert(T);

	srandom(time(0));

	// for (int i = 0; i < n; i++) {
	// 	T[i] = random();
	// };

	// numeros aleatorios double
	for (int i = 0; i < n; i++) {
		// Genera números aleatorios en el rango [-100, 100]
		T[i] = static_cast<double>(rand()) /
		           (static_cast<double>(RAND_MAX / 200.0)) -
		       100.0;
	};

	// numeros aleatorios float
	// for (int i = 0; i < n; i++) {
	// 	// Genera flotantes aleatorios en el rango [-100, 100]
	// 	T[i] = static_cast<float>(rand()) /
	// 	           (static_cast<float>(RAND_MAX / 200.0)) -
	// 	       100.0;
	// };

	const int TAM_GRANDE = 2000;
	const int NUM_VECES = 100;

	if (n > TAM_GRANDE) {
		clock_t t_antes = clock();

		quicksort(T, n);

		clock_t t_despues = clock();

		cout << n << "  " << ((double)(t_despues - t_antes)) / CLOCKS_PER_SEC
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
			quicksort(U, n);
		}
		clock_t t_despues = clock();
		cout << n << " \t  "
		     << ((double)((t_despues - t_antes) -
		                  (t_despues_vacio - t_antes_vacio))) /
		            (CLOCKS_PER_SEC * NUM_VECES)
		     << endl;

		delete[] U;
	}

	delete[] T;

	return 0;
};

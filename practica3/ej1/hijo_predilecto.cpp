#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <limits>
#include <cstdlib>
#include <ctime>

using namespace std;

/**
 * @brief Reparte los bienes dados en dos grupos.
 * 
 * Esta función toma un vector de bienes y los reparte en dos grupos,
 * devolviendo el beneficio total de cada grupo.
 * 
 * @param bienes El vector de bienes.
 * @param k La cantidad de bienes para el primer grupo.
 * @return Un par de enteros representando el beneficio del primer y segundo grupo, respectivamente.
 */
pair<int, int> repartir_bienes(vector<int> bienes, int k) {
    sort(bienes.begin(), bienes.end(), greater<int>());
    vector<int> hijo1_bienes(bienes.begin(), bienes.begin() + k);
    vector<int> hijo2_bienes(bienes.begin() + k, bienes.end()); 
    int beneficio_hijo1 = 0; 
    int beneficio_hijo2 = 0;
    for (int i : hijo1_bienes) 
        beneficio_hijo1 += i; 
    for (int j : hijo2_bienes) 
        beneficio_hijo2 += j; 
    return make_pair(beneficio_hijo1, beneficio_hijo2);
}

/**
 * @brief Genera casos de prueba aleatorios.
 * 
 * Esta función genera un vector de enteros que representan bienes aleatorios
 * dentro de un rango dado.
 * 
 * @param n El número de bienes a generar.
 * @param rangoMin El valor mínimo del rango.
 * @param rangoMax El valor máximo del rango.
 * @return Un vector de enteros representando los bienes generados.
 */
vector<int> generarCasosDePrueba(int n, int rangoMin, int rangoMax) {
    vector<int> bienes;
    bienes.reserve(n);
    srand(time(0)); 
    for (int i = 0; i < n; ++i) {
        int valor = rand() % (rangoMax - rangoMin + 1) + rangoMin;
        bienes.push_back(valor);
    }
    return bienes;
}

int main(int argc, char* argv[]) {
    // Generar casos de prueba
    vector<int> bienes = generarCasosDePrueba(10, 1, 100);
    // Mostrar los bienes generados
    cout << "Bienes generados: ";
    for (int bien : bienes) 
        cout << bien << " ";
    cout << endl;
    int k = 3;
    pair<int, int> beneficios = repartir_bienes(bienes, k);
    cout << "Beneficio del hijo 1: " << beneficios.first << endl; 
    cout << "Beneficio del hijo 2: " << beneficios.second << endl; 
    return 0;
}

#include <iostream>
#include <vector>
#include <cmath>
#include <limits>
#include <algorithm>
#include <random>
#include <chrono>
#include <ctime>
#include <cstdlib>
#include <climits>
#include <cassert>

using namespace std;

/** @brief Estructura que representa una ciudad con coordenadas (x, y). */
struct Ciudad {
    double x; /**< Coordenada x de la ciudad. */
    double y; /**< Coordenada y de la ciudad. */
};

/** @brief Estructura que representa un candidato para ser insertado en la solución del TSP. */
struct PuntajeCandidato {
    Ciudad ciudad; /**< Ciudad candidata. */
    double min_incremento; /**< Incremento mínimo en la distancia si se inserta esta ciudad. */
    size_t punto_insercion; /**< Punto de inserción en la solución actual. */
};

/** @brief Calcula la distancia euclidiana entre dos ciudades.
 *  @param ciudad1 La primera ciudad.
 *  @param ciudad2 La segunda ciudad.
 *  @return La distancia euclidiana entre las dos ciudades.
 */
double calcular_distancia(Ciudad ciudad1, Ciudad ciudad2) {
    return sqrt(pow(ciudad1.x - ciudad2.x, 2) + pow(ciudad1.y - ciudad2.y, 2));
}

/** @brief Sobrecarga del operador de igualdad para comparar dos ciudades.
 *  @param ciudad1 La primera ciudad.
 *  @param ciudad2 La segunda ciudad.
 *  @return true si las coordenadas de las dos ciudades son iguales, false en caso contrario.
 */
bool operator==(const Ciudad& ciudad1, const Ciudad& ciudad2) {
    return ciudad1.x == ciudad2.x && ciudad1.y == ciudad2.y;
}

/** @brief Implementación del algoritmo del vecino más cercano para el Problema del Viajante de Comercio (TSP).
 *  @param ciudades Un vector de ciudades a visitar.
 *  @return Un vector que representa el recorrido óptimo que visita todas las ciudades.
 */
vector<Ciudad> nearestNeighbor(const vector<Ciudad>& ciudades) {
    vector<Ciudad> solucion;
    // Recorrido inicial: este, oeste, norte
    vector<Ciudad> recorrido_inicial = {ciudades[0], ciudades[0], ciudades[0]};
    for(const auto& ciudad : ciudades) {
        // Ciudad más al este
        if (ciudad.x > recorrido_inicial[0].x) recorrido_inicial[0] = ciudad;
        // Ciudad más al oeste
        if (ciudad.x < recorrido_inicial[1].x) recorrido_inicial[1] = ciudad;
        // Ciudad más al norte
        if (ciudad.y > recorrido_inicial[2].y) recorrido_inicial[2] = ciudad;
    }
    solucion.insert(solucion.end(), recorrido_inicial.begin(), recorrido_inicial.end());
    // Eliminar las ciudades iniciales de la lista de candidatos
    vector<Ciudad> candidatos;
    for(const auto& ciudad : ciudades) {
        if (!(ciudad == recorrido_inicial[0] || ciudad == recorrido_inicial[1] || ciudad == recorrido_inicial[2]))
            candidatos.push_back(ciudad);
    }

    // Bucle principal para agregar cada ciudad a la solución
    while (!candidatos.empty()) {
        vector<PuntajeCandidato> puntajes_candidatos;
        for (const auto& ciudad : candidatos) {
            double min_incremento = std::numeric_limits<double>::infinity();
            size_t punto_insercion = 0;
            for (size_t i = 1; i < solucion.size(); ++i) {
                double distancia_actual = calcular_distancia(solucion[i - 1], ciudad) + calcular_distancia(ciudad, solucion[i]);
                double incremento = distancia_actual - calcular_distancia(solucion[i - 1], solucion[i]);
                if (incremento < min_incremento) {
                    min_incremento = incremento;
                    punto_insercion = i;
                }
            }
            puntajes_candidatos.push_back({ciudad, min_incremento, punto_insercion});
        }
        // Encontrar el mejor candidato y agregarlo a la solución
        auto mejor_candidato = min_element(puntajes_candidatos.begin(), puntajes_candidatos.end(),
                                           [](const PuntajeCandidato& a, const PuntajeCandidato& b) { return a.min_incremento < b.min_incremento; });
        solucion.insert(solucion.begin() + mejor_candidato->punto_insercion, mejor_candidato->ciudad);
        candidatos.erase(remove(candidatos.begin(), candidatos.end(), mejor_candidato->ciudad), candidatos.end());
    }
    return solucion;
}

// Función para generar puntos aleatorios dentro de un rango específico
vector<Ciudad> generarPuntosAleatorios(int numPuntos, double minX, double maxX, double minY, double maxY) {
    vector<Ciudad> puntos;
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> distribucionX(minX, maxX);
    uniform_real_distribution<double> distribucionY(minY, maxY);

    for (int i = 0; i < numPuntos; ++i) {
        double x = distribucionX(gen);
        double y = distribucionY(gen);
        puntos.push_back({x, y});
    }

    return puntos;
}

int main(int argc, char* argv[]) {
    int puntos = atoi(argv[1]);
    vector<Ciudad> cities = generarPuntosAleatorios(puntos, 0, 10000, 0, 10000);
    clock_t tantes = clock();
    vector<Ciudad> tour = nearestNeighbor(cities);
    clock_t tdespues = clock();
    cout << puntos << " " << (double)(tdespues-tantes)/ CLOCKS_PER_SEC <<endl;
    return 0;
}

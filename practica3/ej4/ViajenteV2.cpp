#include <cmath>
#include <ctime>
#include <vector>
#include <iostream>
#include <chrono>
#include <limits>
#include <cstring>
#include <numeric>
#include <iomanip>
#include <fstream>
#include<set>
#include<algorithm>
#include <random>

using namespace std;

int UMBRAL = 8; 

/** @brief Clase que representa un punto en un plano cartesiano. */
class Point {
public:
    double x, y;

    /** @brief Constructor predeterminado que inicializa el punto en (0,0). */
    Point() : x(0), y(0) {}

    /** @brief Constructor que inicializa el punto con las coordenadas especificadas.
     *  @param x La coordenada x del punto.
     *  @param y La coordenada y del punto.
     */
    Point(double x, double y) : x(x), y(y) {}

    /** @brief Calcula la distancia entre este punto y otro punto dado.
     *  @param other El otro punto al que calcular la distancia.
     *  @return La distancia entre este punto y el otro punto.
     */
    double distanceToPoint(const Point &other) const {
        return sqrt(pow(other.x - x, 2) + pow(other.y - y, 2));
    }

    /** @brief Sobrecarga del operador de igualdad para comparar dos puntos.
     *  @param other El otro punto con el que comparar.
     *  @return true si los puntos son iguales, false en caso contrario.
     */
    bool operator==(const Point &other) const {
        return (x == other.x) && (y == other.y);
    }

    /** @brief Sobrecarga del operador de salida para imprimir un punto en formato (x,y).
     *  @param os La salida de flujo.
     *  @param point El punto que imprimir.
     *  @return La salida de flujo con el punto impreso.
     */
    friend ostream &operator<<(ostream &os, const Point &point) {
        os << "(" << point.x << "," << point.y << ")";
        return os;
    }
};

/** @brief Calcula la distancia entre dos puntos.
 *  @param a El primer punto.
 *  @param b El segundo punto.
 *  @return La distancia entre los dos puntos.
 */
double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

/** @brief Estructura de comparación para ordenar puntos por coordenadas.
 */
struct PointComp{
    /** @brief Sobrecarga del operador de comparación para ordenar puntos.
     *  @param a El primer punto.
     *  @param b El segundo punto.
     *  @return true si el primer punto debe preceder al segundo, false en caso contrario.
     */
    bool operator()(const Point &a, const Point &b) const{
        if (a.x == b.x) {
            // Si las coordenadas x son iguales, ordenamos por y
            return a.y < b.y;
        }
        // Ordenamos por x
        return a.x < b.x;
    }
};

/** @brief Implementación del algoritmo del Problema del Viajante de Comercio (TSP) utilizando búsqueda de vecino más cercano.
 *  @param points El conjunto de puntos que representan las ciudades a visitar.
 *  @return El recorrido óptimo que visita todas las ciudades.
 */
vector<Point> TSP(set<Point,PointComp>& points) {
    vector<Point> result(points.begin(), points.end());
    result.push_back(*points.begin());
    return result;
}

vector<Point> generarPuntosAleatorios(int numPuntos, double minX, double maxX, double minY, double maxY) {
    vector<Point> puntos;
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

    //vector<Point> cities = {{0, 0}, {10, 15}, {20, 30}, {30, 25}, { 40 , 9}, { 50, 3}, {60, 5}, {70, 20}, {80, 12}}; // Example cities
    // set<Point,PointComp> cities = {{0,0}, {10,3},{0,20},{30,10},{0,40},{15,20},{40,40},{20,5},{2,2}, {0, 55}, {10, 15}, {20, 30}, {30, 25}, { 40 , 9}, { 50, 3}, {60, 5}, {70, 20}, {80, 12}};

	int n = atoi(argv[1]);

	auto cities = generarPuntosAleatorios(n, 0, 100,0, 100);

	clock_t tantes = clock();
	set<Point, PointComp> set_cities(cities.begin(), cities.end());

    // vector<Point> cities = {{0, 0}, {10, 15}, {20, 30}, {5, 25}};
    auto path= TSP(set_cities);

    clock_t tdespues = clock();

    cout << n << " " << (double)(tdespues-tantes)/ CLOCKS_PER_SEC << endl;
    // cout << "Path of points traveled: " << endl << endl;
    // for (int i = 0; i < path.size(); i++) {
    //     cout << path[i] << " ";
    // }

	return 0;
}

#include <iostream>
#include <vector>
#include <cmath>
#include <bits/stdc++.h>

using namespace std;

struct Point {
    double x, y;
    Point(double x, double y) : x(x), y(y) {}
};

/**
 * @brief Calcula la distancia entre dos puntos.
 * @param a El primer punto.
 * @param b El segundo punto.
 * @return La distancia entre los dos puntos.
 */
double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

// O(n!)
// @brief Calcula el camino mas corto para recorrer todos los puntos
// @param cities El conjunto de puntos que se van a recorrer
// @param starting_index El indice de la ciudad en la que se empieza el recorrido
// @param path Referencia a un vector donde se va a almacenar los indices del las ciudades ordenados
// dando lugar al camino mas corto. Dicho vector debe estar vacio o tener valores irrelevantes, porque se va a borrar
// todo su contenido.
double travellingSalesmanProblemExact(vector<Point>& cities, int starting_index, vector<int>& path) {
	int n = cities.size();
	path.clear();
	
    // store all vertex apart from source vertex
    vector<int> vertex;
    for (int i = 0; i < n; i++)
        if (i != starting_index)
            vertex.push_back(i);
    
    double min_path = DBL_MAX;
    do {
        double current_pathweight = 0;
        int k = starting_index;
        for (int i = 0; i < n-1; i++) {
            current_pathweight += distance(cities[k], cities[vertex[i]]);
            k = vertex[i];
        }
        current_pathweight += distance(cities[k], cities[starting_index]);
        if (current_pathweight < min_path) {
            min_path = current_pathweight;
            path = vertex;
        }
    } while (next_permutation(vertex.begin(), vertex.end()));

    return min_path;
}


double travellingSalesmanProblemDyV(vector<Point>& cities, int starting_index, vector<int>& path) {

}


int main(int argc, char **argv) {
    vector<Point> cities = {{0, 0}, {10, 15}, {20, 30}, {5, 25}, { 7, 9}, {32, 3}, {5, 5}}; // Example cities
    // vector<Point> cities = {{0, 0}, {10, 15}, {20, 30}, {5, 25}};
    int s = 0; // Starting city (index)
    vector<int> path;
    double minWeight = travellingSalesmanProblemExact(cities, s, path);

    cout << "Minimum weight Hamiltonian Cycle: " << minWeight << endl;
    cout << "Path of points traveled: ";
    for (int i = 0; i < path.size(); i++) {
        cout << path[i] << " ";
    }
    cout << s << endl;

	return 0;
}

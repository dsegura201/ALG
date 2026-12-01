#include <iostream>
#include <vector>
#include <cmath>
#include <limits>

using namespace std;

struct Point {
    double x, y;
    Point(double x, double y) : x(x), y(y) {}
};

/**
 * @brief Calcula la distancia entre dos puntos.
 * @param p1 El primer punto.
 * @param p2 El segundo punto.
 * @return La distancia entre los dos puntos.
 */
double distance(Point p1, Point p2) {
    if (p1.x != p2.x || p1.y != p2.y) {
        double result = sqrt(pow((p1.x - p2.x), 2) + pow((p1.y - p2.y), 2));
        result = round(result);
        return result;
    }
	else 
        return 0;
}

/**
 * @brief Genera una matriz de distancias entre puntos.
 * @param points El vector de puntos.
 * @param num_cities El numero de puntos.
 * @return La matriz de distancias.
 */
vector<vector<int>> gen_distance_matrix(vector<Point>& points, int number_points) {
    vector<vector<int>> matrix(number_points, vector<int>(number_points, 0));
    for (int i = 0; i < number_points; ++i) 
        for (int j = 0; j < number_points; ++j) 
            matrix[i][j] = distance(points[i], points[j]);
    return matrix;
}

/**
 * @brief Calcula la distancia total recorrida en un camino.
 * @param road El vector que representa el camino.
 * @return La distancia total recorrida.
 */
double get_road_distance(vector<Point>& road) {
    double road_distance = 0;
    for (size_t i = 0; i < road.size() - 1; ++i) 
        road_distance += distance(road[i], road[i + 1]);
    road_distance += distance(road[0], road[road.size() - 1]);
    return road_distance;
}

/**
 * @brief Obtiene la posición del elemento mínimo en una fila de una matriz.
 * @param matrix La matriz.
 * @param position La posición de la fila.
 * @return La posición del elemento mínimo.
 */
int get_min_row_element(vector<vector<int>>& matrix, int position) {
    int min_pos = 0;
    int starting_pos = 0;
    while (matrix[position][starting_pos] == 0 && starting_pos < matrix.size() - 1) 
        ++starting_pos;
    if (starting_pos == matrix.size() - 1) 
        return -1;
    min_pos = starting_pos;
    int min_val = numeric_limits<int>::max();
    for (int j = starting_pos; j < matrix[position].size(); ++j) {
        if (matrix[position][j] < min_val && position != j && matrix[position][j] != -1) {
            min_pos = j;
            min_val = matrix[position][j];
        }
    }
    return min_pos;
}

/**
 * @brief Limpia una posición en una matriz marcándola como no accesible.
 * @param matrix La matriz.
 * @param pos La posición a limpiar.
 */
void clean_position(vector<vector<int>>& matrix, int pos) {
    for (size_t col = 0; col < matrix.size(); ++col) 
        matrix[pos][col] = -1;
    for (size_t row = 0; row < matrix.size(); ++row) 
        matrix[row][pos] = -1;
}

/**
 * @brief Obtiene la mejor solución de manera recursiva.
 * @param points El vector de puntos.
 * @param distance_matrix La matriz de distancias.
 * @param current_order El orden actual de visita.
 * @param last_point El último punto visitado.
 * @return El mejor orden de visita.
 */
vector<int> get_best_solution_naive_recursive(vector<Point>& points, vector<vector<int>>& distance_matrix, vector<int>& current_order, int last_point) {
    // Verifica si el tamaño del vector current_order es igual al tamaño del vector 
	// de puntos. 
	// Si lo es, significa que ya se ha construido un camino que visita todos los puntos, 
	// por lo que devuelve el vector current_order.
	if (current_order.size() == points.size()) 
        return current_order;
    
    // Encontramos la posición del punto más cercano al último punto visitado y 
    // se inserta en el vector de visitas
	int best_position = get_min_row_element(distance_matrix, last_point);
	current_order.push_back(best_position);
	
	// Marcamos la fila y columna correspondientes al último punto visitado en la matriz 
	// de distancias como inaccesibles, para evitar visitar el mismo punto nuevamente.
    clean_position(distance_matrix, last_point);
    
    return get_best_solution_naive_recursive(points, distance_matrix, current_order, best_position);
}

int main() {
    vector<Point> points = {
        Point(38.24, 20.42), Point(39.57, 26.15), Point(40.56, 25.32), Point(36.26, 23.12),
        Point(33.48, 10.54), Point(37.56, 12.19), Point(38.42, 13.11), Point(37.52, 20.44),
        Point(41.23, 9.10), Point(41.17, 13.05), Point(36.08, -5.21), Point(38.47, 15.13),
        Point(38.15, 15.35), Point(37.51, 15.17), Point(35.49, 14.32), Point(39.36, 19.56)
    };

    vector<vector<int>> distance_matrix = gen_distance_matrix(points, points.size());
    vector<int> current_order;
    vector<int> order = get_best_solution_naive_recursive(points, distance_matrix, current_order, 0);

    cout << "The best order to follow: [";
    for (size_t i = 0; i < order.size(); ++i) {
        cout << order[i];
        if (i != order.size() - 1) {
            cout << ", ";
        }
    }
    cout << "]" << endl;

    return 0;
}

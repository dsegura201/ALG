#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <limits>
#include <cstdlib>
#include <climits>
#include <ctime>

using namespace std;

struct Point {
    double x, y;
};

/**
 * @brief Calcula la distancia euclidiana entre dos puntos.
 * 
 * @param p1 Primer punto.
 * @param p2 Segundo punto.
 * @return La distancia euclidiana entre los dos puntos.
 */
double dist(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

/**
 * @brief Copia la solución temporal en la solución final.
 * 
 * @param curr_path Ruta temporal.
 * @param final_path Ruta final.
 * @param N Número de ciudades.
 */
void copyToFinal(int curr_path[], int final_path[], int N) {
    for (int i = 0; i < N; i++)
        final_path[i] = curr_path[i];
    final_path[N] = curr_path[0];
}

/**
 * @brief Encuentra la distancia mínima.
 * 
 * @param adj Matriz de adyacencia.
 * @param i Índice de la ciudad actual.
 * @param N Número de ciudades.
 * @return La distancia mínima desde la ciudad actual a cualquier otra ciudad.
 */
int firstMin(vector<vector<int>>& adj, int i, int N) {
    int min = INT_MAX;
    for (int k = 0; k < N; k++)
        if (adj[i][k] < min && i != k)
            min = adj[i][k];
    return min;
}

/**
 * @brief Encuentra la segunda distancia mínima.
 * 
 * @param adj Matriz de adyacencia.
 * @param i Índice de la ciudad actual.
 * @param N Número de ciudades.
 * @return La segunda distancia mínima desde la ciudad actual a cualquier otra ciudad.
 */
int secondMin(vector<vector<int>>& adj, int i, int N) {
    int first = INT_MAX, second = INT_MAX;
    for (int j = 0; j < N; j++) {
        if (i == j)
            continue;
        if (adj[i][j] <= first) {
            second = first;
            first = adj[i][j];
        } else if (adj[i][j] <= second && adj[i][j] != first)
            second = adj[i][j];
    }
    return second;
}

/**
 * @brief Función recursiva para resolver el problema del vendedor viajero.
 * 
 * @param adj Matriz de adyacencia.
 * @param curr_bound Cota actual.
 * @param curr_weight Peso actual.
 * @param level Nivel actual.
 * @param curr_path Ruta temporal.
 * @param final_path Ruta final.
 * @param visited Vector de visitados.
 * @param final_res Resultado final.
 */
void TSPRec(vector<vector<int>>& adj, int curr_bound, int curr_weight, int level, int curr_path[], int final_path[], bool visited[], int& final_res) {
    int N = adj.size();
    if (level == N) {
        if (adj[curr_path[level-1]][curr_path[0]] != 0) {
            int curr_res = curr_weight + adj[curr_path[level-1]][curr_path[0]];
            if (curr_res < final_res) {
                copyToFinal(curr_path, final_path, N);
                final_res = curr_res;
            }
        }
        return;
    }
    for (int i = 0; i < N; i++) {
        if (adj[curr_path[level-1]][i] != 0 && visited[i] == false) {
            int temp = curr_bound;
            curr_weight += adj[curr_path[level-1]][i];
            if (level == 1)
                curr_bound -= ((firstMin(adj, curr_path[level-1], N) + firstMin(adj, i, N))/2);
            else
                curr_bound -= ((secondMin(adj, curr_path[level-1], N) + firstMin(adj, i, N))/2);
            if (curr_bound + curr_weight < final_res) {
                curr_path[level] = i;
                visited[i] = true;
                TSPRec(adj, curr_bound, curr_weight, level+1, curr_path, final_path, visited, final_res);
            }
            curr_weight -= adj[curr_path[level-1]][i];
            curr_bound = temp;
            visited[i] = false;
        }
    }
}

/**
 * @brief Función para crear puntos aleatorios en el plano.
 * 
 * @param n Número de puntos a generar.
 * @return Un vector de puntos aleatorios.
 */
vector<Point> crear_puntos_aleatorios(int n) {
    vector<Point> puntos;
    srand(time(nullptr));
    for (int i = 0; i < n; ++i) {
        Point p;
        p.x = rand() % 100;
        p.y = rand() % 100;
        puntos.push_back(p);
    }
    return puntos;
}

/**
 * @brief Función para guardar el camino óptimo en un archivo.
 * 
 * @param ciudades Vector de puntos que representan las ciudades.
 * @param camino Vector que contiene el orden de visita de las ciudades.
 * @param nombre_archivo Nombre del archivo donde se guardará el camino.
 */
void guardar_camino(const vector<Point>& ciudades, const vector<int>& camino, const string& nombre_archivo) {
    ofstream archivo(nombre_archivo);
    if (archivo.is_open()) {
        for (int ciudad_indice : camino) {
            archivo << ciudades[ciudad_indice].x << "," << ciudades[ciudad_indice].y << endl;
        }
        archivo.close();
    } else {
        cout << "No se pudo abrir el archivo." << endl;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        cout << "Uso: " << argv[0] << " <numero_puntos>" << endl;
        return 1;
    }
    int numero_puntos = atoi(argv[1]);
    vector<Point> cities = crear_puntos_aleatorios(numero_puntos); 
    vector<vector<int>> adj(numero_puntos, vector<int>(numero_puntos, 0)); 
    for (int i = 0; i < numero_puntos; i++) 
        for (int j = 0; j < numero_puntos; j++) 
            adj[i][j] = dist(cities[i], cities[j]);
    int final_path[numero_puntos+1];
    int final_res = INT_MAX;
    int curr_path[numero_puntos+1];
    int curr_bound = 0;
    bool visited[numero_puntos];
    for (int i = 0; i < numero_puntos+1; i++) 
        curr_path[i] = -1;
    for (int i = 0; i < numero_puntos; i++) 
        visited[i] = false;
    for (int i = 0; i < numero_puntos; i++)
        curr_bound += (firstMin(adj, i, numero_puntos) + secondMin(adj, i, numero_puntos));
    curr_bound = (curr_bound & 1) ? curr_bound / 2 + 1 : curr_bound / 2;
    visited[0] = true;
    curr_path[0] = 0;
    clock_t tantes = clock();
    TSPRec(adj, curr_bound, 0, 1, curr_path, final_path, visited, final_res);
    clock_t tdespues = clock();
    guardar_camino(cities, vector<int>(final_path, final_path + numero_puntos), "puntos.csv");
    cout << "Costo: " << final_res << endl;
    cout << "Camino: ";
    for (int i = 0; i <= numero_puntos; i++)
        cout << final_path[i] << " ";
    cout << endl;
    cout << numero_puntos << "  " << (double)(tdespues - tantes) / CLOCKS_PER_SEC << endl;
    return 0;
}

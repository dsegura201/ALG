#include <climits>
#include <cmath>
#include <iostream>
#include <ostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <random>

using namespace std;

const int INF = INT_MAX;

class Ciudad {
	public:
		double x;
		double y;

	Ciudad() : x(0), y(0) {}
	Ciudad(double x, double y) : x(x), y(y) {}

	friend ostream& operator<<(ostream &out, const Ciudad &ciudad);
};

/**
 * @brief Sobrecarga del operador de inserción para imprimir una ciudad en formato (x, y).
 * @param out Flujo de salida donde se imprime la ciudad.
 * @param ciudad Ciudad a imprimir.
 * @return El flujo de salida modificado.
 */
ostream &operator<<(ostream &out, const Ciudad &ciudad) {
	out << "(" << ciudad.x << ", " << ciudad.y << ")";
	return out;
}


/**
 * @brief Calcula la distancia euclidiana entre dos ciudades.
 * @param c1 Primera ciudad.
 * @param c2 Segunda ciudad.
 * @return La distancia euclidiana entre las dos ciudades.
 */
double distance(Ciudad c1, Ciudad c2){
	return sqrt((c1.x-c2.x)*(c1.x-c2.x) + (c1.y-c2.y)*(c1.y-c2.y));
}

/**
 * @brief Construye un grafo conexo a partir de un vector de ciudades.
 * @param ciudades Vector de ciudades sobre el que se construirá el grafo.
 * @return Una matriz de adyacencia que representa el grafo conexo.
 */
vector<vector<double>> construye_grafo(vector<Ciudad> ciudades) {
	int n = ciudades.size();
	vector<vector<double>> result(n, vector<double>(n, 0));
	for(int i = 0; i < n - 1; ++i) {
		result[i][i+1] = result [i+1][i] = distance(ciudades[i], ciudades[i+1]);
	}

	std::random_device rd; // obtener un número aleatorio del hardware
    std::mt19937 gen(rd()); // sembrar el generador
    std::uniform_int_distribution<> distr(0, n-1); // definir el rango

	for (int i = 0; i < n; ++i) {
		int r1 = distr(gen);
		int r2 = distr(gen);

		result[r1][r2] = result[r2][r1] = distance(ciudades[r1], ciudades[r2]);
	}

	for (auto row: result) {
		for (auto num: row) {
			cout << num << "\t";
		}
		cout << endl;
	}

	return result;
}

/**
 * @brief Encuentra el camino más corto entre dos puntos en un grafo utilizando el algoritmo de Dijkstra.
 * @param graph Grafo sobre el que se realizará la búsqueda.
 * @param comienzo Índice del vértice de inicio.
 * @param destino Índice del vértice de destino.
 * @return Un vector con los índices de los vértices que forman el camino más corto.
 */
vector<int> camino_minimo_pq(const vector<vector<double>> &graph, int comienzo, int destino) {

    int n = graph.size();
    vector<double> distancia(n, INF);

    // Almacenará en cada posición i el índice del vértice con el que se llega al vértice i con la menor distancia.
    vector<int> previo(n, -1);

    // Cola de prioridad donde se guardarán pares (distancia, índice). Se ordenarán de manera que los elementos con menor distancia estén en la cima de la cola.
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;

    distancia[comienzo] = 0;
    pq.push({0, comienzo});

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();

        for (int v = 0; v < n; ++v) {
            if (graph[u][v] != 0) {  // Asumimos que si graph[u][v] == 0 significa que ambos vértices no están conectados directamente
		        int nueva_dist = distancia[u] + graph[u][v];
                if (nueva_dist < distancia[v]) {
                    distancia[v] = nueva_dist;
                    previo[v] = u;
                    pq.push({nueva_dist, v});
                }
            }
        }
    }

    // Reconstruimos el recorrido a partir del vector previo
    vector<int> recorrido;
    int actual = destino;
    while (actual != -1) {
        recorrido.push_back(actual);
        actual = previo[actual];
    }
    reverse(recorrido.begin(), recorrido.end());

    return recorrido;
}

/**
 * @brief Encuentra el índice del vértice con la mínima distancia entre los vértices aún no procesados.
 * @param dist Vector que contiene las distancias más cortas desde el vértice de inicio a cada vértice.
 * @param sptSet Vector que indica si un vértice ha sido procesado.
 * @return El índice del vértice con la mínima distancia.
 */
int minDistance(vector<double> dist, vector<bool> sptSet) {
	// Inicializamos el valor mínimo
	int min = INT_MAX, min_index;
	int V = dist.size();

	for (int v = 0; v < V; v++)
		if (sptSet[v] == false && dist[v] <= min)
			min = dist[v], min_index = v;

	return min_index;
}

/**
 * @brief Encuentra el camino más corto entre dos puntos en un grafo utilizando el algoritmo de Dijkstra.
 * @param graph Grafo sobre el que se realizará la búsqueda.
 * @param comienzo Índice del vértice de inicio.
 * @param destino Índice del vértice de destino.
 * @return Un vector con los índices de los vértices que forman el camino más corto.
 */
vector<int> camino_minimo (vector<vector<double>> &graph, int comienzo, int destino) {
    int n = graph.size();
    vector<double> distancia(n, INF);

    // Almacenará en cada posición i el índice del vértice con el que se llega al vértice i con la menor distancia.
    vector<int> previo(n, -1);

	vector<bool> sptSet(n, false);

    distancia[comienzo] = 0;

	for(int i = 0; i < n - 1; ++i) {

		int u = minDistance(distancia, sptSet);
		sptSet[u] = true;
        for (int v = 0; v < n; ++v) {
            if (!sptSet[v] && graph[u][v]
				&& distancia[u] != INF
				&& distancia[u] + graph[u][v] < distancia[v]) {
					distancia[v] = distancia[u] + graph[u][v];
					previo[v] = u;
				}
        }
    }

    // Reconstruimos el recorrido a partir del vector previo
    vector<int> recorrido;
    int actual = destino;
    while (actual != -1) {
        recorrido.push_back(actual);
        actual = previo[actual];
    }
    reverse(recorrido.begin(), recorrido.end());

    return recorrido;
}

int main(int argc, char **argv) {

	vector<Ciudad> ciudades = {
		Ciudad(-4, 10),     // Oviedo 
		Ciudad(5,7),        // Pamplona
		Ciudad(7, 4),       // Zaragoza
		Ciudad(-5, 2),      // Salamanca
		Ciudad(0,0),        // Madrid
		Ciudad(-7, -2),     // Caceres
		Ciudad(3, -1),      // Cuenca
		Ciudad(7.5, -3),    // Valencia
		Ciudad(-7, -8),     // Sevilla
		Ciudad(1.5, -11),   // Almeria
	};
	// vector<Ciudad> ciudades = {
	// 	Ciudad(-9.5, 11),   // A Coruña
	// 	Ciudad(-4, 10),     // Oviedo 
	// 	Ciudad(5,7),        // Pamplona
	// 	Ciudad(-1, 6),      // Palencia
	// 	Ciudad(7, 4),       // Zaragoza
	// 	Ciudad(-5, 2),      // Salamanca
	// 	Ciudad(14, 2),      // Barcelona
	// 	Ciudad(0,0),        // Madrid
	// 	Ciudad(-7, -2),     // Caceres
	// 	Ciudad(-1,-1),      // Toledo
	// 	Ciudad(3, -1),      // Cuenca
	// 	Ciudad(7.5, -3),    // Valencia
	// 	Ciudad(5, -8),      // Murcia
	// 	Ciudad(-7, -8),     // Sevilla
	// 	Ciudad(-3, -11),    // Malaga
	// 	Ciudad(1.5, -11),   // Almeria
	// };

	auto grafo_ciudades = construye_grafo(ciudades);

    // vector<vector<int>> graph = {
    //     // Your adjacency matrix here
    //     // Replace 0 with the actual edge weights
    //     { 0, 4, 0, 0, 0, 0, 0, 8, 0 },
    //     { 4, 0, 8, 0, 0, 0, 0, 11, 0 },
    //     { 0, 8, 0, 7, 0, 4, 0, 0, 2 },
    //     { 0, 0, 7, 0, 9, 14, 0, 0, 0 },
    //     { 0, 0, 0, 9, 0, 10, 0, 0, 0 },
    //     { 0, 0, 4, 14, 10, 0, 2, 0, 0 },
    //     { 0, 0, 0, 0, 0, 2, 0, 1, 6 },
    //     { 8, 11, 0, 0, 0, 0, 1, 0, 7 },
    //     { 0, 0, 2, 0, 0, 0, 6, 7, 0 } 
    // };


    int source = 1;  // Starting point
    int target = 8;  // Finishing point

    vector<int> shortestPath = camino_minimo_pq(grafo_ciudades, source, target);
    auto camino  = camino_minimo(grafo_ciudades, source, target);

    cout << "Shortest path from " << source << " to " << target << ":\n";
    for (int vertex : shortestPath) {
        cout << vertex << " ";
    }
    cout << endl;
    cout << "El algoritmo sin mejorar: " << endl;
    for (int vertex : camino) {
        cout << vertex << " ";
    }
    cout << endl;

    return 0;
}

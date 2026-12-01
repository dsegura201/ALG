#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <vector>

using namespace std;
 int nodos = 0;
struct Point {
	double x;
	double y;
};

/**
 * @brief Calcula la distancia euclidiana entre dos puntos.
 * @param ciudad1 Primer punto.
 * @param ciudad2 Segundo punto.
 * @return La distancia euclidiana entre los dos puntos.
 */
double distancia(Point ciudad1, Point ciudad2) {
	return sqrt((ciudad1.x - ciudad2.x) * (ciudad1.x - ciudad2.x) +
	            (ciudad1.y - ciudad2.y) * (ciudad1.y - ciudad2.y));
}
double totalDistance(const vector<Point> &points) {
	double total = 0.0;
	cout << endl;
	for (int i = 0; i < points.size() - 1; ++i) {
		total += distancia(points[i], points[i + 1]);
	}
	total += distancia(points[points.size() - 1], points[0]);
	return total;
}
struct PointComp {
	bool operator()(const Point &a, const Point &b) const {
		if (a.x == b.x) {
			// Si las coordenadas x son iguales, ordenamos por y
			return a.y < b.y;
		}
		// Ordenamos por x
		return a.x < b.x;
	}
};

Point closestPoint(Point point, set<Point, PointComp> v) {
	int min_distance = numeric_limits<int>::max();
	Point res;
	for (auto it : v) {
		int dist = distancia(it, point);
		if (dist < min_distance) {
			min_distance = dist;
			res = it;
		}
	}
	return res;
}

vector<Point> TSP_greedy(set<Point, PointComp> &points, Point start) {
	vector<Point> result;
	result.push_back(start);
	points.erase(start);
	while (!points.empty()) {
		Point p = closestPoint(result[result.size() - 1], points);
		result.push_back(p);
		points.erase(p);
	}
	return result;
}

// @brief La primera función de cota inferior.
// Vemos que la cota inferior es la distancia del ciclo actual, mas la
// multiplicacion del arco con menor peso por el numero de ciudades que quedan
// por visitar
double cota_local_1(const vector<int> &ciclo_actual, int nueva_ciudad,
                    double distancia_nueva,
                    const vector<vector<double>> &distancias,
                    double arco_menor_peso) {
	return distancia_nueva +
	       (distancias.size() - ciclo_actual.size() - 1) * arco_menor_peso;
}

double cota_local_2(const vector<int> &ciclo_actual, int nueva_ciudad,
                    double distancia_nueva,
                    const vector<vector<double>> &distancias,
                    double arco_menor_peso) {
    double bound = distancia_nueva;
    set<int> visitadas(ciclo_actual.begin(), ciclo_actual.end());
    for (int i = 0; i < distancias.size(); ++i) {
        if (visitadas.find(i) == visitadas.end()) {
            double min_cost = numeric_limits<double>::max();
            for (int j = 0; j < distancias.size(); ++j) {
                if (i != j && visitadas.find(j) == visitadas.end()) {
                    if (distancias[i][j] < min_cost) {
                        min_cost = distancias[i][j];
                    }
                }
            }
            if (min_cost < numeric_limits<double>::max()) {
                bound += min_cost;
            }
        }
    }
    return bound;
}
                    
double aristas_sumadas(int indice, const vector<vector<double>> &distancias){
	vector<double> ordenado = distancias[indice];
	sort(ordenado.begin(), ordenado.end());
	return (double)(ordenado[0] + ordenado[1])/2.0;
}

double cota_local_3(const vector<int> &ciclo_actual, int nueva_ciudad,
                    double distancia_nueva,
                    const vector<vector<double>> &distancias,
                    double arco_menor_peso) {
                    
                    double distancia_local = 0;
                    for(int i = 0; i < ciclo_actual.size(); i++){
                    	if(find(ciclo_actual.begin(), ciclo_actual.end(), i) == ciclo_actual.end()){
                    		distancia_local += aristas_sumadas(i, distancias);
                    	}
                    }
                    return distancia_nueva + distancia_local;
              }

/**
 * @brief Realiza el algoritmo de backtracking.
 * @param ciclo_actual Vector que contiene el ciclo actual.
 * @param distancia_actual Distancia actual del ciclo.
 * @param mejor_ciclo Vector que contendrá el mejor ciclo encontrado.
 * @param mejor_distancia Mejor distancia encontrada.
 * @param distancias Matriz de distancias entre las ciudades.
 */
void backtracking(vector<int> &ciclo_actual, double distancia_actual,
                  vector<int> &mejor_ciclo, double &mejor_distancia,
                  vector<vector<double>> &distancias, double arco_menor_peso) {
                  nodos++;
	int n = ciclo_actual.size();
	int ciudades = distancias.size();
	if (n == ciudades) { 
		distancia_actual +=
		    distancias[ciclo_actual.back()][ciclo_actual.front()];
		if (distancia_actual < mejor_distancia) {
			mejor_distancia = distancia_actual;
			mejor_ciclo = ciclo_actual;
		}
	} else {
		for (int ciudad = 0; ciudad < ciudades; ++ciudad) {
			if (find(ciclo_actual.begin(), ciclo_actual.end(), ciudad) ==
			    ciclo_actual.end()) {
				double nueva_distancia =
				    distancia_actual +
				    (ciclo_actual.empty()
				         ? 0
				         : distancias[ciclo_actual.back()][ciudad]);

				// En caso de que la cota local (inferior) sea superior a la
				// cota global (superior) no sirve de nada considerar ese caso,
				// asi que lo omitimos
				if (cota_local_3(ciclo_actual, ciudad, nueva_distancia,
				                 distancias,
				                 arco_menor_peso) < mejor_distancia) {
					ciclo_actual.push_back(ciudad);
					backtracking(ciclo_actual, nueva_distancia, mejor_ciclo,
					             mejor_distancia, distancias, arco_menor_peso);
					ciclo_actual.pop_back();
				}
			}
		}
	}
}

/**
 * @brief Encuentra el ciclo hamiltoniano más corto dado un conjunto de
 * ciudades.
 * @param ciudades Vector que contiene las coordenadas de las ciudades.
 * @return Un par que contiene el mejor ciclo encontrado y su longitud.
 */

pair<vector<int>, double> TSP_backtracking(vector<Point> &ciudades) {
	
	int n = ciudades.size();
	vector<vector<double>> distancias(n, vector<double>(n, 0));
	double min_peso = numeric_limits<double>::infinity();
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			distancias[j][i] = distancias[i][j] =
			    distancia(ciudades[i], ciudades[j]);
			if (distancias[i][j] < min_peso) {
				min_peso = distancias[i][j];
			}
		}
	}
	set<Point, PointComp> aux(ciudades.begin(), ciudades.end());

	// Se busca solucion greedy
	auto greedy_sol = TSP_greedy(aux, ciudades[0]);
	double mejor_distancia = totalDistance(greedy_sol);
	vector<int> mejor_ciclo;
	for (auto p : greedy_sol) {
		for (int i = 0; i < greedy_sol.size(); i++) {
			if (ciudades[i].x == p.x && ciudades[i].y == p.y) {
				mejor_ciclo.push_back(i);
			}
		}
	}
	vector<int> ciclo_actual;
	backtracking(ciclo_actual, 0, mejor_ciclo, mejor_distancia, distancias,
	             min_peso);
	return make_pair(mejor_ciclo, mejor_distancia);
}

vector<Point> TSPExact(vector<Point> &cities, int starting_index) {
	int n = cities.size();

	vector<Point> result;
	vector<int> min_order;
	result.reserve(n);

	// store all vertex apart from source vertex
	vector<int> vertex;
	for (int i = 0; i < n; i++)
		if (i != starting_index)
			vertex.push_back(i);

	double min_path = numeric_limits<double>::max();
	do {
		double current_pathweight = 0;
		int k = starting_index;
		for (int i = 0; i < n - 1; i++) {
			current_pathweight += distancia(cities[k], cities[vertex[i]]);
			k = vertex[i];
		}
		current_pathweight += distancia(cities[k], cities[starting_index]);
		if (current_pathweight < min_path) {
			min_path = current_pathweight;
			min_order = vertex;
		}
	} while (next_permutation(vertex.begin(), vertex.end()));

	result.push_back(cities[starting_index]);
	for (auto num : min_order)
		result.push_back(cities[num]);

	return result;
}

/**
 * @brief Crea un conjunto de puntos aleatorios con coordenadas x y y.
 * @param n Número de puntos a crear.
 * @return Vector que contiene los puntos aleatorios generados.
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
 * @brief Guarda las coordenadas de las ciudades en un archivo CSV.
 * @param ciudades Vector que contiene las coordenadas de las ciudades.
 * @param nombre_archivo Nombre del archivo CSV donde se guardarán las
 * coordenadas.
 */
void guardar_puntos(const vector<Point> &ciudades,
                    const string &nombre_archivo) {
	ofstream archivo(nombre_archivo);
	if (archivo.is_open()) {
		for (const auto &ciudad : ciudades) {
			archivo << ciudad.x << "," << ciudad.y << endl;
		}
		archivo.close();
	} else {
		cout << "No se pudo abrir el archivo." << endl;
	}
}

// double cotaSuperior(const vector<int>& ciclo_actual, const
// vector<vector<double>>& distancias); double cotaInferior(const vector<int>&
// ciclo_actual, const vector<vector<double>>& distancias);

int main(int argc, char *argv[]) {
	if (argc != 2) {
		cout << "Uso: " << argv[0] << " <numero_puntos>" << endl;
		return 1;
	}
	int numero_puntos = atoi(argv[1]);
	// int cota = atoi(argv[2]);
	vector<Point> ciudades = {{2,4}, {10,6}, {28,97}, {120,56}, 					{90,90}, {23,12} , {45,55}, {202,23}, 					{10,78}, {80,59}};//crear_puntos_aleatorios(numero_puntos);
	clock_t tantes = clock();
	auto resultado = TSP_backtracking(ciudades);
	clock_t tdespues = clock();

	cout << "Ciudades creadas: ";
	for (const auto &ciudad : ciudades)
	cout << "(" << ciudad.x << ", " << ciudad.y << ") ";
	cout << endl;
	cout << "Camino a seguir    : ";
	for (const auto &city_index : resultado.first)
	cout << "(" << ciudades[city_index].x << ", " << ciudades[city_index].y
	     << ") ";
	cout << endl;
	cout << "Costo total: " << resultado.second << endl;
	vector<Point> tour;
	for (const auto &city_index : resultado.first)
	tour.push_back(ciudades[city_index]);
	tour.push_back(ciudades[resultado.first.front()]);
	guardar_puntos(tour, "puntos.csv");
	cout << numero_puntos << "  " << (double)(tdespues - tantes) / CLOCKS_PER_SEC << endl;
	//cout << "Tiempor de factorial: "
	  //   << (double)(tdespues_fac - tantes_fac) / CLOCKS_PER_SEC << endl;
	  
	  cout<< endl << "NUMERO DE NODOS: " << nodos << endl;
	return 0;
}

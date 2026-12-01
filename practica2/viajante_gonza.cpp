#include <cmath>
#include <vector>
#include <iostream>
#include <chrono>
#include <limits>
#include <cstring>
#include <numeric>
#include <iomanip>
#include <fstream>
#include <algorithm>

using namespace std;

int UMBRAL = 8; 

class Point {

public:
    double x, y;

    Point() : x(0), y(0) {}

    Point(double x, double y) : x(x), y(y) {}

    double distanceToPoint(const Point &other) const {
        return sqrt(pow(other.x - x, 2) + pow(other.y - y, 2));
    }

	bool operator==(const Point &other) const {
        return (x == other.x) && (y == other.y);
    }

    friend ostream &operator<<(ostream &os, const Point &point) {
        os << "(" << point.x << "," << point.y << ")";
        return os;
    }
};

double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

double totalDistance(const vector<Point> &points) {
    double total = 0.0;
    for (int i = 0; i < points.size() - 1; ++i) {
        total += points[i].distanceToPoint(points[i + 1]);
    }
    total += points[points.size()-1].distanceToPoint(points[0]);
    return total;
}

double maxSpanX(const vector<Point> &points) {
	int max = numeric_limits<int>::min();
	int min = numeric_limits<int>::max(); 
	for (auto p: points) {
		if (p.x < min)
			min = p.x;
		if (p.x > max)
			max = p.x;
	} 
	return max-min;
}

double maxSpanY(const vector<Point> &points) {
	int max = numeric_limits<int>::min();
	int min = numeric_limits<int>::max(); 
	for (auto p: points) {
		if (p.y < min)
			min = p.y;
		if (p.y > max)
			max = p.y;
	} 
	return max-min;
}

// Función de comparación para ordenar los puntos
bool comparePointsHor(const Point &a, const Point &b) {
    if (a.x == b.x) {
        // Si las coordenadas x son iguales, ordenamos por y
        return a.y < b.y;
    }
    // Ordenamos por x
    return a.x < b.x;
}

bool comparePointsVer(const Point &a, const Point &b) {
    if (a.y == b.y) {
        // Si las coordenadas y son iguales, ordenamos por x
        return a.x < b.x;
    }
    // Ordenamos por y
    return a.y < b.y;
}

// O(n!)
// @brief Calcula el camino mas corto para recorrer todos los puntos
// @param cities El conjunto de puntos que se van a recorrer
// @param starting_index El indice de la ciudad en la que se empieza el recorrido
vector<Point> TSPExact(vector<Point>& cities, int starting_index) {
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
        for (int i = 0; i < n-1; i++) {
            current_pathweight += distance(cities[k], cities[vertex[i]]);
            k = vertex[i];
        }
        current_pathweight += distance(cities[k], cities[starting_index]);
        if (current_pathweight < min_path) {
            min_path = current_pathweight;
            min_order = vertex;
        }
    } while (next_permutation(vertex.begin(), vertex.end()));

    result.push_back(cities[starting_index]);
    for (auto num: min_order)
	    result.push_back(cities[num]);

    return result;
}

int closestPoint(Point point, vector<Point> v) {
	int min_distance = numeric_limits<int>::max(); 
	int res= 0;
	for (int i = 0; i< v.size(); ++i) {
		int dist = distance(v[i], point); 
		if (dist<min_distance) {
			min_distance = dist;
			res = i;
		}

	}
	return res;
}

vector<Point> TSPDyV(vector<Point>& points, int start_index) {
	if (points.size() <= UMBRAL) {
        return TSPExact(points, start_index);
    }

    int mid = points.size() / 2;
    vector<Point> left(points.begin(), points.begin() + mid);
    vector<Point> right(points.begin() + mid, points.end());

    vector<Point> leftTour, rightTour, combinedTour;


	if (start_index < mid) {
	    leftTour = TSPDyV(left, start_index);
	    int start_index_right = closestPoint(leftTour.back(), right); 
	    cout << "Ultimo:" << leftTour.back() << endl;
	    cout << "Punto mas cercano: " << right[start_index_right] << endl;
	    rightTour = TSPDyV(right, start_index_right);
	    combinedTour = leftTour;
	    combinedTour.insert(combinedTour.end(), rightTour.begin(), rightTour.end());
	}
	else {
	    rightTour= TSPDyV(right, start_index - mid);
	    int start_index_left = closestPoint(rightTour.back(),left); 
	    cout << "Ultimo:" << rightTour.back() << endl;
	    cout << "Punto mas cercano: " << left[start_index_left] << endl;
	    leftTour = TSPDyV(left, start_index_left);
	    combinedTour = rightTour;
	    combinedTour.insert(combinedTour.end(), leftTour.begin(), leftTour.end());
	}

    return combinedTour;
}

vector<Point> TSP(vector<Point>& points, int start_index) {
	Point intial_point = points[start_index];
	cout << intial_point << endl;
	if (maxSpanX(points) < maxSpanY(points)){
		sort(points.begin(), points.end(), comparePointsVer);
	} else {
		sort(points.begin(), points.end(), comparePointsHor);
	}

	cout << "Puntos ordenados"<<endl;
    for (auto p: points)
	    cout << p << endl;
    cout << endl;

	int index = 0;
	for (index = 0; index < points.size(); ++index) {
		if (points[index] == intial_point)
			break;
	}
	cout << "indice inicio: ";
	cout << index << endl;

	return TSPDyV(points, index);
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////

int main(int argc, char* argv[]) {

    //vector<Point> cities = {{0, 0}, {10, 15}, {20, 30}, {30, 25}, { 40 , 9}, { 50, 3}, {60, 5}, {70, 20}, {80, 12}}; // Example cities
    vector<Point> cities = {{0,0}, {1,3},{0,2},{3,1},{0,4},{1,2},{4,4},{1,5},{2,2}, {0, 0.5}, {10, 15}, {20, 30}, {30, 25}, { 40 , 9}, { 50, 3}, {60, 5}, {70, 20}, {80, 12}};


    // vector<Point> cities = {{0, 0}, {10, 15}, {20, 30}, {5, 25}};
    auto path= TSP(cities, 9);

    cout << "Path of points traveled: " << endl << endl;
    for (int i = 0; i < path.size(); i++) {
        cout << path[i] << " ";
    }
    cout << path[0] << endl;

	return 0;
}


#include <cmath>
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
struct PointComp{
    bool operator()(const Point &a, const Point &b) const{
        if (a.x == b.x) {
            // Si las coordenadas x son iguales, ordenamos por y
            return a.y < b.y;
        }
        // Ordenamos por x
        return a.x < b.x;
    }
};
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

Point closestPoint(Point point, set<Point,PointComp> v) {
	int min_distance = numeric_limits<int>::max(); 
	Point res;
	for (auto it:v) {
		int dist = distance(it, point); 
		if (dist<min_distance) {
			min_distance = dist;
			res= it;
		}

	}
	return res;
}

vector<Point> TSP(set<Point,PointComp>& points, Point start) {
	vector<Point> result(points.begin(), points.end());
	result.push_back(*points.begin());
	return result;
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////

int main(int argc, char* argv[]) {

    //vector<Point> cities = {{0, 0}, {10, 15}, {20, 30}, {30, 25}, { 40 , 9}, { 50, 3}, {60, 5}, {70, 20}, {80, 12}}; // Example cities
    set<Point,PointComp> cities = {{0,0}, {10,3},{0,20},{30,10},{0,40},{15,20},{40,40},{20,5},{2,2}, {0, 55}, {10, 15}, {20, 30}, {30, 25}, { 40 , 9}, { 50, 3}, {60, 5}, {70, 20}, {80, 12}};

    // vector<Point> cities = {{0, 0}, {10, 15}, {20, 30}, {5, 25}};
    auto path= TSP(cities, {0,0});

    cout << "Path of points traveled: " << endl << endl;
    for (int i = 0; i < path.size(); i++) {
        cout << path[i] << " ";
    }

    cout << endl;
    cout << totalDistance(path) << endl;
	return 0;
}

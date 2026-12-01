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

private:
    double x, y;

public:
    Point(double x, double y) : x(x), y(y) {}

    double distanceToPoint(const Point &other) const {
        return sqrt(pow(other.x - x, 2) + pow(other.y - y, 2));
    }

    friend ostream &operator<<(ostream &os, const Point &point) {
        os << "(" << point.x << "," << point.y << ")";
        return os;
    }
};

double totalDistance(const vector<Point> &points, const vector<int> &order) {
    double total = 0.0;
    for (int i = 0; i < order.size() - 1; ++i) {
        total += points[order[i]].distanceToPoint(points[order[i + 1]]);
    }
    total += points[order.back()].distanceToPoint(points[order[0]]);
    return total;
}

// fuerza bruta
vector<Point> simpleSearchTSP(const vector<Point> &points) {
    vector<int> order(points.size());
    for (int i = 0; i < order.size(); ++i) {
        order[i] = i;
    }
    double minDistance = numeric_limits<double>::max();
    vector<int> minOrder;
    do {
        double dist = totalDistance(points, order);
        if (dist < minDistance) {
            minDistance = dist;
            minOrder = order;
        }
    } while (next_permutation(order.begin(), order.end()));
    vector<Point> result;
    for (size_t i = 0; i < minOrder.size(); ++i) 
        result.push_back(points[minOrder[i]]);
    return result;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

vector<Point> optimizePath(vector<Point> path) {
    bool improvement = true;

    while (improvement) {
        improvement = false;

        for (int i = 1; i < path.size() - 2; ++i) {
            for (int j = i + 2; j < path.size(); ++j) {

                double originalDistance = path[i - 1].distanceToPoint(path[i]) +
                                          path[j - 1].distanceToPoint(path[j]);
                double swappedDistance = path[i - 1].distanceToPoint(path[j - 1]) +
                                         path[i].distanceToPoint(path[j]);

                if (swappedDistance < originalDistance) {
                    reverse(path.begin() + i, path.begin() + j);
                    improvement = true;
                }
            }
        }
    }

    return path;
}


/**
 * @brief Calculates an approximate distance travelled with lower precision
 * but higher speed compared to best distance using the divide and conquer
 * approach.
 * 
 * @note The function uses global variable UMBRAL to determine when to use
 * brute force instead of divide and conquer. UMBRAL is set to 8 by default.
 * where it offers the best performance.
 * 
 * @param points 
 * @return vector<Point> 
 */

vector<Point> divideAndConquer(const vector<Point>& points) {
    if (points.size() <= UMBRAL) {
        return simpleSearchTSP(points);
    }

    int mid = points.size() / 2;
    vector<Point> left(points.begin(), points.begin() + mid);
    vector<Point> right(points.begin() + mid, points.end());

    vector<Point> leftTour = divideAndConquer(left);
    vector<Point> rightTour = divideAndConquer(right);

    vector<Point> combinedTour = leftTour;
    combinedTour.insert(combinedTour.end(), rightTour.begin(), rightTour.end());


    return optimizeTour(combinedTour);
}



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Uso: " << argv[0] << " <num ciudades>" << endl;
        return 1;
    }

    const int N = atoi(argv[1]);
    vector<Point> randomPoints;
    randomPoints.reserve(N);
    srand(time(NULL));

    for (int i = 0; i < N; ++i) {
        int x = rand() % 100 - 50;
        int y = rand() % 100 - 50;
        randomPoints.emplace_back(Point(x, y));
    }

    // Store the original tour
    vector<Point> originalTour = randomPoints;

    chrono::duration<double> elapsed;
    auto start = chrono::high_resolution_clock::now();
    vector<Point> optimizedTour = divideAndConquer(randomPoints);
    auto end = chrono::high_resolution_clock::now();
    elapsed = chrono::duration_cast<chrono::duration<double>>(end - start);

    // Print the original tour
    // cout << "Tour original:" << endl;
    // for (const Point& point : originalTour) {
    //     cout << point << " ";
    // }
    // cout << endl;

    // Print the optimized tour
    // cout << "Tour optimizado:" << endl;
    // for (const Point& point : optimizedTour) {
    //     cout << point << " ";
    // }
    // cout << endl;

    // Print the execution time
    cout << elapsed.count() << endl;

    // vector<Point> points = {
    //     Point(38.24, 20.42), Point(39.57, 26.15), Point(40.56, 25.32), Point(36.26, 23.12),
    //     Point(33.48, 10.54), Point(37.56, 12.19), Point(38.42, 13.11), Point(37.52, 20.44),
    //     Point(41.23, 9.10), Point(41.17, 13.05), Point(36.08, -5.21), Point(38.47, 15.13),
    //     Point(38.15, 15.35), Point(37.51, 15.17), Point(35.49, 14.32), Point(39.36, 19.56)};
    // vector<Point> order = divideAndConquer(points);
    // for (const auto &point : order)
    //     cout << point << " ";

    return 0;
}

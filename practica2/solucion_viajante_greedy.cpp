#include <iostream>
#include <vector>
#include <cmath>
#include <limits>

using namespace std;

class Point {
public:
    double x, y;
    Point(double x, double y) : x(x), y(y) {}
};

double distance(Point p1, Point p2) {
    if (p1.x != p2.x || p1.y != p2.y) {
        double result = sqrt(pow((p1.x - p2.x), 2) + pow((p1.y - p2.y), 2));
        result = round(result);
        return result;
    } else {
        return 0;
    }
}

vector<vector<int>> gen_distance_matrix(vector<Point>& points, int num_cities) {
    vector<vector<int>> matrix(num_cities, vector<int>(num_cities, 0));
    for (int i = 0; i < num_cities; ++i) {
        for (int j = 0; j < num_cities; ++j) {
            matrix[i][j] = distance(points[i], points[j]);
        }
    }
    return matrix;
}

double get_road_distance(vector<Point>& road) {
    double road_distance = 0;
    for (size_t i = 0; i < road.size() - 1; ++i) {
        road_distance += distance(road[i], road[i + 1]);
    }
    road_distance += distance(road[0], road[road.size() - 1]);
    return road_distance;
}

vector<Point> get_swap(vector<Point> road, int pos1, int pos2) {
    Point tmp = road[pos1];
    road[pos1] = road[pos2];
    road[pos2] = tmp;
    return road;
}

int get_min_row_element(vector<vector<int>>& matrix, int position) {
    int min_pos = 0;
    int starting_pos = 0;
    while (matrix[position][starting_pos] == 0 && starting_pos < matrix.size() - 1) {
        ++starting_pos;
    }
    if (starting_pos == matrix.size() - 1) {
        return -1;
    }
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

void clean_position(vector<vector<int>>& matrix, int pos) {
    for (size_t col = 0; col < matrix.size(); ++col) {
        matrix[pos][col] = -1;
    }
    for (size_t row = 0; row < matrix.size(); ++row) {
        matrix[row][pos] = -1;
    }
}

vector<int> get_best_solution_naive(vector<Point>& points) {
    vector<int> road_order;
    vector<int> order;
    vector<vector<int>> distance_matrix = gen_distance_matrix(points, points.size());
    int last_point = 0;
    road_order.push_back(last_point);
    order.push_back(0);
    while (road_order.size() < points.size()) {
        int best_position = get_min_row_element(distance_matrix, last_point);
        road_order.push_back(best_position);
        order.push_back(best_position);
        clean_position(distance_matrix, last_point);
        last_point = best_position;
    }
    return order;
}

int main() {
    vector<Point> points = {
        Point(22, 22), Point(36, 26), Point(21, 45), Point(45, 35), Point(55, 20),
        Point(33, 34), Point(50, 50), Point(55, 45), Point(26, 59), Point(40, 66),
        Point(55, 65), Point(35, 51), Point(62, 35), Point(62, 57), Point(62, 24),
        Point(21, 36), Point(33, 44), Point(9, 56), Point(62, 48), Point(66, 14),
        Point(44, 13), Point(26, 13), Point(11, 28), Point(7, 43), Point(17, 64),
        Point(41, 46), Point(55, 34), Point(35, 16), Point(52, 26), Point(43, 26),
        Point(31, 76), Point(22, 53), Point(26, 29), Point(50, 40), Point(55, 50),
        Point(54, 10), Point(60, 15), Point(47, 66), Point(30, 60), Point(30, 50),
        Point(12, 17), Point(15, 14), Point(16, 19), Point(21, 48), Point(50, 30),
        Point(51, 42), Point(50, 15), Point(48, 21), Point(12, 38), Point(15, 56),
        Point(29, 39), Point(54, 38), Point(55, 57), Point(67, 41), Point(10, 70),
        Point(6, 25), Point(65, 27), Point(40, 60), Point(70, 64), Point(64, 4),
        Point(36, 6), Point(30, 20), Point(20, 30), Point(15, 5), Point(50, 70),
        Point(57, 72), Point(45, 42), Point(38, 33), Point(50, 4), Point(66, 8),
        Point(59, 5), Point(35, 60), Point(27, 24), Point(40, 20), Point(40, 37),
        Point(40, 40)
    };

    vector<int> order = get_best_solution_naive(points);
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

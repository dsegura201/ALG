#include <iostream>
#include <vector>

using namespace std;

// Cuadrantes:
//   +---+---+
//   | 1 | 2 |
//   +---+---+
//   | 3 | 4 |
//   +---+---+

int cuadrante(int n, int i, int j){
	if (i < n/2 && j<n/2){
		return 1;
	} else if (i < n/2 && j>= n/2) {
		return 2;
	} else if (i >= n/2 && j < n/2) {
		return 3;
	} else {
		return 4;
	}

}

void enlosar_aux(int row, int col, int n, int i_sum, int j_sum, int id_sumidero, int id_baldosa, vector<vector<int>> &matriz) {

	if (n == 2) {
		for (int i = row; i < row+n; ++i){
			for (int j = col; j < col+n; j++){
				matriz[i][j] = id_sumidero;
			}
		}
		matriz[i_sum][j_sum] = id_sumidero; 
	} else {
	}
}

vector<vector<int>> enlosar (int n, int i, int j) {
	vector<vector<int>> matriz(n, vector<int>(n, 0));
	enlosar_aux(0,0,n,i,j, 0, 1, matriz);
	return matriz;
}

void print_matrix(vector<vector<int>> matriz) {
	for (auto row: matriz){
		for (auto num: row) {
			cout << num << "\t";
		}
		cout << endl;
	}
}




int main() {

	auto matriz = enlosar(2, 1, 0);
	print_matrix(matriz);


	return 0;
}

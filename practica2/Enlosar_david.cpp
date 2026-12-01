#include <iostream>
#include <vector>

using namespace std;

void enlosar(vector<vector<int>>& matrix, int n, int i_sumidero, int j_sumidero, int id_sumidero, int id_baldosa) {
    // Caso base: cuando n es 2
    if (n == 2) {
        matrix[i_sumidero][j_sumidero] = id_sumidero;
        
        for (int i = 0; i < 2; ++i) {
            for (int j = 0; j < 2; ++j) {
                if (!(i == i_sumidero && j == j_sumidero)) {
                    matrix[i][j] = id_baldosa;
                }
            }
        }
    } else {
        int i_centro = n / 2;
        int j_centro = n / 2;

        matrix[i_centro][j_centro] = id_baldosa;
        matrix[i_centro - 1][j_centro] = id_baldosa;
        matrix[i_centro][j_centro - 1] = id_baldosa;

        int new_id_baldosa = id_baldosa + 1;

        enlosar(matrix, n / 2, i_centro, j_centro, id_baldosa, new_id_baldosa);
        enlosar(matrix, n / 2, i_centro, j_centro - 1, id_baldosa, new_id_baldosa);
        enlosar(matrix, n / 2, i_centro - 1, j_centro, id_baldosa, new_id_baldosa);

        matrix[i_sumidero][j_sumidero] = id_sumidero;
    }
}

int main() {
    int n = 4; 
    int i_sumidero = 0;
    int j_sumidero = 0;
    vector<vector<int>> matrix(n, vector<int>(n, 0)); 
    enlosar(matrix, n, i_sumidero, j_sumidero, 0, 1);
    cout << "Matriz resultante:" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) 
            cout << matrix[i][j] << " ";
        cout << endl;
    return 0;
}.

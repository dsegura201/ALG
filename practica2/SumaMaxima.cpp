
#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <climits>
#include <cassert>
using namespace std;

//    3   -2  4   12  1   8   -4 

// 3    -2    4

int sumaMaxCuadratico(int *v, int n) {
	int sumaMax = INT_MIN;
	int sumaLocal = 0;

	for (int i = 0; i < n - 1; ++i) {
		sumaLocal = 0;
		for (int j = i + 1; j < n; ++j) {
			sumaLocal += v[j];
			sumaMax = max(sumaLocal, sumaMax);
		}
	}
	return sumaMax;
}

int kadane(int *A, int N) {
    int maximo_total = A[0];
    int maximo_actual = A[0];

    for (int i = 1; i < N; i++) {
        maximo_actual = max(A[i], maximo_actual + A[i]);
        if (maximo_actual > maximo_total) {
            maximo_total = maximo_actual;
        }
    }
    return maximo_total;
}

struct info{
    int  max_izq;
    int  max_dch;
    int  sum;
    int  max_sub;
};

// 5 6 -1 1 1 -5 9 1 -5 -2 
info SumaMaxO (int *v, int inicio, int final){
    info result, d1, d2;
    if (inicio==final){
        result.max_izq = v[inicio];
        result.max_dch = v[inicio];
        result.sum = v[inicio];
        result.max_sub = v[inicio];
        return (result);
    }

    int mid = (final+inicio)/2;
    (d1)=SumaMaxO(v, inicio, mid);
    (d2)=SumaMaxO(v, mid+1, final);
    
    result.max_izq = max(d1.max_izq, d1.sum+d2.max_izq);
    result.max_dch = max(d2.max_dch, d2.sum+d1.max_dch);
    result.sum = d1.sum + d2.sum;
    int max_cross = d1.max_dch + d2.max_izq;
    result.max_sub = max(max(max_cross, d1.max_sub), d2.max_sub);
    return (result);
}
int sumaMaxima(int *v, int inicio, int final){
    return SumaMaxO(v, inicio, final).max_sub;
}
int main(int argc, char* argv[]){
    int n = atoi(argv[1]);
    
	int *v = new int[n];
    
    int semilla = atoi(argv[2]);
    srandom(semilla);

   	for (int i = 0; i < n; i++)
    	v[i] = random() % 10 -(random()%10);

    //cout << "Kadane: " << kadane(v,n) << endl ;
    clock_t tantes = clock();
	int b = sumaMaxima(v, 0, n-1);
	// int a = sumaMaxCuadratico(v, n);
	// cout << "Cuadratico: " sumaMaxCuadratico(v, n) << endl;
	clock_t tdespues = clock();


	cout << n << " "<< (double)(tdespues-tantes)/ CLOCKS_PER_SEC <<endl;

   
   
    delete [] v;
    return 0;
}

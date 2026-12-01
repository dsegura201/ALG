/**
   @file Cálculo de la sucesión de Fibonacci
*/

   
#include <iostream>
using namespace std;
#include <ctime>


/**
   @brief Calcula el término n-ésimo de la sucesión de Fibonacci.

   @param n: número de orden del término buscado. n >= 1.

   @return: término n-ésimo de la sucesión de Fibonacci.
*/
int fibo(int n)
{
  if (n < 2)
    return 1;
  else
    return fibo(n-1) + fibo(n-2);
}


int main(int argc, char *argv[])
{

	clock_t tantes, tdespues;


  int n;
  int f;
 
  n = atoi(argv[1]);

	tantes = clock();
  f = fibo(n);
  tdespues = clock();

	cout << n << "\t" << ((double)(tdespues-tantes)) / CLOCKS_PER_SEC<< endl;

  return 0;
}

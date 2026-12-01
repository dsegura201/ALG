#include<iostream>
#include<vector>

using namespace std;


//  1        2
//  
//  3        4
int Cuadrante(int x, int y, int n){
    if(x < n/2 && y < n/2){
        return 1;
    }else if(x < n/2 && y >= n/2){
        return 2;
    }else if(x >= n/2 && y < n/2){
        return 3;
    }
    return 4;
}

// void Enlosar(vector<vector<int>> &result,int n, int i_sumidero, int j_sumidero,int fila, int col, int id_sumidero, int &id_baldosa){
//     if(n == 2){
//        for(int i = 0; i < 2; i++)
//             for(int j = 0; j < 2; j++)
//                 result[fila+i][col+j] = id_baldosa;
//        result[fila+i_sumidero][col+j_sumidero] = id_sumidero;
//        id_baldosa++;
//     }
//     else{

    //// SUSTITUIR 1 por n/2 -1
//         int cuadrante = Cuadrante(i_sumidero, j_sumidero, n);
//         int id_sumideroAuxiliar = -1;
//         if(cuadrante==1){
//             Enlosar(result, n/2,i_sumidero, j_sumidero,0,0,0,id_baldosa);  // 1 cuadrado
//             Enlosar(result, n/2, 0, 1,n/2,0,id_sumideroAuxiliar,id_baldosa); // 3 cuadrado
//             Enlosar(result, n/2,1,0,0,n/2,id_sumideroAuxiliar,id_baldosa); // 2 cuadrado
//             Enlosar(result, n/2, 0, 0,n/2,n/2,id_sumideroAuxiliar,id_baldosa); // 4 cuadrado
//         }else if(cuadrante == 2){
//             Enlosar(result, n/2,1, 1,0,0,id_sumideroAuxiliar,id_baldosa);
//             Enlosar(result, n/2, 0, 1,n/2,0,id_sumideroAuxiliar,id_baldosa);
//             Enlosar(result, n/2,i_sumidero,j_sumidero - n/2,0,n/2,0,id_baldosa);
//             Enlosar(result, n/2, 0, 0,n/2,n/2,id_sumideroAuxiliar,id_baldosa);
//         }
//         else if(cuadrante == 3){
//             Enlosar(result, n/2,1, 1,0,0,id_sumideroAuxiliar,id_baldosa);
//             Enlosar(result, n/2, i_sumidero - n/2, j_sumidero,n/2,0,0,id_baldosa);
//             Enlosar(result, n/2,1,0,0,n/2,id_sumideroAuxiliar,id_baldosa);
//             Enlosar(result, n/2, 0, 0,n/2,n/2,id_sumideroAuxiliar,id_baldosa);
//         }else{
//             Enlosar(result, n/2,1, 1,0,0,id_sumideroAuxiliar,id_baldosa);
//             Enlosar(result, n/2, 0, 1,n/2,0,id_sumideroAuxiliar,id_baldosa);
//             Enlosar(result, n/2,1,0,0,n/2,id_sumideroAuxiliar,id_baldosa);
//             Enlosar(result, n/2, i_sumidero - n/2, j_sumidero - n/2,n/2,n/2,0,id_baldosa);
//         }



//     }
    
// }
void Enlosar(vector<vector<int>> &result,int n, int i_sumidero, int j_sumidero,int fila, int col, int id_sumidero, int &id_baldosa){
    if(n == 2){
       for(int i = 0; i < 2; i++)
            for(int j = 0; j < 2; j++)
                result[fila+i][col+j] = id_baldosa;
       result[fila+i_sumidero][col+j_sumidero] = id_sumidero;
       id_baldosa++;
       
    }
    else{
        int cuadrante = Cuadrante(i_sumidero, j_sumidero, n);
        int id_sumideroAuxiliar = -1;
    
        int i_sumidero1, j_sumidero1,fila1,columna1,id_sumidero1;
        int i_sumidero2, j_sumidero2,fila2,columna2, id_sumidero2;
        int i_sumidero3, j_sumidero3,fila3,columna3, id_sumidero3;
        int i_sumidero4, j_sumidero4,fila4,columna4, id_sumidero4;
        if(cuadrante==1){
            i_sumidero1 = i_sumidero;
            j_sumidero1 = j_sumidero;
            fila1 = 0;
            columna1 = 0;
            id_sumidero1 = 0;
            i_sumidero2 = n/2 -1;
            j_sumidero2 = 0;
            fila2 = 0;
            columna2 = n/2;
            id_sumidero2 = id_baldosa;

            i_sumidero3 = 0;
            j_sumidero3 = n/2 -1;
            fila3 = n/2;
            columna3 = 0;
            id_sumidero3 = id_baldosa;

            i_sumidero4 = 0;
            j_sumidero4 = 0;
            fila4 = n/2;
            columna4 = n/2;
            id_sumidero4 = id_baldosa;
        }else if(cuadrante == 2){
            i_sumidero1 = n/2 -1;
            j_sumidero1 = n/2-1;
            fila1 = 0;
            columna1 = 0;
            
            id_sumidero1 =id_baldosa;
            
            i_sumidero2 = i_sumidero;
            j_sumidero2 = j_sumidero -n/2;
            fila2 = 0;
            columna2 = n/2;
            id_sumidero2 = 0;

            i_sumidero3 = 0;
            j_sumidero3 = n/2 -1;
            fila3 = n/2;
            columna3 = 0;
            id_sumidero3 = id_baldosa;

            i_sumidero4 = 0;
            j_sumidero4 = 0;
            fila4 = n/2;
            columna4 = n/2;
            id_sumidero4 = id_baldosa;
        }
        else if(cuadrante == 3){
            i_sumidero1 = n/2 -1;
            j_sumidero1 = n/2-1;
            fila1 = 0;
            columna1 = 0;
          
            
            id_sumidero1 = id_baldosa;
            i_sumidero2 = n/2 - 1;
            j_sumidero2 = 0;
            fila2 = 0;
            columna2 = n/2;
            id_sumidero2 = id_baldosa ;

            i_sumidero3 = i_sumidero - n/2;
            j_sumidero3 = j_sumidero;
            fila3 = n/2;
            columna3 = 0;
            id_sumidero3 = 0;

            i_sumidero4 = 0;
            j_sumidero4 = 0;
            fila4 = n/2;
            columna4 = n/2;
            id_sumidero4 = id_baldosa ;
        }else{
            i_sumidero1 = n/2 -1;
            j_sumidero1 = n/2-1;
            fila1 = 0;
            columna1 = 0;
            
            id_sumidero1 = id_baldosa;
            
            i_sumidero2 = n/2 - 1;
            j_sumidero2 = 0;
            fila2 = 0;
            columna2 = n/2;
            id_sumidero2 = id_baldosa;

            i_sumidero3 = 0;
            j_sumidero3 = n/2-1;
            fila3 = n/2;
            columna3 = 0;
            id_sumidero3 = id_baldosa; 

            i_sumidero4 = i_sumidero - n/2;
            j_sumidero4 = j_sumidero - n/2;
            fila4 = n/2;
            columna4 = n/2;
            id_sumidero4 = 0;          
        }
        fila1 += fila;
        fila2 += fila;
        fila3 += fila;
        fila4 += fila;
        columna1 += col;
        columna2 += col;
        columna3 += col;
        columna4 += col;
    
        
        
        id_baldosa++;
    
        Enlosar(result, n/2,i_sumidero1, j_sumidero1,fila1,columna1,id_sumidero1,id_baldosa);
        Enlosar(result, n/2,i_sumidero2, j_sumidero2,fila2,columna2,id_sumidero2,id_baldosa);
        Enlosar(result, n/2,i_sumidero3, j_sumidero3,fila3,columna3,id_sumidero3,id_baldosa);
        Enlosar(result, n/2,i_sumidero4, j_sumidero4,fila4,columna4,id_sumidero4,id_baldosa);
    }
    
}

vector<vector<int>> EnlosarFinal(int n, int i_sumidero, int j_sumidero){
    vector<vector<int>> result(n,vector<int>(n,9));
    int id_baldosa = 1;
    Enlosar(result,n,i_sumidero,j_sumidero,0,0,0,id_baldosa);
    result[i_sumidero][j_sumidero] = 0;
    return result;
}

void print(vector<vector<int>> result){
    for(auto num:result){
        for(auto i:num){
            cout << i << "\t";
        }
        cout << endl;
    }
}


int main(int argc, char *argv[]){
    int n = atoi(argv[3]);
    int id_baldosa = 1;
    int sum_i, sum_j;
    sum_i = atoi(argv[1]);
    sum_j = atoi(argv[2]);
    int aux = 0;
    vector<vector<int>> result(n,vector<int>(n,9));
    result = EnlosarFinal(n,sum_i,sum_j);
    print(result);
    return 0;
}
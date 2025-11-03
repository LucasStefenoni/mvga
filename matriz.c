#include <stdio.h>
#include <stdlib.h>

void escalonar(double* *matriz, int n, int m){
    double fator, pivo;
    for(int i = 0; i < n; i++){
        if(i >= m){
            for(int j = 0; j < n; j++) matriz[i][j] = 0;
        }
        if(matriz[i][i] == 0) continue;
        pivo = 1/matriz[i][i];
        for(int j = 0; j < n; j++){
            matriz[j][i] = matriz[j][i] * pivo;
        }
        for(int j = 0; j < n; j++){
            if(j == i) continue;
            fator = matriz[j][i];
            if(!fator) continue;
            for(int k = 0; k < m; k++) 
                matriz[j][k] = matriz[j][k] - fator * matriz[i][k];
        }
    }

    //Ver linhas de 0
    for(int i = 0; i < n; i++){
        int zero = 1;
        for(int j = 0; j < m; j++){
            if(matriz[i][j] != 0){
                zero = 0;
                break;
            }
        }
        if(zero){
            for(int k = i; k < n - 1; k++){
                for(int l = 0; l < m; l++){
                    matriz[k][l] = matriz[k + 1][l];
                }
            }
            for(int l = 0; l < m; l++){
                matriz[n - 1][l] = 0;
            }
            i--;
            n--;
        }
    }
}

double determinante2(double a, double b, double c, double d){
    return (a * d) - (b * c);

}

double determinante(double* *matriz, int n){
    if(n == 2) return determinante2(matriz[0][0], matriz[0][1], matriz[1][0], matriz[1][1]);

    double* *matrixAux = (double**)malloc(sizeof(double*)*(n-1));

    for(int i = 0; i < n - 1; i++){
        matrixAux[i] = (double*)malloc(sizeof(double)*(n-1));
    }
    double sum = 0;
    for(int i = 0; i < n; i++){
       for(int j = 0; j < n; j++){
            if(j != i){
                for(int k = 1; k < n; k++){
                    if(j < i) matrixAux[k-1][j] = matriz[k][j];
                    else matrixAux[k-1][j-1] = matriz[k][j];
                }
                
            }
       }
       double sinal = (i % 2 == 0) ? 1.0 : -1.0; 
        sum += sinal * matriz[0][i] * determinante(matrixAux, n - 1);
    }
    for(int i = 0; i < n - 1; i++){
        free(matrixAux[i]);
    }
    free(matrixAux);
    return sum;
}
int main() {
    int rep, n, m;
    rep = 1;
    while (rep) {
        printf("Tamanho da matriz (n m): ");
        scanf("%d %d", &n, &m);
        double* *matriz = (double**)malloc(sizeof(double*)*n);
        for (int i = 0; i < n; i++) {
            matriz[i] = (double*)malloc(sizeof(double)*m);
        }
        printf("Elementos da matriz:\n");
        for (int i = 0; i < n; i++)
            for(int j = 0; j < m; j++)
                scanf("%lf", &matriz[i][j]);

        printf("Matriz lida:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                printf("%.2lf ", matriz[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        if(n == m) printf("Determinante: %.2lf\n\n", determinante(matriz, n));
        escalonar(matriz, n, m);
        
        printf("Matriz Escalonada:\n");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                printf("%.2lf ", matriz[i][j]);
            }
            printf("\n");
        }

    printf("\n");
    printf("Deseja repetir? (1-sim/0-não): ");
    for(int i = 0; i < n; i++) {
        free(matriz[i]);
    }
    free(matriz);
    scanf("%d", &rep);
    }

    return 0;
}
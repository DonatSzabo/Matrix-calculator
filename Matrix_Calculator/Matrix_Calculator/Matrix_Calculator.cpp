
/*
Maticová kalkulačka
Szabó Donát, Oliver Synak
*/


#include <stdio.h>
#define MAX 5

int matrices[3][MAX][MAX];  
int rows[MAX], cols[MAX];

FILE *fptr;


void ReadMatrix(int i) {


    int r, s;
    printf("Zadajte pocet riadkov a stlpcov pre maticu %d: ", i + 1);
    scanf_s("%d %d", &r, &s);



    if (r > MAX || s > MAX) {
        printf("Maximalna velkost matice je %d x %d \n", MAX, MAX);
        return;
    }

    rows[i] = r;
    cols[i] = s;

    printf("Zadajte prvky matice %d (%dx%d):\n", i + 1, r, s);
    for (int riadok = 0; riadok < r; riadok++) {
        for (int stlpec = 0; stlpec < s; stlpec++) {
            scanf_s("%d", &matrices[i][riadok][stlpec]);
        }
    }

}

void addMatrix() {
    int r = rows[0];
    int s = cols[0];

    if (r != rows[1] || s != cols[1]) {
        printf("Matice nemaju rovnaky rozmer!\n");
        return;
    }

    // Set result matrix size (matrix #2)
    rows[2] = r;
    cols[2] = s;

    // Add values
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < s; j++) {
            matrices[2][i][j] = matrices[0][i][j] + matrices[1][i][j];
        }
    }

    printf("Matice 1 a 2 boli scitane do matice 3.\n");
}


void subMatrix() {
    int r = rows[0];
    int s = cols[0];

    if (r != rows[1] || s != cols[1]) {
        printf("Matice nemaju rovnaky rozmer!\n");
        return;
    }

    // Set result matrix size (matrix #2)
    rows[2] = r;
    cols[2] = s;

    // Add values
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < s; j++) {
            matrices[2][i][j] = matrices[0][i][j] - matrices[1][i][j];
        }
    }

    printf("Matice 1 a 2 boli scitane do matice 3.\n");

}

void multMatrix() {
    int r0 = rows[0];
    int s0 = cols[0];
    int r1 = rows[1];
    int s1 = cols[1];

    if (s0 != r1) {
        printf("Nasobenie nie je mozne! Pocet stlpcov A sa nerovna poctu riadkov B.\n");
        return;
    }

    rows[2] = r0;
    cols[2] = s1;

    for (int i = 0; i < r0; i++) {
        for (int j = 0; j < s1; j++) {
            matrices[2][i][j] = 0;

            for (int k = 0; k < s0; k++) {
                matrices[2][i][j] += matrices[0][i][k] * matrices[1][k][j];
            }
        }
    }

    printf("Matice boli vynasobene do matice 3.\n");
}

void skamultMatrix(int x, int M) {
    
    int r = rows[M];
    int s = cols[M];

    rows[2] = r;
    cols[2] = s;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < s; j++) {
            matrices[2][i][j] = matrices[M][i][j] * x;
        }
    }

    printf("Matice boli vynasobene do matice 3.\n");
}

void PrintMatrix(int i, int matrices[3][MAX][MAX], int rows[MAX], int cols[MAX]) {
    // Výpis všetkých matíc
    printf("\nMatica %d (%dx%d):\n", i + 1, rows[i], cols[i]);
    for (int r = 0; r < rows[i]; r++) {
        for (int s = 0; s < cols[i]; s++) {
            printf("%d ", matrices[i][r][s]);
        }
        printf("\n");
    }

}

void detMatrix(int M) {
    if (rows[M] != cols[M]) {
        printf("Matica %d nie je stvorcova", M);
        return;
    }
    
    if (rows[M] >= 5) {
        printf("Matica %d je vacsie nez 4x4", M);
        return;
    }

    int n = rows[M];
    int det;

    switch (n) {

    case 1:
        det = matrices[M][0][0];
        break;
    case 2:
        det = (matrices[M][0][0] * matrices[M][1][1]) - (matrices[M][0][1] * matrices[M][1][0]);
        break; 
    case 3:
        det = (matrices[M][0][0] * matrices[M][1][1] * matrices[M][2][2] + matrices[M][0][1] * matrices[M][1][2] * matrices[M][2][0] + matrices[M][0][2] * matrices[M][1][0] * matrices[M][2][1]) - 
            (matrices[M][0][2] * matrices[M][1][1] * matrices[M][2][0] + matrices[M][0][1] * matrices[M][1][0] * matrices[M][2][2] + matrices[M][1][2] * matrices[M][2][1] * matrices[M][0][0]);
        break;

    }
    printf("Determinant matice %d je %d \n", M + 1, det);
}

void transMatrix(int M) {
    int r = rows[M];
    int s = cols[M];

    rows[2] = s;
    cols[2] = r;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < s; j++) {
            matrices[2][i][j] = matrices[M][j][i];
        }
    }
}

/*void printFile(int i, int matrices[2][MAX][MAX], int rows[MAX], int cols[MAX]) {

    // Open a file in writing mode
    fptr = fopen("C:\\Users\\prodejpocitac\\Desktop\\matice.txt", "a");
    fprintf(fptr,"\nMatica %d (%dx%d):\n", i + 1, rows[i], cols[i]);
    for (int r = 0; r < rows[i]; r++) {
        for (int s = 0; s < cols[i]; s++) {
            fprintf(fptr, "%d ", matrices[i][r][s]);
        }
        printf("\n");
    }
    fclose(fptr);
}*/

int main() {
    printf("------------------------------Matrix calculator------------------------------\n");


    for (int i = 0; i < 2; i++) {
        ReadMatrix(i);
    }

    for (int i = 0; i < 2; i++) {
        PrintMatrix(i, matrices, rows, cols);
        //printFile(2, matrices, rows, cols);

    }
    
    operacie:
    printf("Ake operacie chcete pouzivat: \n 1: + \n 2: - \n 3: * \n 4: *x \n 5: Determinant \n 6: Transpozicie \n 7: Exit \n");
    int op = 4;
    scanf("%d", &op);
    
    switch (op) {
    case 1:
        addMatrix();
        printf("Vysledok operacie: \n");
        PrintMatrix(2, matrices, rows, cols);
        //printFile(2, matrices, rows, cols);
        goto operacie;

    case 2:
        subMatrix();
        printf("Vysledok operacie: \n");
        PrintMatrix(2, matrices, rows, cols);
        //printFile(2, matrices, rows, cols);
        goto operacie;

    case 3:
        multMatrix();
        printf("Vysledok operacie: \n");
        PrintMatrix(2, matrices, rows, cols);
        //printFile(2, matrices, rows, cols);
        goto operacie;

    case 4:
        int x, M1;
        printf("Prosim zadajte x cislo, s ktorym chcete nasobit: \n");
        scanf("%d", &x);
        matrixchoice1:
        printf("Prosim zadajte ktory matice chcete nasobit: \n");
        scanf("%d", &M1);
        if (M1 >= 3 || M1<1) {
            printf("Prosim zadajte matice 1 alebo 2. \n");
            goto matrixchoice1;

        }
        skamultMatrix(x, M1 - 1);
        PrintMatrix(2, matrices, rows, cols);
        goto operacie;
    
    case 5:
        int M2;
        matrixchoice2:
        printf("Prosim zadajte od ktore matice chcete determinant: \n");
        scanf("%d", &M2);
        if (M2 >= 3 || M2 < 1) {
            printf("Prosim zadajte matice 1 alebo 2. \n");
            goto matrixchoice2;
        }
        detMatrix(M2 - 1);
        goto operacie;
    
    case 6:
        int M3;
    matrixchoice3:
        printf("Prosim zadajte ktory matice chcete transponovat: \n");
        scanf("%d", &M3);
        if (M3 >= 3 || M3 < 1) {
            printf("Prosim zadajte matice 1 alebo 2. \n");
            goto matrixchoice3;
        }
        transMatrix(M3 - 1);
        PrintMatrix(2, matrices, rows, cols);
        goto operacie;

    case 7:
        return 0;    

    }
    return 0;
}






















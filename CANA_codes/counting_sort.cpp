// ------------------------------------------------------------------------------------------------
// ---- Livro Algoritmos (de Cormen, Leiserson, Rivest, Stein) ------------------------------------
// ---- Algoritmos CountingSort e RadixSort (Capítulo 8) ------------------------------------------
// ------------------------------------------------------------------------------------------------
#include <iostream>
#include <fstream>
#include <cmath>   // pow
#include <ctime>   // time_t,time,difftime
using namespace std;


void CountingSort(int* A, int p, int r, int K);
void RadixSort(double* A, int p, int r, int d1, int d2);

void imprimir_vetor(int* vetor, int N, string filename);
void imprimir_vetor2(double* vetor, int N, string filename);


int main() {
    int i,j;


    // Cria um vetor
    int K = 10000;
    int N = 1000000;
    int* vetor = (int*) new int[N];
    srand (time(NULL));
    for (i=0;i<N;i++) vetor[i] = rand()%K;

    imprimir_vetor(vetor,N,"entrada.txt");

    CountingSort(vetor,0,N-1, K);

    cout << "Counting-Sort: Resultado no arquivo saida_counting.txt\n";
    imprimir_vetor(vetor ,N,"saida_counting.txt");
    free(vetor);



    N = 1000000;
    double* vetor2 = (double*) new double[N];
    srand (time(NULL));
    for (i=0;i<N;i++) vetor2[i] = (double) 1000*rand()/RAND_MAX + 0.000001*(rand()%10);

    imprimir_vetor2(vetor2,N,"entrada.txt");

    RadixSort(vetor2,0,N-1, -6,6);

    cout << "Radix-Sort: Resultado no arquivo saida_radix.txt\n";
    imprimir_vetor2(vetor2 ,N,"saida_radix.txt");
    delete[] vetor2;
    return 0;
}



// ------------------------------------------------------------------------------------------------
// ---- Algoritmo COUNTING-SORT -------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// --- Ordena um vetor A da posição p a r, supondo que A tenha só valores inteiros entre 0 e K
// ------------------------------------------------------------------------------------------------
void CountingSort(int* A, int p, int r, int K) {
    int i,j;
    int N = r-p+1;
    int* B = new int[N];
    int* C = new int[K+1];
    for (i=0; i<=K; i++) C[i] = 0;
    for (j=p; j<=r; j++) C[A[j]]++;
    for (i=1; i<=K; i++) C[i] = C[i]+C[i-1];
    for (j=r; j>=p; j--) B[--C[A[j]]] = A[j];
    for (j=p; j<=r; j++) A[j] = B[j-p];
    delete[] B;
    delete[] C;
}


// ------------------------------------------------------------------------------------------------
// ---- Algoritmo RADIX-SORT ----------------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
// --- Ordena um vetor A da posição p a r, considerando a ordem dos digitos d1 a d2
// --- d1 <= d2 representam as casas decimais ...,2,1,0,-1,-2,...
// ------------------------------------------------------------------------------------------------
// retorna o dígito d do numero real valor
int digito(double valor, int d) {
    double mult = pow(10,-d-1);
    valor *= mult;
    int dig = 10 * (valor - floor(valor));
    return dig;
}
void RadixSort(double* A, int p, int r, int d1, int d2) {
    int i,j,d;
    int N = r-p+1;
    int K = 9;
    double* B = new double[N];
    int* C = new int[K+1];

    for (d=d1; d<d2; d++) {
        for (i=0; i<=K; i++) C[i] = 0;
        for (j=p; j<=r; j++) C[digito(A[j],d)]++;
        for (i=1; i<=K; i++) C[i] = C[i]+C[i-1];
        for (j=r; j>=p; j--) B[--C[digito(A[j],d)]] = A[j];
        for (j=p; j<=r; j++) A[j] = B[j-p];
    }
    delete[] B;
    delete[] C;
}


// ------------------------------------------------------------------------------------------------
// ---- Imprimir vetor em arquivo -----------------------------------------------------------------
// ------------------------------------------------------------------------------------------------
void imprimir_vetor(int* vetor, int N, string filename) {
    if (filename=="") filename="saida.txt";
    ofstream arq;
    arq.open(filename.c_str());
    for (int i=0;i<N;i++) arq << vetor[i] << " ";
    arq.close();
}

void imprimir_vetor2(double* vetor, int N, string filename) {
    if (filename=="") filename="saida.txt";
    ofstream arq;
    arq.open(filename.c_str());
    for (int i=0;i<N;i++) arq << vetor[i] << " ";
    arq.close();
}

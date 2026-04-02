#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <chrono> // Biblioteca que proporciona herramientas para medir tiempo.
#include <vector> // Biblioteca para trabajar con vectores.
#include <string> //Biblioteca para gestionar strings.
#include <random> // Biblioteca para trabajar con números random.

using namespace std;

void inicializarMatrices(vector<float> &A, vector<float> &B, long n){
    //Inicia el generador principal.
    std::random_device rd;
    //Crea el generador principal de numeros aleatorios.
    std::mt19937 gen(rd());
    //Distribucion de numeros
    std::uniform_real_distribution<float> dist(0.0f, 100.0f);
    for (long i = 0; i < n*n; i++){
        A[i] = dist(gen);
        B[i] = dist(gen);
    }
}

void multiplicarMatrices(vector<float> &A, vector<float> &B, vector<float> &C, long n){
    for (long i = 0; i < n; i++){
        for (long k = 0; k < n; k++){
            for (long j = 0; j < n; j++){
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void sumatoriaMatriz(vector<float> &matriz, long &sumatoria, long n){
    for (long i = 0; i < n; i++){
        for (long j = 0; j < n; j++){
            sumatoria += matriz[i * n + j];
        }
    }
}

void mostrarEsquinas(vector<float> &matriz, string nombreM, long n){
    cout << "\nLas esquinas de la matriz " << nombreM << " son: \nEsquina superior izquierda = (" << matriz[0 * n+ 0] <<
    ")\nEsquina superior derecha = (" << matriz [0*n + (n-1)] <<
    ")\nEsquina inferior izquierda = (" << matriz[(n-1)*n+0] << 
    ")\nEsquina inferior derecha = (" << matriz[(n-1)*n + (n-1)] << ")\n";
}

int main(){
    // Pedimos el valor n para las matrices A y B.
    long n;
    do {
        cout << "Ingrese un valor de n para formar las matrices A y B: ";
        cin >> n;
        if (n <= 0) {
            cout << "Ingrese un valor n valido." << endl;
        }
    } while (n <= 0); 

    // Creamos la matriz con un vector dinámico. Se accede a M[i][j] como M(i * columnas + j)
    vector<float> matrizA(n*n);
    vector<float> matrizB(n*n);
    vector<float> matrizResultado(n*n, 0.0);

    inicializarMatrices(matrizA, matrizB, n);

    auto inicio_tiempo = chrono::high_resolution_clock::now();

    multiplicarMatrices(matrizA, matrizB, ref(matrizResultado), n);

    long sumatoria = 0;
    sumatoriaMatriz(ref(matrizResultado), ref(sumatoria), n);

    auto fin_tiempo = chrono::high_resolution_clock::now();

    mostrarEsquinas(ref(matrizA), "Matriz A",n);
    mostrarEsquinas(ref(matrizB), "Matriz B",n);
    mostrarEsquinas(ref(matrizResultado), "Matriz Resultado",n);

    cout << "\nSumatoria Total = " << sumatoria << endl;

    chrono::duration<double> tiempo_ejecucion = fin_tiempo - inicio_tiempo;

    cout << "\nTiempo de ejecucion = " << tiempo_ejecucion.count() << endl;

    return 0;
}
#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <chrono> // Biblioteca que proporciona herramientas para medir tiempo.
#include <vector> // Biblioteca para trabajar con vectores.
#include <string> //Biblioteca para gestionar strings.
#include <random> // Biblioteca para trabajar con números random.
#include <thread> // Biblioteca para trabajar con hilos.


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

void multiplicarMatrices(vector<float> &A, vector<float> &B, vector<float> &C, long n, long inicio_bloque, long fin_bloque){
    for (long i = inicio_bloque; i < fin_bloque; i++){
        for (long k = 0; k < n; k++){
            for (long j = 0; j < n; j++){
                C[i * n + j] += A[i * n + k] * B[k * n + j];
            }
        }
    }
}

void sumatoriaMatriz(vector<float> &matriz, double &sumatoria, long n, long inicio_bloque, long fin_bloque){
    sumatoria = 0.0;
    for (long i = inicio_bloque; i < fin_bloque; i++){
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
    int hilos;
    // Pedimos el valor n para las matrices A y B.
    long n;
    do {
        cout << "Ingrese un valor de n para formar las matrices A y B: ";
        cin >> n;
        if (n <= 0) {
            cout << "Ingrese un valor n valido." << endl;
        }
    } while (n <= 0);
    // Pedimos la cantidad de hilos que se desean usar.
    do {
        cout << "Ingrese la cantidad de hilos (numero positivo): ";
        cin >> hilos;
        if (hilos <= 0) {
            cout << "El numero de hilos debe ser positivo.";
        }
    } while (hilos <= 0);

    // Creamos la matriz con un vector dinámico. Se accede a M[i][j] como M(i * columnas + j)
    vector<float> matrizA(n*n);
    vector<float> matrizB(n*n);
    vector<float> matrizResultado(n*n, 0.0);

    inicializarMatrices(matrizA, matrizB, n);

    auto inicio_tiempo = chrono::high_resolution_clock::now();

    long long int bloque = n / hilos;
    vector<thread> vec_hilos_multiplicacion;
    vector<thread> vec_hilos_sumatoria;
    // Vector que guarda las sumas parciales de los hilos
    vector<double> sumas_parciales(hilos, 0.0);

    for (int i = 0; i < hilos; i++){
        long inicio_bloque = 0 + i*bloque;
        long fin_bloque = (i == hilos - 1) ? n : inicio_bloque + bloque;

        vec_hilos_multiplicacion.emplace_back(multiplicarMatrices, ref(matrizA), ref(matrizB), ref(matrizResultado), n, inicio_bloque, fin_bloque);
    }
    
    for (auto &t : vec_hilos_multiplicacion) {
        t.join();
    }

    for (int i = 0; i < hilos; i++){
        long inicio_bloque = 0 + i*bloque;
        long fin_bloque = (i == hilos - 1) ? n : inicio_bloque + bloque;

        vec_hilos_sumatoria.emplace_back(sumatoriaMatriz, ref(matrizResultado), ref(sumas_parciales[i]), n, inicio_bloque, fin_bloque);
    }

    for (auto &t : vec_hilos_sumatoria) {
        t.join();
    }

    //Sumo las sumatorias parciales de cada hilo
    double sumatoria = 0;
    for (int i = 0; i < hilos; i++){
        sumatoria += sumas_parciales[i];
    }

    auto fin_tiempo = chrono::high_resolution_clock::now();

    mostrarEsquinas(ref(matrizA), "Matriz A",n);
    mostrarEsquinas(ref(matrizB), "Matriz B",n);
    mostrarEsquinas(ref(matrizResultado), "Matriz Resultado",n);

    cout << "\nSumatoria Total = " << sumatoria << endl;

    chrono::duration<double> tiempo_ejecucion = fin_tiempo - inicio_tiempo;

    cout << "\nTiempo de ejecucion = " << tiempo_ejecucion.count() << endl;

    return 0;
}
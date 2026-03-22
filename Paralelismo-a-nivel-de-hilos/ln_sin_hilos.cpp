#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <cmath> // Biblioteca que proporciona funciones matemáticas.
#include <chrono> // Biblioteca que proporciona herramientas para medir tiempo
#include <iomanip> // Controlar la precisión de datos de salida

using namespace std; 

long double ln(long double x, long double tolerancia) {
    long double y = (x - 1) / (x + 1);
    long double suma = 0.0;
    long double termino;

    long long n = 1;
    while (n < tolerancia) {
        termino = pow (y, 2*n - 1) / (2*n - 1);
        suma += termino;
        n++;
    }

    return 2*suma;
}

int main(){
    long double x;
    const long double tolerancia = 1e8;

    do {
        cout << "Ingrese x mayor a 1e9: ";
        cin >> x;
        if (x < 1e9) {
            cout << "El número debe ser mayor a 1e9.\n";
        }
    } while (x < 1e9);
    
    auto inicio_tiempo = chrono::high_resolution_clock::now();

    long double resultado = ln(x, tolerancia);
    
    auto fin_tiempo = chrono::high_resolution_clock::now();

    chrono::duration<double> tiempo_ejecucion = fin_tiempo - inicio_tiempo;
    cout << fixed << setprecision(15);
    cout << "ln(x) = " << resultado << endl;
    cout << "Tiempo de ejecucion = " << tiempo_ejecucion.count() << endl;
    
    return 0;
}
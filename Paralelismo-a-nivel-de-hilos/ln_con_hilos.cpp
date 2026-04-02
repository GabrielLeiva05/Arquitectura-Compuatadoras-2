#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <cmath> // Biblioteca que proporciona funciones matemáticas.
#include <chrono> // Biblioteca que proporciona herramientas para medir tiempo.
#include <iomanip> // Controlar la precisión de datos de salida.
#include <thread> // Biblioteca para trabajar con hilos.
#include <vector> // Biblioteca para trabajar con vectores.

using namespace std;

void ln(long double x, long long inicio, long long fin, long double &resultado) {
    long double y = (x - 1) / (x + 1);
    long double suma = 0.0;

    for (long long i = inicio; i <= fin; i++){
        suma += pow(y, 2*i - 1) / (2*i - 1);
    }

    // Cada hilo escribe directamente su resultado parcial en resultado.
    resultado = suma;
}

int main(){
    long double x;
    const long double tolerancia = 1e8;

    // Creamos bloques para que cada hilo trabaje paralelamente en una parte diferente.
    long long bloque;
    int hilos;

    //Creamos un vector que almacene tipos thread para guardar los hilos.
    vector<thread> vec_hilos;

    do {
        cout << "Ingrese x mayor a 1e9: ";
        cin >> x;
        if (x < 1e9) {
            cout << "El número debe ser mayor a 1e9.\n";
        }
    } while (x < 1e9);

    do {
        cout << "Ingrese la cantidad de hilos (numero positivo): ";
        cin >> hilos;
        if (hilos <= 0) {
            cout << "El numero de hilos debe ser positivo.";
        }
    } while (hilos <= 0);

    bloque = tolerancia / hilos;

    //Creamos un vector que almacene los resultados parciales de cada hilo.
    vector<long double> resultados(hilos);

    auto inicio_tiempo = chrono::high_resolution_clock::now();

    //Bucle para asignar que bloque trabajará cada hilo
    for (int i = 0; i < hilos ; i++) {
        long long inicio = i * bloque + 1;
        long long fin = (i == hilos - 1) ? tolerancia : (i + 1) * bloque;

        //Creamos el hilo
        vec_hilos.emplace_back(ln, x, inicio, fin, ref(resultados[i]));
    }

    //Bucle para esperar a que los hilos terminen, es decir, que haya sincronizacion.
    for (auto &t : vec_hilos) {
        t.join();
    }

    // Calculamos el ln total sumando las partes parciales de cada hilo.
    long double resultado = 0.0;
    for (int i = 0; i < hilos; i++){
        resultado += resultados[i];
    }

    resultado *= 2;

    auto fin_tiempo = chrono::high_resolution_clock::now();

    chrono::duration<double> tiempo_ejecucion = fin_tiempo - inicio_tiempo;

    cout << fixed << setprecision(15);
    cout << "ln(x) = " << resultado << endl;
    cout << "Tiempo de ejecucion = " << tiempo_ejecucion.count() << endl;
    
    return 0;
}

#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <iomanip> // Controlar la precisión de datos de salida.
#include <chrono> // Biblioteca que proporciona herramientas para medir tiempo.
#include <vector> // Biblioteca para trabajar con vectores.
#include <cmath> // Biblioteca que proporciona funciones matemáticas.
#include <string> //Biblioteca para gestionar strings.
#include <thread> // Biblioteca para trabajar con hilos.
#include <mutex> // Protege datos compartidos de accesos simultaneos por multiples hilos
using namespace std;

bool verificar_primo(long long int numero){
    bool es_primo = true;
    long long int limite = sqrt(numero);
    for (long long int i = 2; i <= limite; i++){
        if (numero % i == 0){
            es_primo = false;
            return es_primo;
        }
    }
    return es_primo;
}

// Funcion que procesa un rango de numeros (bloque)
void procesar_bloque(long long int inicio, long long int fin, vector<long long int> &vec_primos, mutex &mtx){
    for (long long int i = inicio; i <= fin; i++){
        if (verificar_primo(i)){
            lock_guard<mutex> guard(mtx);
            vec_primos.emplace_back(i);
        }
    }
    return;
}

int main(){
    int hilos;
    long long int num_min_n= pow(10,7);
    vector<thread> vec_hilos;
    mutex mtx;

    // Variable para almacenar un número n.
    long long int n;

    do{ 
        cout << "Ingrese un numero n para registrar los numeros primos: " ;
        cin >> n;

        if (n < num_min_n){
            cout << "El numero ingresado debe ser mayor a 10^7" << endl;
        }

    } while (n < num_min_n);

    // Pedimos la cantidad de hilos que se desean usar.
    do {
        cout << "Ingrese la cantidad de hilos (numero positivo): ";
        cin >> hilos;
        if (hilos <= 0) {
            cout << "El numero de hilos debe ser positivo.";
        }
    } while (hilos <= 0);

    long long int bloque = (n - 2)/hilos;

    // Vector para almacenar los números primos
    vector<long long int> vec_primos;

    auto tiempo_inicio = chrono::high_resolution_clock::now();

    // Verifico los numeros primos
    for (int i = 0; i < hilos; i++){
        long long int inicio_bloque = 2 + i*bloque;
        long long int fin_bloque = (i == hilos - 1) ? n : inicio_bloque + bloque - 1;

        vec_hilos.emplace_back(procesar_bloque, inicio_bloque, fin_bloque, ref(vec_primos), ref(mtx));
    }
    
    for (auto &t : vec_hilos) {
        t.join();
    }

    auto tiempo_fin = chrono::high_resolution_clock::now();

    chrono::duration<double> tiempo_ejecucion = tiempo_fin - tiempo_inicio;

    long long int cantidad_primos = vec_primos.size();

    // Muestro por pantalla los ultimos 10 primos
    if (cantidad_primos >= 10){
        long long int i = cantidad_primos - 10;
        int j = 1;
        while (i < (cantidad_primos)){
            cout << "El ultimo numero primo " << j << " es: " << vec_primos[i] << endl;
            i++;
            j++;
        }
    }

    // Muestro por pantalla la cantidad de numeros primos
    cout << "La cantidad de numeros primos es: " << cantidad_primos << endl;

    // Muestro por pantalla el tiempo de ejecucion total
    cout << "TIempo de ejecucion: " << tiempo_ejecucion.count() << endl;

    return 0;
}
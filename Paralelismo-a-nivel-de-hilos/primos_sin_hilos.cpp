#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <iomanip> // Controlar la precisión de datos de salida.
#include <chrono> // Biblioteca que proporciona herramientas para medir tiempo.
#include <vector> // Biblioteca para trabajar con vectores.
#include <cmath> // Biblioteca que proporciona funciones matemáticas.
#include <string> //Biblioteca para gestionar strings.
using namespace std;

void verificar_primo(long long int numero, bool &es_primo){
    es_primo = true;
    long long int limite = sqrt(numero);
    for (long long int i = 2; i <= limite; i++){
        if (numero % i == 0){
            es_primo = false;
            return;
        }
    }
    return;
}

int main(){
    // Variable para almacenar un número n.
    long long int n;
    long long int num_min_n= pow(10,7);

    do{ 
        cout << "Ingrese un numero n para registrar los numeros primos: " ;
        cin >> n;

        if (n < num_min_n){
            cout << "El numero ingresado debe ser mayor a 10^7." << endl;
        }

    } while (n < num_min_n);

    // Vector para almacenar los números primos
    vector<long long int> vec_primos;

    auto tiempo_inicio = chrono::high_resolution_clock::now();

    // Verifico los numeros primos
    bool es_primo;
    for (long long int i = 2; i < n; i++){
        verificar_primo(i, ref(es_primo));
        if (es_primo){
            vec_primos.emplace_back(i);
        }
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
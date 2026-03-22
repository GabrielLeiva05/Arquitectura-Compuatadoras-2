#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <chrono> // Biblioteca que proporciona herramientas para medir tiempo.
#include <vector> // Biblioteca para trabajar con vectores.
#include <fstream> // Biblioteca para trabajar con archivos
#include <string> //Biblioteca para gestionar strings.
#include <map> //Biblioteca para usar diccionario.
#include <thread> // Biblioteca para trabajar con hilos.
#include <filesystem> // Biblioteca para gestionar directorios.
namespace fs = std::filesystem;

using namespace std;

vector<string> leer_patrones(string ruta_patrones) {
    vector<string> vec_patrones;
    string linea;
    ifstream archivo;
    int i = 0;
    archivo.open(ruta_patrones);

    if (archivo.is_open()){
        while (getline(archivo, linea)){
        vec_patrones.push_back(linea);
        i++;
        }
    } else {
        cout << "No se pudo abrir el archivo" ;
    }
    archivo.close();
    return vec_patrones;
}

void contar_ocurrencias(string patron, string ruta_texto, int indice ,vector<long> &resultados){
    ifstream archivo;
    string linea;
    archivo.open(ruta_texto);
    long ocurrencias;
    long posicion_ocurrencia;
    string texto;
    
    if (archivo.is_open()){
        getline(archivo, texto);
        ocurrencias = 0;
        posicion_ocurrencia = texto.find(patron, 0);
        // npos indica que ya no encontró más ocurrencias del patrón.
        while (posicion_ocurrencia != string::npos){
            ocurrencias++;
            posicion_ocurrencia = texto.find(patron, posicion_ocurrencia + 1);
        }
        // Si el patron no está en el diccionario lo crea, sino actualiza el valor.
        resultados[indice] = ocurrencias;
        }
    
    archivo.close();
}

int main(){
    // valores para funcion leer_patrones
    string ruta_patrones;
    do {
        cout << "Ingrese la ruta donde se encuentra \"patrones.txt\" ." << endl;
        cin >> ruta_patrones ;
        if (!fs::exists(ruta_patrones)){
            cout << "La ruta ingresada es invalida. ";
        }
    } while (!fs::exists(ruta_patrones));

    vector<string> patrones = leer_patrones(ruta_patrones);
    
    //valores para funcion contar_ocurrencias
    string ruta_texto;
    do {
        cout << "Ingrese la ruta donde se encuentra \"texto.txt\" ." << endl;
        cin >> ruta_texto ;
        if (!fs::exists(ruta_texto)){
            cout << "La ruta ingresada es invalida. ";
        }
    } while (!fs::exists(ruta_texto));

    auto tiempo_inicio = chrono::high_resolution_clock::now();
    
    // Creación de hilos
    int cant_hilos = 32;
    vector<thread> vec_hilos;
    vector<long> resultados(32);
    for (int i = 0; i < cant_hilos; i++){
        vec_hilos.emplace_back(contar_ocurrencias, patrones[i], ruta_texto, i,ref(resultados));
    }

    // Bucle para que haya sincronización entre hilos
    for (auto &hilo : vec_hilos){
        hilo.join();
    }

    auto fin_tiempo = chrono::high_resolution_clock::now();

    chrono::duration<double> tiempo_ejecucion = fin_tiempo - tiempo_inicio;

    // Obtener resultados
    for (int i = 0; i < cant_hilos; i++){
        cout << "El patron: " << patrones[i] << " aparece: " << resultados[i] << " veces" << endl;
    }

    cout << "\nTiempo de ejecucion = " << tiempo_ejecucion.count() << endl;
    return 0;
}
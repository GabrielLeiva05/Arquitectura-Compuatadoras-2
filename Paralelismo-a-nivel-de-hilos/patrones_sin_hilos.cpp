#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <iomanip> // Controlar la precisión de datos de salida.
#include <chrono> // Biblioteca que proporciona herramientas para medir tiempo.
#include <vector> // Biblioteca para trabajar con vectores.
#include <fstream> // Biblioteca para trabajar con archivos
#include <string> //Biblioteca para gestionar strings.
#include <map> //Biblioteca para usar diccionario.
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

map<string, long> contar_ocurrencias(vector<string> patrones, string ruta_texto){
    map<string, long> diccionario;
    ifstream archivo;
    string linea;
    archivo.open(ruta_texto);
    long ocurrencias;
    long posicion_ocurrencia;
    string texto;
    
    if (archivo.is_open()){
        getline(archivo, texto);
        for (int i = 0; i < patrones.size(); i++){
            ocurrencias = 0;
            posicion_ocurrencia = texto.find(patrones[i], 0);

            // npos indica que ya no encontró más ocurrencias del patrón.
            while (posicion_ocurrencia != string::npos){
                ocurrencias++;
                posicion_ocurrencia = texto.find(patrones[i], posicion_ocurrencia + 1);
            }
        // Si el patron no está en el diccionario lo crea, sino actualiza el valor.
        diccionario[patrones[i]] = ocurrencias;
        }
    }
    archivo.close();
    return diccionario;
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
    
    map<string, long> ocurrencias_patrones= contar_ocurrencias(patrones, ruta_texto);

    auto fin_tiempo = chrono::high_resolution_clock::now();

    chrono::duration<double> tiempo_ejecucion = fin_tiempo - tiempo_inicio;

    for (const auto &par : ocurrencias_patrones){
        cout << "El patron: " << par.first << " ocurre " << par.second << " veces." << endl;
    }

    cout << "\nTiempo de ejecucion = " << tiempo_ejecucion.count() << endl;
    return 0;
}
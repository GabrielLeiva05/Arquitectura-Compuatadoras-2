#include "direccion_IP.cpp"
#include <iostream> // Biblioteca que maneja operaciones de E/S.
#include <vector> // Biblioteca para trabajar con vectores.
#include <fstream> // Biblioteca para trabajar con archivos
#include <string> //Biblioteca para gestionar strings.
#include <filesystem> // Biblioteca para gestionar directorios.
#include <mpi.h>
namespace fs = std::filesystem;
using namespace std;

vector<string> leer_patrones(string ruta_patrones) {
    vector<string> vec_patrones;
    string linea;
    ifstream archivo;
    archivo.open(ruta_patrones);

    if (archivo.is_open()){
        while (getline(archivo, linea)){
        vec_patrones.push_back(linea);
        }
    } else {
        cout << "No se pudo abrir el archivo" ;
    }
    archivo.close();
    return vec_patrones;
}

long contar_ocurrencias(string patron_buscado ,string ruta_texto) {
    long ocurrencias = 0;
    long posicion_ocurrencia = 0;
    ifstream archivo;
    string texto;
    archivo.open(ruta_texto);
    
    if (!archivo.is_open()){
        cout<<"No se pudo abrir el archivo correctamente."<<endl;
        return -1;
    }

    getline(archivo, texto);

    posicion_ocurrencia = texto.find(patron_buscado, 0);
    // npos indica que ya no encontró más ocurrencias del patrón.
    while (posicion_ocurrencia != string::npos){
        ocurrencias++;
        posicion_ocurrencia = texto.find(patron_buscado, posicion_ocurrencia + 1);
    }
    archivo.close();

    return ocurrencias;
}

int main(){
    int rank, size, length;
    char name[80];

    char mi_IP[100];
    obtener_IP(mi_IP);
    if (MPI_Init(NULL,NULL) != MPI_SUCCESS){
        cout<<"Error iniciando MPI"<<endl;
        return 1;
    }
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    MPI_Get_processor_name(name,&length);

    // Mostramos donde corre cada uno de los procesos

    cout<<"Rank: "<<rank<<" de: "<<size<<" ejecutandose en: "<<name<<" IP: "<<mi_IP<<endl;

    // valores para funcion leer_patrones
    string ruta_patrones;
    if (rank == 0){
        do {
            cout << "Ingrese la ruta donde se encuentra \"patrones.txt\" ." << endl;
            cin >> ruta_patrones ;
            if (!fs::exists(ruta_patrones)){
                cout << "La ruta ingresada es invalida. ";
            }
        } while (!fs::exists(ruta_patrones));
    }
    
    int len = ruta_patrones.size(); // medimos la longitud del patron
    MPI_Bcast(&len, 1, MPI_INT, 0, MPI_COMM_WORLD); // nos aseguramos de que todos reciban este numero

    ruta_patrones.resize(len);  // asegura que tenga espacio suficiente

    MPI_Bcast(&ruta_patrones[0], len, MPI_CHAR, 0, MPI_COMM_WORLD); // el rank 0 manda la dir de memoria inicial del contenido a los demas

    // Cada proceso leerá los patrones
    vector<string> patrones = leer_patrones(ruta_patrones);
    
    // Se asigna un patron a cada proceso
    string patron_proceso = patrones[rank];
    
    //valores para funcion contar_ocurrencias
    string ruta_texto;
    if (rank == 0){
        do {
            cout << "Ingrese la ruta donde se encuentra \"texto.txt\" ." << endl;
            cin >> ruta_texto ;
            if (!fs::exists(ruta_texto)){
                cout << "La ruta ingresada es invalida. ";
            }
        } while (!fs::exists(ruta_texto));
    }

    int len2 = ruta_texto.size();   // mide la longitud del texto
    MPI_Bcast(&len2, 1, MPI_INT, 0, MPI_COMM_WORLD);    // nos aseguramos de que todos reciban este numero

    ruta_texto.resize(len2);    // nos aseguramos de tener memoria suficiente 

    MPI_Bcast(&ruta_texto[0], len2, MPI_CHAR, 0, MPI_COMM_WORLD);   // el rank 0 manda la dir de memoria inicial del contenido a los demas
    
    // Medimos el tiempo
    MPI_Barrier(MPI_COMM_WORLD);

    double tiempo_inicio = MPI_Wtime();
    
    long ocurrencias_patrones= contar_ocurrencias(patron_proceso, ruta_texto);

    // Implementamos un buffer para que el proceso 0 pueda imprimir los resultados
    long resultado_local = ocurrencias_patrones;
    long resultados_global[32];

    MPI_Gather(
        &resultado_local,      // dato que envía cada proceso
        1,                     // cantidad de elementos por proceso
        MPI_LONG,             // tipo de dato enviado
    
        resultados_global,     // buffer en rank 0
        1,                     // elementos por proceso recibidos
        MPI_LONG,             // tipo
    
        0,                     // root (proceso 0 recibe todo)
        MPI_COMM_WORLD
    );
    MPI_Barrier(MPI_COMM_WORLD);

    double tiempo_fin = MPI_Wtime();

    // Hacemos que unicamente el proceso 0 imprima los resultados 
    if (rank == 0) {
        for (int i = 0; i < size; i++) {
            cout << "Patron " << i << " -> "<< resultados_global[i] << endl;
        }
    }


    double tiempo_ejecucion = tiempo_fin - tiempo_inicio;

    if (rank == 0){
        cout << "\nTiempo de ejecucion = " << tiempo_ejecucion << endl;
    }

    if (MPI_Finalize()!=MPI_SUCCESS){
        cout<<"Error finalizando MPI"<<endl;
        return 1;
    }

    return 0;
}
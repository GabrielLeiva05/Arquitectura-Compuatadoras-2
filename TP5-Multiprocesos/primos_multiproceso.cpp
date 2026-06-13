#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <string>
#include <sys/time.h> // Para gettimeofday según el Anexo 3
#include <mpi.h>      // Primitivas de MPI

using namespace std;

void verificar_primo(long long int numero, bool &es_primo){
    es_primo = true;
    if (numero < 2) { es_primo = false; return; }
    long long int limite = sqrt(numero);
    for (long long int i = 2; i <= limite; i++){
        if (numero % i == 0){
            es_primo = false;
            return;
        }
    }
}

int main(int argc, char** argv){
    // 1. Inicializar MPI
    int rank, size;
    if(MPI_Init(&argc, &argv) != MPI_SUCCESS) {
        cout << "Error iniciando MPI" << endl;
        exit(1);
    }
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long long int n;
    long long int num_min_n = pow(10, 7);

    // 2. Solo el proceso 0 lee la entrada por teclado
    if (rank == 0) {
        do { 
            cout << "Ingrese un numero n para registrar los numeros primos: ";
            cin >> n;

            if (n < num_min_n){
                cout << "El numero ingresado debe ser mayor a 10^7." << endl;
            }
        } while (n < num_min_n);
    }

    // 3. Transmitir el valor de N a todos los procesos distribuídos
    MPI_Bcast(&n, 1, MPI_LONG_LONG, 0, MPI_COMM_WORLD);

    // Variables para la medición del tiempo (Anexo 3)
    timeval time1, time2;
    if (rank == 0) {
        gettimeofday(&time1, NULL);
    }

    // 4. Reparto del trabajo de manera entrelazada
    // Cada proceso arranca en (2 + rank) y avanza dando saltos de tamaño 'size'
    long long int conteo_local = 0;
    vector<long long int> ultimos_10_locales;

    bool es_primo;
    for (long long int i = 2 + rank; i < n; i += size){
        verificar_primo(i, es_primo);
        if (es_primo){
            conteo_local++;
            // Guardamos en el vector local manteniendo solo los últimos 10 de su rango
            ultimos_10_locales.push_back(i);
            if (ultimos_10_locales.size() > 10) {
                ultimos_10_locales.erase(ultimos_10_locales.begin());
            }
        }
    }

    // 5. Reducción de la cantidad total de primos hacia el proceso 0
    long long int cantidad_primos_total = 0;
    MPI_Reduce(&conteo_local, &cantidad_primos_total, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    // 6. Reunir los candidatos de los mayores primos en el proceso 0
    int total_candidatos_enviar = ultimos_10_locales.size();
    
    // El proceso 0 necesitará saber cuántos elementos manda cada uno
    vector<int> conteos_recibidos(size);
    MPI_Gather(&total_candidatos_enviar, 1, MPI_INT, conteos_recibidos.data(), 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Desplazamientos para reconstruir el vector en Gather variable (Gatherv)
    vector<int> desplazamientos(size, 0);
    int total_candidatos_globales = 0;
    if (rank == 0) {
        for (int i = 0; i < size; i++) {
            desplazamientos[i] = total_candidatos_globales;
            total_candidatos_globales += conteos_recibidos[i];
        }
    }

    vector<long long int> candidatos_globales(total_candidatos_globales);
    MPI_Gatherv(ultimos_10_locales.data(), total_candidatos_enviar, MPI_LONG_LONG,
                candidatos_globales.data(), conteos_recibidos.data(), desplazamientos.data(), 
                MPI_LONG_LONG, 0, MPI_COMM_WORLD);

    // 7. El proceso 0 procesa los resultados finales y detiene el reloj
    if (rank == 0) {
        gettimeofday(&time2, NULL);
        double tiempo_ejecucion = double(time2.tv_sec - time1.tv_sec) +
                                  double(time2.tv_usec - time1.tv_usec) / 1000000;

        // Ordenar los candidatos globales de menor a mayor
        // Usamos un ordenamiento simple para quedarnos con los 10 más grandes de la lista
        for (size_t i = 0; i < candidatos_globales.size(); i++) {
            for (size_t j = i + 1; j < candidatos_globales.size(); j++) {
                if (candidatos_globales[i] > candidatos_globales[j]) {
                    long long int temp = candidatos_globales[i];
                    candidatos_globales[i] = candidatos_globales[j];
                    candidatos_globales[j] = temp;
                }
            }
        }

        // Mostrar por pantalla los últimos 10 primos globales
        cout << "\n--- RESULTADOS ---" << endl;
        size_t inicio_mostrar = (candidatos_globales.size() > 10) ? candidatos_globales.size() - 10 : 0;
        int posicion = 1;
        for (size_t i = inicio_mostrar; i < candidatos_globales.size(); i++) {
            cout << "El ultimo numero primo " << posicion << " es: " << candidatos_globales[i] << endl;
            posicion++;
        }

        // Mostrar cantidad y tiempo
        cout << "La cantidad de numeros primos es: " << cantidad_primos_total << endl;
        cout << "Tiempo de ejecucion: " << tiempo_ejecucion << " segundos" << endl;
    }

    // 8. Finalizar de forma segura el entorno MPI
    if(MPI_Finalize() != MPI_SUCCESS) {
        cout << "Error finalizando MPI" << endl;
        exit(1);
    }

    return 0;
}

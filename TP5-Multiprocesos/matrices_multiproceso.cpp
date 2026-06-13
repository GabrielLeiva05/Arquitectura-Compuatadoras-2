#include <iostream>
#include <vector>
#include <algorithm>
#include <sys/time.h>
#include <mpi.h>

using namespace std;

// Convención de indexado para representar matrices NxN en un vector 1D.
// Esto evita el coste de usar vector<vector<float>> y facilita el envío
// de bloques contiguos por MPI. La función calcula el desplazamiento
// lineal correspondiente a la fila y columna solicitadas.
static inline long int indice(long int fila, long int col, long int n) {
    return fila * n + col;
}

// Multiplica un subconjunto de filas [inicioFila, finFila) de A por B
// y acumula el resultado en C. Se utiliza bloqueo por cache (BLOCK)
// para mejorar la localidad espacial y el rendimiento de la multiplicación.
// Parámetros:
// - A, B: matrices en formato 1D (fila mayor) que representan NxN.
// - C: matriz de salida (también 1D). Se espera que las filas fuera del
//      rango no sean modificadas por este proceso (o que se reenvíen/reciban).
// - inicioFila, finFila: rango de filas que debe procesar este llamado.
// - N: dimensión de la matriz.
void multiplicacionBloque(const vector<float> &A, const vector<float> &B, vector<float> &C,
                          long int inicioFila, long int finFila, long int N) {
    const long int BLOCK = 32; // tamaño de bloque para mejorar cache

    for (long int i = inicioFila; i < finFila; i++) {
        for (long int jj = 0; jj < N; jj += BLOCK) {
            long int jFin = min(jj + BLOCK, N);
            for (long int kk = 0; kk < N; kk += BLOCK) {
                long int kFin = min(kk + BLOCK, N);
                for (long int j = jj; j < jFin; j++) {
                    float acumulado = C[indice(i, j, N)];
                    for (long int k = kk; k < kFin; k++) {
                        acumulado += A[indice(i, k, N)] * B[indice(k, j, N)];
                    }
                    C[indice(i, j, N)] = acumulado;
                }
            }
        }
    }
}

// Suma todos los elementos de C en el rango de filas dado. Esta suma se
// usa para calcular la suma global mediante una reducción MPI. Se hace en
// double para reducir errores de redondeo al acumular muchos elementos.
double sumaBloque(const vector<float> &C, long int inicioFila, long int finFila, long int N) {
    double suma = 0.0;

    for (long int i = inicioFila; i < finFila; i++) {
        for (long int j = 0; j < N; j++) {
            suma += C[indice(i, j, N)];
        }
    }

    return suma;
}

int main(int argc, char **argv) {
    // Inicialización de MPI y obtención de información del entorno
    // - rank: identificador del proceso actual
    // - worldSize: número total de procesos lanzados por mpirun/mpiexec
    MPI_Init(&argc, &argv);

    int rank = 0;
    int worldSize = 1;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &worldSize);

    // Variables compartidas por todos los procesos. El proceso 0
    // leerá el tamaño y la cantidad de procesos solicitada por consola
    long int tamanoN = 0;
    int numProcesosIngresado = 0;

    if (rank == 0) {
        // Interacción con el usuario en el proceso maestro. Se solicita
        // tanto la dimensión N como la cantidad de procesos que el
        // usuario piensa utilizar. Exigimos que coincida con lo que
        // MPI ha lanzado para evitar desajustes.
        cout << "Ingrese el tamaño de la matriz cuadrada y la cantidad de procesos a usar:" << endl;
        cin >> tamanoN >> numProcesosIngresado;
    }

    // Difundir los valores leídos por el rank 0 al resto de procesos.
    // Todos los procesos terminarán con los mismos valores de tamanoN
    // y numProcesosIngresado.
    MPI_Bcast(&tamanoN, 1, MPI_LONG, 0, MPI_COMM_WORLD);
    MPI_Bcast(&numProcesosIngresado, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Validaciones básicas de entrada: el usuario puede solicitar 1 proceso
    // o más; además, exigimos que el número solicitado coincida con los
    // procesos realmente lanzados por MPI (worldSize). Si no coincide,
    // abortamos limpiamente para evitar comportamientos indefinidos.
    bool configuracionValida = true;
    if (numProcesosIngresado < 1) {
        if (rank == 0) {
            cout << "Numero de procesos inválido, usando 1." << endl;
        }
        numProcesosIngresado = 1;
    }

    if (numProcesosIngresado != worldSize) {
        if (rank == 0) {
            cout << "La cantidad de procesos ingresada debe coincidir con los procesos lanzados por MPI." << endl;
            cout << "Procesos solicitados: " << numProcesosIngresado << ", procesos disponibles: " << worldSize << endl;
        }
        configuracionValida = false;
    }

    if (!configuracionValida) {
        // Finaliza MPI antes de salir para liberar recursos.
        MPI_Finalize();
        return 1;
    }

    // Inicialización de matrices A, B y C en formato 1D.
    // La semántica es igual que en la versión con hilos: A y B se inicializan
    // con constantes (0.1 y 0.2) para facilitar la verificación.
    vector<float> A(static_cast<size_t>(tamanoN) * static_cast<size_t>(tamanoN), 0.1f);
    vector<float> B(static_cast<size_t>(tamanoN) * static_cast<size_t>(tamanoN), 0.2f);
    vector<float> C(static_cast<size_t>(tamanoN) * static_cast<size_t>(tamanoN), 0.0f);

    // Sincronizamos todos los procesos y medimos el tiempo sólo en rank 0.
    // Esto evita mediciones parciales y hace comparable el tiempo reportado
    // con la versión original.
    timeval time1, time2;
    MPI_Barrier(MPI_COMM_WORLD);
    if (rank == 0) {
        gettimeofday(&time1, NULL);
    }

    // Difundimos A y B a todos los procesos para que cada proceso pueda
    // calcular su subconjunto de filas de C de forma independiente.
    // Alternativas (no usadas aquí) serían distribuir solo bloques de A y
    // usar un algoritmo diferente para B, pero difundir ambas matrices es
    // simple y funciona bien para matrices medianas.
    MPI_Bcast(A.data(), static_cast<int>(A.size()), MPI_FLOAT, 0, MPI_COMM_WORLD);
    MPI_Bcast(B.data(), static_cast<int>(B.size()), MPI_FLOAT, 0, MPI_COMM_WORLD);

    // Reparto de filas entre procesos: cada proceso recibe un rango contiguo
    // de filas [filaInicio, filaFinal). El último proceso toma las filas
    // sobrantes si N no es divisible exactamente por worldSize.
    long int filasPorProceso = tamanoN / worldSize;
    long int filaInicio = rank * filasPorProceso;
    long int filaFinal = (rank == worldSize - 1) ? tamanoN : filaInicio + filasPorProceso;

    // Cálculo local: cada proceso multiplica únicamente sus filas.
    multiplicacionBloque(A, B, C, filaInicio, filaFinal, tamanoN);

    // Recolección de resultados: los procesos distintos de 0 envían su
    // bloque de C (filas calculadas) al proceso 0 que hace la reensamblación.
    // Se envían bloques contiguos de floats por fila, lo que evita copias
    // adicionales y hace el envío más eficiente.
    if (rank != 0) {
        MPI_Send(C.data() + static_cast<size_t>(filaInicio) * tamanoN,
                 static_cast<int>((filaFinal - filaInicio) * tamanoN), MPI_FLOAT,
                 0, 0, MPI_COMM_WORLD);
    } else {
        // El proceso 0 ya tiene sus propias filas; recibe las de los demás.
        for (int proceso = 1; proceso < worldSize; proceso++) {
            long int inicio = proceso * filasPorProceso;
            long int fin = (proceso == worldSize - 1) ? tamanoN : inicio + filasPorProceso;
            MPI_Recv(C.data() + static_cast<size_t>(inicio) * tamanoN,
                     static_cast<int>((fin - inicio) * tamanoN), MPI_FLOAT,
                     proceso, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
    }

    // Cada proceso calcula la suma de sus filas y luego se reduce (suma)
    // en el proceso 0 para obtener la suma total de todos los elementos.
    double sumaLocal = sumaBloque(C, filaInicio, filaFinal, tamanoN);
    double sumaTotal = 0.0;
    MPI_Reduce(&sumaLocal, &sumaTotal, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        // Una vez que rank 0 tiene toda la matriz C y la suma total, mide
        // el tiempo final y muestra las esquinas y la suma, igual que la
        // versión original con hilos.
        gettimeofday(&time2, NULL);

        cout << " - Esquina superior izquierda: " << C[0] << endl;
        cout << " - Esquina superior derecha: " << C[tamanoN - 1] << endl;
        cout << " - Esquina inferior izquierda: " << C[(tamanoN - 1) * tamanoN] << endl;
        cout << " - Esquina inferior derecha: " << C[static_cast<size_t>(tamanoN - 1) * tamanoN + (tamanoN - 1)] << endl;
        cout << "Suma total: " << sumaTotal << endl;

        cout << "Tiempo ejecucion: "
            << double(time2.tv_sec - time1.tv_sec) + double(time2.tv_usec - time1.tv_usec) / 1000000
            << " segundos\n";
    }

    // Cierre ordenado de MPI antes de terminar el programa.
    MPI_Finalize();
    return 0;
}
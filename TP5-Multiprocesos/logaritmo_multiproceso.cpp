#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <mpi.h>
#include <sys/time.h>

using namespace std;

// Calcula un término de la serie
long double calculoTerminoN(long double x, long int n)
{
  long double res =
    (1.0L / (2 * n + 1)) *
    pow(((x - 1.0L) / (x + 1.0L)), 2 * n + 1);
  return res;
}

// Calcula la suma parcial de un rango
void calcularRango(long double x, long int inicio, long int fin, long double &resultado)
{
  resultado = 0.0L;
  for(long int i = inicio; i <= fin; i++)
  {
    resultado += calculoTerminoN(x, i);
  }
}

int main(int argc, char* argv[])
{
  MPI_Init(&argc, &argv);
  
  int rank, size;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);
  
  long double x;
  long int n;
  
  if(rank == 0)
  {
    cout << "Ingrese x y n: ";
    cin >> x >> n;
  }
  
  // Enviar x y n a todos los procesos
  MPI_Bcast(&x, 1, MPI_LONG_DOUBLE, 0, MPI_COMM_WORLD);
  MPI_Bcast(&n, 1, MPI_LONG, 0, MPI_COMM_WORLD);
  
  // Comenzar medición de tiempo
  timeval time1, time2;
  if(rank == 0)
  {
    gettimeofday(&time1, NULL);
  }
  
  // Reparto de trabajo
  long int totalTerms = n + 1;
  long int termsPerProcess = totalTerms / size;
  long int remainder = totalTerms % size;
  
  long int inicio = rank * termsPerProcess + min(static_cast<long int>(rank), remainder);
  long int fin = inicio + termsPerProcess - 1;
  if(rank < remainder)
  {
    fin++;
  }
  
  // Mostrar qué calcula cada proceso
  cout << "Rank " << rank << " calcula [" << inicio << ", " << fin << "]" << endl;
  
  // Calcular suma parcial
  long double sumaParcial;
  calcularRango(x, inicio, fin, sumaParcial);
  
  // Recolectar resultados
  long double total = 0.0L;
  long double resultadoFinal = 0.0L;
  
  if(rank != 0)
  {
    MPI_Send(&sumaParcial, 1, MPI_LONG_DOUBLE, 0, 0, MPI_COMM_WORLD);
  }
  else
  {
    total = sumaParcial;
    
    for(int p = 1; p < size; p++)
    {
      long double recibido;
      MPI_Recv(&recibido, 1, MPI_LONG_DOUBLE, p, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
      total += recibido;
    }
    
    resultadoFinal = 2.0L * total;
  }
  
  // Mostrar resultado
  if(rank == 0)
  {
    gettimeofday(&time2, NULL);
    cout << endl;
    cout << "Resultado: " << setprecision(15) << resultadoFinal << endl;
    cout << "Tiempo ejecucion: " 
         << double(time2.tv_sec - time1.tv_sec) 
    + double(time2.tv_usec - time1.tv_usec) / 1e6 
    << " segundos" << endl;
  }
  
  MPI_Finalize();
  return 0;
}
#include "direccion_IP.cpp"
#include <mpi.h>
#include <iostream>
#include <cstdlib>

using namespace std;

int main(){
    int rank, size, length;
    char name[80];

    char mi_IP[100];
    obtener_IP(mi_IP);
    if (MPI_Init(NULL,NULL) != MPI_SUCCESS){
        cout<<"Error iniciando MPI"<<endl;
        exit(1);
    }
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    MPI_Get_processor_name(name,&length);

    cout<< "Que onda soy el proceso" << rank << " de " << size << " corriendo en la maquina " << name << " IP = " << mi_IP << endl;

    if (MPI_Finalize()!=MPI_SUCCESS){
        cout<<"Error finalizando MPI"<<endl;
        exit(1);
    }
    return 0;
}
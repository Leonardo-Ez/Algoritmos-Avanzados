#include <algorithm>
#include <iomanip>
#include <vector>
#include <iostream>
using namespace std;
#define NUM_NODOS 7
#define ALFA 0.3
#define NODO_INICIAL 0
#define ITERACIONES 100
#define LIMITE_DEMANDA 100
struct Cliente {
    int nodo;
    string nombre;
    int demanda;
    bool visitado;
};

struct Vehiculo {
    vector<int> ruta;
    int demandaAcumulada;
};

struct Candidato {
    int nodo;
    int distancia;
};

vector<Candidato> seleccionarCandidatosActuales(int nodoActual,const int *matrizAdyacencia,
    vector<Cliente> &clientesActuales,const vector<Vehiculo> &vehiculosActuales) {
    vector<Candidato> candidatosActual{};
    bool vacio=true;
    if (!vehiculosActuales.empty()) vacio=false;
    for (int i = 0; i < NUM_NODOS; i++) {
        if (i!=nodoActual and !clientesActuales[i].visitado
            and (vacio or vehiculosActuales.back().demandaAcumulada+
                clientesActuales[i].demanda<=LIMITE_DEMANDA)) {

            candidatosActual.push_back({i,matrizAdyacencia[i]});
            //solo entran los que sean distintos del nodo actual, que no estén visitados
            //o que la suma de su demanda no supere la capacidad del camión
                }
    }
    return candidatosActual;
}

bool compararCandidatos(const Candidato &a, const Candidato &b) {
    return a.distancia < b.distancia;
}

int encontrarLimiteUmbral(double umbral,
    const vector<Candidato> &candidatos) {
    for (int i = 0; i < candidatos.size(); i++) {
        if (candidatos[i].distancia > umbral) return i;
    }
    return candidatos.size();
}


void asignarCamion(vector<Vehiculo> &vehiculosActuales,
    vector<Cliente> &clientesActuales,
    int &nodosFaltantes,
    int nodoActual, int posCliente) {
    if (nodoActual==NODO_INICIAL and vehiculosActuales.empty()) {//estamos en el nodo inicial
        //generamos un nuevo camión con el nodo 0 ya incluido
        Vehiculo vehiculo{{0},0};
        vehiculo.demandaAcumulada+=clientesActuales[posCliente].demanda;
        vehiculo.ruta.push_back(clientesActuales[posCliente].nodo);
        clientesActuales[posCliente].visitado=true;
        vehiculosActuales.push_back(vehiculo);
    }
    else {
        vehiculosActuales.back().demandaAcumulada+=clientesActuales[posCliente].demanda;
        vehiculosActuales.back().ruta.push_back(clientesActuales[posCliente].nodo);
    }
    if (clientesActuales[posCliente].nodo) {
        clientesActuales[posCliente].visitado=true;
        nodosFaltantes--;
    }
}

void imprimirSolucion(const vector<Vehiculo> &mejorSolucion,
    int menorDistancia) {
    for (int i = 0; i < mejorSolucion.size(); i++) {
        cout<<"Vehiculo "<<i+1<<endl;
        cout<<"======================"<<endl;
        int j=0;
        for (auto &secuencia:mejorSolucion[i].ruta) {
            cout<<secuencia;
            if (j<mejorSolucion[i].ruta.size()-1)cout<<"->";
            j++;
        }
        cout<<endl;
        cout<<"Demanda acumulada: "<<mejorSolucion[i].demandaAcumulada<<endl;
        cout<<"======================"<<endl;
    }
    cout<<"Distancia Total: "<<menorDistancia<<endl;
}

void generarRutasReparto(const vector<Cliente> &clientes,
                         int matrizAdyacencia[][NUM_NODOS],
                         int iteraciones) {
    int menorDistancia=INT_MAX;
    vector<Vehiculo> mejorSolucion;
    while (iteraciones) {
        vector<Vehiculo> vehiculosActuales{};
        vector<Cliente> clientesActuales=clientes;
        int nodosFaltantes=NUM_NODOS-1;//descontamos el nodo actual
        int nodoActual=NODO_INICIAL;
        int distanciaTotal=0;
        while (nodosFaltantes) {
            //cargamos el vector de candidatos con todos los no visitados y que no sean el nodo actual
            vector<Candidato> candidatos=seleccionarCandidatosActuales(nodoActual,matrizAdyacencia[nodoActual],
                clientesActuales,vehiculosActuales);
            if (candidatos.empty()) {
                vehiculosActuales.push_back({{0},0});
                continue;
            }
            sort(candidatos.begin(),candidatos.end(),compararCandidatos);
            //ordenamos de menor a mayor
            int beta=candidatos.front().distancia;
            int tau=candidatos.back().distancia;

            double umbral=beta-ALFA*(beta-tau);
            int posUmbral=encontrarLimiteUmbral(umbral,candidatos);
            int posRand=rand()%posUmbral;

            //el seleccionado es candidatos[posRand]
            int posCliente=candidatos[posRand].nodo;
            asignarCamion(vehiculosActuales, clientesActuales, nodosFaltantes,
                nodoActual, posCliente);
            distanciaTotal+=matrizAdyacencia[nodoActual][posCliente];
            nodoActual=candidatos[posRand].nodo;
            if (!nodosFaltantes) {
                //para el último vehículo
                vehiculosActuales.back().ruta.push_back(0);//agregamos el 0 en su ruta
                distanciaTotal+=matrizAdyacencia[nodoActual][0];//agregamos la distancia que le toma a 0
            }
        }
        cout<<"Distancia en Iteracion: "<<iteraciones<<" - "<<distanciaTotal<<endl;
        if (menorDistancia>distanciaTotal) {
            menorDistancia=distanciaTotal;
            mejorSolucion=vehiculosActuales;
        }
        iteraciones--;
    }
    imprimirSolucion(mejorSolucion,menorDistancia);
}



int main() {
    srand(time(NULL));
    vector<Cliente> clientes{
        {0,"Almacen",0},
        {1,"Cliente 1",30},
        {2,"Cliente 2",40},
        {3,"Cliente 3",25},
        {4,"Cliente 4",50},
        {5,"Cliente 5",20},
        {6,"Cliente 6",35},
    };
    int matrizAdyacencia[NUM_NODOS][NUM_NODOS] {
        {0,12,15,9,14,10,18},
        {12,0,10,17,20,20,14},
        {15,10,0,11,19,22,22},
        {9,17,11,0,8,21,16},
        {14,20,19,8,0,13,12},
        {10,20,22,21,13,0,16},
        {18,14,22,16,12,16,0},
    };

    generarRutasReparto(clientes, matrizAdyacencia,ITERACIONES);

}
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;
#define ALFA 0.2
#define ITERACIONES 1000
#define NUM_CAMIONES 3
#define NUM_ZONAS 2

struct Pedido {
    char id;
    int peso;
    int zona;
    int usado;
};

struct Costo {
    int costo1;
    int costo2;
};

struct Camion {
    vector<Pedido> pedidos;
    int capacidad;
    vector<int> costos;
};

struct Candidato {
    int camion;
    Pedido pedido;
    int costo;
};

void completarDatosCamiones(vector<Camion> &camiones,
    const vector<Costo> &costos,const int *capacidades) {
    for(int i=0;i<NUM_CAMIONES;i++) {
        Camion camion{};
        camion.capacidad=capacidades[i];
        camion.costos.push_back(costos[i].costo1);
        camion.costos.push_back(costos[i].costo2);
        camiones.push_back(camion);
    }
}

vector<Candidato> PrepararCandidatos(vector<Camion> &solucionActual,
    vector<Pedido> &pedidos,int numPedidos) {
    vector<Candidato> rcl{};
    for(int i=0;i<NUM_CAMIONES;i++) {
        for(int j=0;j<numPedidos;j++) {
            if (!pedidos[j].usado and
                solucionActual[i].capacidad>=pedidos[j].peso) {
                Candidato posible{};
                posible.pedido=pedidos[j];
                posible.camion=i;
                posible.costo=solucionActual[i].costos[pedidos[j].zona-1];//-1 por que los indices van desde 0
                rcl.push_back(posible);
            }
        }
    }
    return rcl;
}

bool compararDatosRCL(const Candidato &elemento1,const Candidato &elemento2) {
    return elemento1.costo<elemento2.costo;
}

vector<Candidato> tomarSolucionesSobreUmbral(const vector<Candidato> &rcl,
    double umbral) {
    vector<Candidato> sobreUmbral{};
    for(const Candidato &solucion:rcl) {
        if (solucion.costo<=umbral) {
            sobreUmbral.push_back(solucion);
        }
    }
    return sobreUmbral;
}

void marcarUsado(vector<Pedido> &pedidosCopia, vector<Candidato> sobreUmbral, int pos) {
    for(Pedido &pedido:pedidosCopia) {
        if (pedido.id==sobreUmbral[pos].pedido.id) {
            pedido.usado=true;
            break;
        }
    }
}

void construirGrasp(int *capacidades,vector<Pedido> &pedidos,
                    vector<Costo> &costos,int numPedidos,int iteraciones) {

    //centralizamos todos los datos en un solo struct
    vector<Camion> camiones{};
    completarDatosCamiones(camiones,costos,capacidades);
    double menorCosto=INT_MAX;
    vector<Camion> mejorSolucion{};
    while (iteraciones) {
        vector<Pedido> pedidosCopia=pedidos;
        vector<Camion> solucionActual=camiones;
        double costoTotal=0;
        int numPedidosCopia=numPedidos;
        while (numPedidosCopia > 0) {
            vector<Candidato> candidatos=PrepararCandidatos(solucionActual,pedidosCopia,numPedidos);
            sort(candidatos.begin(),candidatos.end(),compararDatosRCL);
            double beta=candidatos.front().costo;
            double tao=candidatos.back().costo;

            double umbral=beta+ALFA*(tao-beta);

            //sobreUmbral:
            vector<Candidato> rcl=tomarSolucionesSobreUmbral(candidatos,umbral);
            int pos=rand()%rcl.size();
            solucionActual[rcl[pos].camion].pedidos.push_back(rcl[pos].pedido);
            marcarUsado(pedidosCopia, rcl, pos);
            costoTotal+=rcl[pos].costo;
            solucionActual[rcl[pos].camion].capacidad-=rcl[pos].pedido.peso;
            numPedidosCopia--;
        }
        if (menorCosto>costoTotal) {
            mejorSolucion=solucionActual;
            menorCosto=costoTotal;
        }
        iteraciones--;
    }
    int i=1;
    for (const auto &camion:mejorSolucion) {
        cout<<"Camion "<<i<<" :";
        for (auto pedido:camion.pedidos) {
            cout<<pedido.id<<' ';
        }
        cout<<" - "<<capacidades[i-1]-camion.capacidad<<"/"<<capacidades[i-1]<<"Kg"<<endl;
        i++;
    }
    cout<<"Costo total: "<<menorCosto<<endl;

}

int main() {
    srand(time(NULL));
    int capacidades[NUM_CAMIONES]{40,35,50};
    vector<Pedido> pedidos{
        {'A',15,1},
        {'B',10,2},
        {'C',20,1},
        {'D',12,2},
        {'E',8,1},
        {'F',18,2},
    };
    vector<Costo> costos{
        {4,9},
        {7,3},
        {5,6},
    };

    construirGrasp(capacidades,pedidos,costos,
        pedidos.size(),10000);

}

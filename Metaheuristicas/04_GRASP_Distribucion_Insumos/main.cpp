#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
#define NUM_ZONAS 2
#define ALFA 0.4
#define ITERACIONES 100
struct Pedido {
    char codigo;
    int peso;
    int zona;
    bool usado;
};

struct Camion {
    int capacidad;
    vector<int> costos;
    vector<Pedido> pedidos;
};

struct RCL {
    char idPedido;
    int camion;
    double costo;
};

vector<RCL> prepararRCL(const vector<Pedido> &pedidosActuales,
    vector<Camion> &camiones) {
    vector<RCL> prepararRCL;
    for (int i = 0; i < pedidosActuales.size(); i++) {
        if (!pedidosActuales[i].usado) {
            for (int j = 0; j < camiones.size(); j++) {
                if (camiones[j].capacidad-pedidosActuales[i].peso>=0) {//solo entran a la RCL los que entran en el camión
                    for (int k = 0; k < camiones[j].costos.size(); k++) {
                        if (pedidosActuales[i].zona==k+1) {//+1 por la zona
                            prepararRCL.push_back({pedidosActuales[i].codigo,(j+1),
                        ((double)(pedidosActuales[i].peso)*(camiones[j].costos[k]))});
                        }
                    }
                }
            }
        }
    }
    return prepararRCL;
}

bool comparar(const RCL &a, const RCL &b) {
    return a.costo < b.costo;
}

vector<RCL> extraerSobreUmbral(const vector<RCL> &rclActual,double umbral) {
    vector<RCL> sobreUmbral;
    for (int i = 0; i < rclActual.size(); i++) {
        if (rclActual[i].costo<=umbral) {
            sobreUmbral.push_back(rclActual[i]);
        }
    }
    return sobreUmbral;
}


Pedido seleccionarMarcarPedido(vector<Pedido> &pedidosActuales,char idPedido) {
    for (Pedido &pedido:pedidosActuales) {
        if (pedido.codigo==idPedido) {
            pedido.usado=true;
            return pedido;
        }
    }
    return Pedido();//nunca llega aquí, por que si está en la rcl es por que estaba en el vector de pedidos
}


void repartirGrasp(const vector<Pedido> &pedidos,
    const vector<Camion> &camiones,int iteraciones) {

    vector<Camion> mejorSolucion{};
    double menorCosto=INT_MAX;
    while (iteraciones) {
        vector<Pedido> pedidosActuales=pedidos;
        vector<Camion> camionesActuales=camiones;

        int numPedidos=pedidosActuales.size();
        double costoActual=0;
        bool todosAsignados=true;
        while (numPedidos) {
            vector<RCL> rclActual=prepararRCL(pedidosActuales,camionesActuales);
            if (rclActual.empty()) {todosAsignados=false;break;}
            sort(rclActual.begin(), rclActual.end(),comparar);
            double beta=rclActual.front().costo;//el menor está adelante
            double tau=rclActual.back().costo;//el mayor está al final
            //calculamos el umbral:
            double umbral=beta-ALFA*(beta-tau);

            vector<RCL> sobreUmbral=extraerSobreUmbral(rclActual,umbral);
            int pos=rand()%sobreUmbral.size();
            RCL seleccionado=rclActual[pos];
            costoActual+=seleccionado.costo;
            //sacamos el "pedido" y lo marcamos como usado
            Pedido pedidoSeleccionado=seleccionarMarcarPedido(pedidosActuales,seleccionado.idPedido);

            //lo asignamos a la solución actual
            camionesActuales[seleccionado.camion-1].pedidos.push_back(pedidoSeleccionado);
            camionesActuales[seleccionado.camion-1].capacidad-=pedidoSeleccionado.peso;
            numPedidos--;
        }
        cout<<"Costo: "<<costoActual<<" Iteración:"<<ITERACIONES-iteraciones<<endl;
        if (costoActual<menorCosto and todosAsignados) {
            menorCosto=costoActual;
            mejorSolucion=camionesActuales;
        }
        iteraciones--;
    }

    int i=0;
    cout<<"Mejor solucion:"<<endl;
    cout<<"==========================";
    cout<<endl;
    for (const auto &camion:mejorSolucion) {
        cout<<"Camion "<<i+1<<": ";
        for (auto pedido:camion.pedidos) {
            cout<<pedido.codigo<<" ";
        }
        cout<<endl;
        i++;
    }
    cout<<"==========================";
    cout<<endl;
    cout<<"Costo Total:"<<menorCosto<<endl;
}



int main() {
    srand(time(NULL));
    vector<Pedido> pedidos{
        {'A', 10, 1, false},
        {'B', 8, 2, false},
        {'C', 12, 1, false},
        {'D', 6, 2, false},
        {'E', 9, 1, false},
        {'F', 7, 2, false},
    };

    vector<Camion> camiones{
        {25, {3, 8}, {}},
        {30, {6, 4}, {}},
        {20, {5, 5}, {}},
    };

    repartirGrasp(pedidos, camiones,ITERACIONES);

}
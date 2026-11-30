#include <algorithm>
#include <iomanip>
#include <vector>
#include <iostream>
using namespace std;
#define ALFA 0.3
#define ITERACIONES 100
#define NO_ENCONTRADO -1
struct Pedido {
    int id;
    int distancia;
    int prioridad;
    bool usado;
};

struct Mensajero {
    int id;
    int velodidad;
    vector<Pedido> pedidos;
    double tiempo;
};


bool compararPedidos(const Pedido& a, const Pedido& b) {
    return a.prioridad < b.prioridad;
}

bool compararPedidosDistancia(const Pedido& a, const Pedido& b) {
    return a.distancia > b.distancia;
}

int buscarUmbral(double umbral,const vector<Pedido> &candidatos) {
    for (int i=0;i<candidatos.size();i++) {
        if (candidatos[i].distancia <umbral) return i;
    }
    return candidatos.size();
}

void marcarUsado(int id,vector<Pedido>&pedidosActuales) {
    for (int i=0;i<pedidosActuales.size();i++) {
        if (pedidosActuales[i].id == id) pedidosActuales[i].usado = true;
    }
}


Pedido generarCandidatos(vector<Pedido> &pedidosActuales,
    int prioridadActual) {
    vector<Pedido> candidatos{};
    //primero sacamos los pedidos de la prioridad actual que se está ferificando
    for(int i = 0; i < pedidosActuales.size(); i++) {
        if (pedidosActuales[i].prioridad==prioridadActual
            and !pedidosActuales[i].usado) {
            candidatos.push_back(pedidosActuales[i]);
        }
        else if (pedidosActuales[i].prioridad>prioridadActual) break;
    }
    //una vez con los pedidos no usados de la prioridad actual,
    //procedemos a "elegir" el más cercano
    if (!candidatos.empty()) {
        //los ordenamos
        sort(candidatos.begin(), candidatos.end(),compararPedidosDistancia);
        int beta=candidatos.front().distancia;
        int tau=candidatos.back().distancia;

        double umbral=beta-ALFA*(beta-tau);
        int posLimiteUmbral=buscarUmbral(umbral,candidatos);
        int posRand=rand()%posLimiteUmbral;
        marcarUsado(candidatos[posRand].id,pedidosActuales);
        candidatos[posRand].usado=true;
        return candidatos[posRand];
    }
    return {NO_ENCONTRADO};
}

bool compararMensajeros(const Mensajero &a, const Mensajero &b) {
    return a.tiempo<b.tiempo or (a.tiempo==b.tiempo
        and a.velodidad<b.velodidad);
}

int encontrarPosLimite(double umbral,const vector<Mensajero>
    &mensajerosActuales) {
    for (int i=0;i<mensajerosActuales.size();i++) {
        if (mensajerosActuales[i].tiempo>umbral) return i;
    }
    return mensajerosActuales.size();
}

void minimizarTiempo(const vector<Mensajero> &mensajeros,
    const vector<Pedido> &pedidos,int iteraciones) {
    double menorTiempo=INT_MAX;
    vector<Mensajero> mejorSolucion;
    while (iteraciones) {
        //ordenamos por prioridad:
        vector<Pedido> pedidosActuales=pedidos;
        sort(pedidosActuales.begin(), pedidosActuales.end(),compararPedidos);

        vector<Mensajero> mensajerosActuales=mensajeros;
        //sacamos el número más alto de prioridades
        int prioridadActual=1;
        while (prioridadActual<=pedidosActuales.back().prioridad) {
            Pedido pedido=generarCandidatos(pedidosActuales,prioridadActual);
            //ya tomamos el pedido de forma aleatoria
            sort(mensajerosActuales.begin(),mensajerosActuales.end(),compararMensajeros);
            if (pedido.id==NO_ENCONTRADO) {//verificamos si el id es -1
                prioridadActual++;//este hará que rompa la iteración
                continue;
            }
            //ahora seleccionamos al repartidor con menor tiempo:

            double beta=mensajerosActuales.front().tiempo;
            double tau=mensajerosActuales.back().tiempo;

            double umbral=beta-ALFA*(beta-tau);

            int posSobreUmbral=encontrarPosLimite(umbral,mensajerosActuales);
            int posRand=rand()%posSobreUmbral;
            mensajerosActuales[posRand].pedidos.push_back(pedido);
            mensajerosActuales[posRand].tiempo+=(double)pedido.distancia/mensajerosActuales[posRand].velodidad;
        }
        //al salir aquí, los mensajeros actuales quedaron ordenados de menor a mayor por el tiempo
        cout<<"Tiempo iteracion "<<ITERACIONES-iteraciones<<"  "<<mensajerosActuales.back().tiempo<<endl;
        if (menorTiempo>mensajerosActuales.back().tiempo) {
            menorTiempo=mensajerosActuales.back().tiempo;
            mejorSolucion=mensajerosActuales;
        }
        iteraciones--;
    }
    cout<<fixed<<setprecision(2);
    cout<<"=========================="<<endl;
    for (int i=0;i<mejorSolucion.size();i++) {
        cout<<"M"<<mejorSolucion[i].id<<":";
        cout<<"Tiempo Total: "<<mejorSolucion[i].tiempo;
        cout<<" Pedidos: ";
        for (auto &pedido:mejorSolucion[i].pedidos) {
            cout<<pedido.id<<" ";
        }
        cout<<endl;
    }


}


int main() {
    vector<Mensajero> velocidades
    {{1,20,},
    {2,15},
    {3,25}};
    vector<Pedido> pedidos{
        {1,12,1},
        {2,8,1},
        {3,15,2},
        {4,6,2},
        {5,10,3}
    };

    minimizarTiempo(velocidades,pedidos,ITERACIONES);

}
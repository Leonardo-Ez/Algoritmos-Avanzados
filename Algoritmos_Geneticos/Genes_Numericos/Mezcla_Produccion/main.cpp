#include <iostream>
#include <vector>
#include <map>
#include <ctime>
#include <cmath>
#include <algorithm>
#define ITERACIONES 100
#define NUMIND 15
#define TSELECCION 0.5
#define PCASAMIENTO 0.5
#define TMUTACION 0.2

#define MAX_HORAS 30
#define MAX_MATERIA_PRIMA 40
#define LIMITE_CANTIDAD 16
using namespace  std;

struct Producto {
    string nombre;
    int ganancia;
    int horasMaquina;
    int materiPrima;
};


int calculafitness(vector<int>cromo,
    const vector<Producto> &productos) {
    int sumap=0;
    for(int i=0;i<cromo.size();i++) {
        sumap+=cromo[i]*productos[i].ganancia;
    }
    return sumap;
}

bool aberracion(vector<int>ind,
    const vector<Producto> &productos) {
    int totalHoras=0;
    int totalMateriaPrima=0;
    for (int i=0;i<ind.size();i++) {
        if (ind[i]<0) return true;//no se aceptan negativos ni el 0
        totalHoras+=ind[i]*productos[i].horasMaquina;
        totalMateriaPrima+=ind[i]*productos[i].materiPrima;
    }
    if (totalHoras>MAX_HORAS) return true;
    if (totalMateriaPrima>MAX_MATERIA_PRIMA) return true;
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,
    const vector<Producto> &productos) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],productos)<<endl;
    }

}

string decimal(vector<int>ind) {
    string num{};
    for (int i=0;i<ind.size();i++)
        num+=(to_string(ind[i])+",");
    return num;
}

void mataclon(vector<vector<int>> &poblacion) {
    map<string,vector<int>> indunicos;

    for(int i=0;i<poblacion.size();i++) {
        string cadena=decimal(poblacion[i]);
        indunicos[cadena]=poblacion[i];
    }
    poblacion.clear();
    for(map<string,vector<int>>::iterator it=indunicos.begin();
        it!=indunicos.end();it++) {
        poblacion.push_back(it->second);
    }
}


void generapoblacion(vector<vector<int>> &poblacion,
    const vector<Producto> &productos) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<productos.size(); i++)
            individuo.push_back(rand()%LIMITE_CANTIDAD);
        if (!aberracion(individuo,productos)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<double> &supervivencia,
    const vector<Producto> &productos) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],productos);
    for (int i=0;i<poblacion.size();i++) {
        double superfit;
        superfit=(double)calculafitness(poblacion[i],productos)/sumafitness;
        supervivencia.push_back(superfit);
    }
}
void cargaruleta(vector<int >supervivencia,int *ruleta) {
    int cont=0;
    for (int i=0;i<supervivencia.size();i++)
        for (int j=0;j<supervivencia[i];j++) {
            ruleta[cont++]=i;
        }
}

int posAleatorio(const vector<double> &supervivencia) {
    double  aleatorio=(double)rand()/RAND_MAX;
    double acumulado=0;
    int pos=-1;
    for (int i=0;i<supervivencia.size();i++) {
        acumulado+=supervivencia[i];
        pos=i;
        if (acumulado>=aleatorio) return pos;
    }
    return pos;
}

void seleccion(vector<vector<int>>poblacion,vector<vector<int>> &padres,
   const vector<Producto> &productos ) {
    int ruleta[100]{-1};
    vector<double>supervivencia;
    calculasupervivencia(poblacion,supervivencia,productos);
    //cargaruleta(supervivencia,ruleta);
    int npadres=round(poblacion.size()*TSELECCION);

    for (int i=0;i<npadres;i++) {
        int posPadre=posAleatorio(supervivencia);
        if (posPadre!=-1)
            padres.push_back(poblacion[posPadre]);
        else i--;//si es que posPadre llega a ser -1
    }
    //muestrapoblacion(padres,paq);
}

void creahijo(vector<int>padre,vector<int>madre,
    vector<int>&hijo) {
    int posi=round(padre.size()*PCASAMIENTO);

    for (int i=0;i<posi;i++)
        hijo.push_back(padre[i]);
    for (int i=posi;i<madre.size();i++)
        hijo.push_back(madre[i]);
}

void casamiento(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    const vector<Producto> &productos) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,productos))
                    poblacion.push_back(hijo);
            }


        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        const vector<Producto> &productos){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [productos](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            for(int i=0;i<a.size();i++)
                suma += calculafitness(a, productos);
            for(int i=0;i<b.size();i++)
                sumb += calculafitness(b, productos);

            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    const vector<Producto> &productos) {
    int nmutaciones=round(padres[0].size()*TMUTACION);
    vector<int>mutacion{-3,-2,-1,0,1,2,3};
    for (int i=0;i<padres.size();i++) {
        int cont=0;
        while (cont<nmutaciones) {
            int gen=rand()%padres[i].size();
            //aqui hay que cambiar si son numeros enteros
            padres[i][gen]+=mutacion[rand()%mutacion.size()];
            cont++;
        }
        if (!aberracion(padres[i],productos))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    const vector<Producto> &productos) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            padres[i][j]=rand();
        }
        if (!aberracion(padres[i],productos))
            poblacion.push_back(padres[i]);
    }
}

int muestramejor(vector<vector<int>> poblacion,
        const vector<Producto> &productos){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],productos)<calculafitness(poblacion[i],productos))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],productos)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    return calculafitness(poblacion[mejor],productos);
}

void mochilaAG(const vector<Producto> &productos) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,productos);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,productos);
        cout << endl;
        seleccion(poblacion,padres,productos);
        casamiento(poblacion,padres,productos);
        mataclon(poblacion);
        mutacion((poblacion),padres,productos);
        //inversion(poblacion,padres,productos);

        regenerapoblacion(poblacion,productos);
        muestrapoblacion(poblacion,productos);
        muestramejor(poblacion,productos);

    }
}

int main() {
    vector<Producto> produtos{
        {"P1",5,1,4},
        {"P2",4,2,1},
        {"P3",6,3,2},
    };

    mochilaAG(produtos);

    return 0;
}
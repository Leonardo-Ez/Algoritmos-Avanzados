#include <iostream>
#include <vector>
#include <map>
#include <ctime>
#include <cmath>
#include <algorithm>
#define ITERACIONES 10
#define NUMIND 15
#define TSELECCION 0.5
#define PCASAMIENTO 0.5
#define TMUTACION 0.1
#define PRESUPUESTO_MAXIMO 70
using namespace  std;

struct Anuncio {
    string id;
    int costo;
    int alcance;
};

struct ParPotenciante {
    string id_1;
    string id_2;
    int bono;
};

int extraerPos(string id,const vector<Anuncio> &anuncios) {
    for (int i=0;i<anuncios.size();i++) {
        if (anuncios[i].id==id) return i;
    }
    return -1;
}

int potenciadoresTotales(vector<int> cromo,
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {
    int extra=0;
    for (int i=0;i<paresPotenciances.size();i++) {
        //si ambos están en el cromosoma, entonces aplicamos el potenciador
        int pos1=extraerPos(paresPotenciances[i].id_1,anuncios);
        int pos2=extraerPos(paresPotenciances[i].id_2,anuncios);
        if (cromo[pos1] and cromo[pos2]) extra+=paresPotenciances[i].bono;
    }
    return extra;
}

int calculafitness(vector<int>cromo,
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {
    //a mayor alcance, mejor
    int sumap=0;
    for(int i=0;i<cromo.size();i++) {
        sumap+=cromo[i]*anuncios[i].alcance;
    }
    //ahora aplicamos los potenciadores
    sumap+=potenciadoresTotales(cromo,anuncios,paresPotenciances);
    //a este punto ya se encuentra aplicado el potenciador
    return sumap;
}

bool aberracion(vector<int>ind,const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {
    //va a ser aberración si es que se pasa del presupuesto
    double costo=0;
    for (int i=0;i<ind.size();i++) {
        costo+=ind[i]*anuncios[i].costo;
    }
    if (costo>PRESUPUESTO_MAXIMO or costo==0) return true;//costo=0 significa que todos los genes fueron 0
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],anuncios,paresPotenciances)<<endl;
    }

}

int decimal(vector<int>ind) {
    int num=0;
    for (int i=0;i<ind.size();i++)
        num+=ind[i]*pow(2,i);
    return num;
}

void mataclon(vector<vector<int>> &poblacion) {
    map<int,vector<int>> indunicos;

    for(int i=0;i<poblacion.size();i++) {
        int dec=decimal(poblacion[i]);
        indunicos[dec]=poblacion[i];
    }
    poblacion.clear();
    for(map<int,vector<int>>::iterator it=indunicos.begin();
        it!=indunicos.end();it++) {
        poblacion.push_back(it->second);
    }
}


void generapoblacion(vector<vector<int>> &poblacion,
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<anuncios.size(); i++)
            individuo.push_back(rand()%2);
        if (!aberracion(individuo,anuncios,paresPotenciances)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<double> &supervivencia,const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {
    double sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],anuncios,paresPotenciances);
    for (int i=0;i<poblacion.size();i++) {
        double superfit;
        superfit=calculafitness(poblacion[i],anuncios,paresPotenciances)/sumafitness;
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





int seleccionarRuleta(const vector<double> &supervivencia) {
    int i=-1;
    double posRand=rand()/(double)RAND_MAX;
    double acumulador=0;
    for (const double &individuo:supervivencia) {
        acumulador+=individuo;   // individuo.probabilidad = fitness/fitnessTotal
        i++;
        if (acumulador>=posRand) break;
    }
    return i;
}

void seleccion(vector<vector<int>>poblacion,vector<vector<int>> &padres,
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances ) {
    vector<double>supervivencia;
    calculasupervivencia(poblacion,supervivencia,anuncios,paresPotenciances);
    //cargaruleta(supervivencia,ruleta);
    int npadres=round(poblacion.size()*TSELECCION);

    for (int i=0;i<npadres;i++) {
        int pos=seleccionarRuleta(supervivencia);
        if (pos!=-1) padres.push_back(poblacion[pos]);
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
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,anuncios,paresPotenciances))
                    poblacion.push_back(hijo);
            }


        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [anuncios,paresPotenciances](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            for(int i=0;i<a.size();i++)
                suma += calculafitness(a,anuncios,paresPotenciances);
            for(int i=0;i<b.size();i++)
                sumb += calculafitness(b, anuncios,paresPotenciances);

            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {
    int nmutaciones=round(padres[0].size()*TMUTACION);
    for (int i=0;i<padres.size();i++) {
        int cont=0;
        while (cont<nmutaciones) {
            int gen=rand()%padres[i].size();
            //aqui hay que cambiar si son numeros enteros
            if (padres[i][gen]==0) padres[i][gen]=1;
            else padres[i][gen]=0;
            cont++;
        }
        if (!aberracion(padres[i],anuncios,paresPotenciances))
            poblacion.push_back(padres[i]);
    }
}


int muestramejor(vector<vector<int>> poblacion,
    const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],anuncios,paresPotenciances)<calculafitness(poblacion[i],anuncios,paresPotenciances))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],anuncios,paresPotenciances)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    return calculafitness(poblacion[mejor],anuncios,paresPotenciances);
}

void mochilaAG(const vector<Anuncio> &anuncios,
    const vector<ParPotenciante> &paresPotenciances) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,anuncios,paresPotenciances);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,anuncios,paresPotenciances);
        cout << endl;
        seleccion(poblacion,padres,anuncios,paresPotenciances);
        casamiento(poblacion,padres,anuncios,paresPotenciances);
        mataclon(poblacion);
        mutacion((poblacion),padres,anuncios,paresPotenciances);
        regenerapoblacion(poblacion,anuncios,paresPotenciances);
        muestrapoblacion(poblacion,anuncios,paresPotenciances);
        muestramejor(poblacion,anuncios,paresPotenciances);

    }
}

int main() {

    vector<Anuncio> anuncios{
      {"A1",30,500},
      {"A2",20,300},
      {"A3",25,400},
      {"A4",15,200},
      {"A5",35,450},
      {"A6",10,150},
    };
    vector<ParPotenciante> paresPotenciantes{
        {"A1","A2",100},
        {"A3","A6",50},
        {"A2","A5",80},
    };
    mochilaAG(anuncios,paresPotenciantes);

    return 0;
}
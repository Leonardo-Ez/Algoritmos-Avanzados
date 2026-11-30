#include <iostream>
#include <vector>
#include <map>
#include <ctime>
#include <cmath>
#include <algorithm>
#define ITERACIONES 5
#define NUMIND 10
#define TSELECCION 0.3
#define PCASAMIENTO 0.5
#define TMUTACION 0.3

using namespace  std;




double calculafitness(vector<int>cromo,
    const vector<int> &pesos,
    vector<int> capacidades) {
    /*
     * usaremos el promedio de uso de todos los camiones
     */
    vector<int> capacidadesActuales=capacidades;
    int numPaquete=0;
    for (int i=0;i<cromo.size();i+=2) {//avanzamos de 2 en 2
        int n_camion=cromo[i]+(cromo[i+1]*2);
        capacidadesActuales[n_camion]-=pesos[numPaquete];//actualizamos la capacidad de ese camión
        numPaquete++;
    }

    double sumap=0;
    for (int i=0;i<capacidades.size();i++) {
        sumap+=(double)(capacidades[i]-capacidadesActuales[i])/capacidades[i];
    }
    //retornamos el porcentaje de uso promedio de cada camión
    return sumap/capacidades.size();
}



bool aberracion(vector<int>ind,const vector<int> &pesos,
    const vector<int> &capacidades) {
    //los genes se asignan de 2 en 2, cada par dice a que camión fue a parar
    //cada paquete, al ser de 2 bits representan indices del 0 al 3
    /*
     * Entonces, será aberración siempre y cuando un camión supere sus capacidades
     */
    vector<int> capacidadesActuales=capacidades;
    int numPaquete=0;
    for (int i=0;i<ind.size();i+=2) {//avanzamos de 2 en 2
        int n_camion=ind[i]+(ind[i+1]*2);//este es el indice del camión
        //entonces, verificamos si es que el paquete entra en ese camión, si es que no, entonces es aberración
        if ((capacidadesActuales[n_camion]-
            pesos[numPaquete])>=0) {
            capacidadesActuales[n_camion]-=pesos[numPaquete];//actualizamos la capacidad de ese camión
            numPaquete++;
            }
        else return true;//si es que no entra, esa solución no es valida
    }
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,
    const vector<int> &pesos,
    const vector<int> &capacidades) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],pesos,capacidades)<<endl;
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
    const vector<int> &pesos,
    const vector<int> &capacidades) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<pesos.size()*2; i++)
            individuo.push_back(rand()%2);
        if (!aberracion(individuo,pesos,capacidades)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<double> &supervivencia,
    const vector<int> &pesos,
    const vector<int> &capacidades) {

    double sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],pesos,capacidades);
    for (int i=0;i<poblacion.size();i++) {
        double superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],pesos,capacidades)/sumafitness);
        supervivencia.push_back(superfit);
    }
}
void cargaruleta(vector<double>supervivencia,int *ruleta) {
    int cont=0;
    for (int i=0;i<supervivencia.size();i++)
        for (int j=0;j<supervivencia[i];j++) {
            ruleta[cont++]=i;
        }
}



void seleccion(vector<vector<int>>poblacion,vector<vector<int>> &padres,
    const vector<int> &pesos,
     const vector<int> &capacidades) {
    int ruleta[100]{-1};
    vector<double>supervivencia;
    calculasupervivencia(poblacion,supervivencia,pesos,capacidades);
    cargaruleta(supervivencia,ruleta);
    int npadres=round(poblacion.size()*TSELECCION);

    for (int i=0;i<npadres;i++) {
        int ticket=rand()%100;
        if (ruleta[ticket]!=-1)
            padres.push_back(poblacion[ruleta[ticket]]);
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
    const vector<int> &pesos,
    const vector<int> &capacidades) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,pesos,capacidades))
                    poblacion.push_back(hijo);
            }


        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
    const vector<int> &pesos,
    const vector<int> &capacidades){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [pesos,capacidades](const vector<int>& a, const vector<int>& b) {
            double suma=0, sumb=0;
            for(int i=0;i<a.size();i++)
                suma += calculafitness(a, pesos,capacidades);
            for(int i=0;i<b.size();i++)
                sumb += calculafitness(b, pesos,capacidades);

            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    const vector<int> &pesos,
    const vector<int> &capacidades) {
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
        if (!aberracion(padres[i],pesos,capacidades))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    const vector<int> &pesos,
    const vector<int> &capacidades) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            if (padres[i][j]==0) padres[i][j]=1;
            else padres[i][j]=0;
        }
        if (!aberracion(padres[i],pesos,capacidades))
            poblacion.push_back(padres[i]);
    }
}

double muestramejor(vector<vector<int>> poblacion,
    const vector<int> &pesos,
    const vector<int> &capacidades){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],pesos,capacidades)<calculafitness(poblacion[i],pesos,capacidades))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],pesos,capacidades)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    int paquete=0;
    for(int i=0;i<poblacion[mejor].size();i+=2) {
        int camion=poblacion[mejor][i]+(poblacion[mejor][i+1]*2);
        cout<<"Paquete:"<<paquete+1<<"->"<<camion+1<<endl;
        paquete++;
    }

    cout << endl;
    return calculafitness(poblacion[mejor],pesos,capacidades);
}

void mochilaAG(const vector<int> &pesos,
    const vector<int> &capacidades) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,pesos,capacidades);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,pesos,capacidades);
        cout << endl;
        seleccion(poblacion,padres,pesos,capacidades);
        casamiento(poblacion,padres,pesos,capacidades);
        mataclon(poblacion);
        mutacion((poblacion),padres,pesos,capacidades);
        inversion(poblacion,padres,pesos,capacidades);

        regenerapoblacion(poblacion,pesos,capacidades);
        muestrapoblacion(poblacion,pesos,capacidades);
        muestramejor(poblacion,pesos,capacidades);

    }
}

int main() {
    vector<int> pesos{150,100,180,50,120,10};
    vector<int> capacidades{250,200,200,100};

    mochilaAG(pesos,capacidades);

    return 0;
}
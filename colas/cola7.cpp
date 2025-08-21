#include <iostream>
using namespace std;
#include <random>
#include <time.h>
// Operaciones básicas de Colas, faltan validaciones
// Elaborado por Lia Mendoza

struct cliente{
   int idCli;
   int tiempoPro;
   int prioridad;
   int categoria;
   int aleatorio;
   cliente *prox;
   };

int generar_tiempo_id(int limiteinf, int limitesup) {
  static default_random_engine generador(time(nullptr));
  uniform_int_distribution<int> distribucion(limiteinf, limitesup);
  return distribucion(generador);
}

cliente* crearCola(){
    cliente *nuevo = new cliente;
    nuevo->idCli = generar_tiempo_id(100,999);
    nuevo->tiempoPro = generar_tiempo_id(1,60);
    nuevo->prioridad=generar_tiempo_id(1,2);//1 es baja y 2 alta
    nuevo->categoria=generar_tiempo_id(0,1);//0 es nuevo y 1 es frecuente
    nuevo->aleatorio=generar_tiempo_id(1,10);//par para cola 1 e impar para cola 2
    nuevo->prox = NULL;
    return nuevo;
}


bool colaVacia(cliente *col){
    return col==NULL;
}

cliente*  primeroCola(cliente *col){
   if (!colaVacia(col))
      return col;
   else   
      return NULL;  
}

void Encolar(cliente **col){
   cliente *nuevo = crearCola();
 
   if (colaVacia(*col)) {
       *col = nuevo;
    } 
    else {
       cliente *auxiliar = *col;
       while (auxiliar->prox != NULL) {
           auxiliar = auxiliar->prox;
       }
        auxiliar->prox = nuevo;
  }
   
}

void Desencolar(cliente **col){
     if (!colaVacia(*col))
        *col=(*col)->prox;
     else
       cout<<"Cola vacia no hay clientes por atender "<<endl;
}

void llenarCola(cliente **col, string mensaje){
 int cantidad,i;
  cout<<"Indica cantidad de clientes a colocar en la cola " << mensaje <<":";
  cin>>cantidad; i=0;
  while (i != cantidad) {
      Encolar(*&col);
      i++;
   }

}

void mostrarCola(cliente *col){
  cliente *auxiliar; 
  while (!colaVacia(col)) {
       auxiliar=primeroCola(col);
       cout<<"_______________________________________"<<endl;
       cout<<"ID cliente: "<<auxiliar->idCli<<endl; 
       cout<< "Tiempo estimado : "<<auxiliar->tiempoPro<<endl;
       cout<< "prioridad de cliente: "<<auxiliar->prioridad<<endl;
       cout<< "Cantegoria: "<<auxiliar->categoria<<endl;
       cout<<"_______________________________________"<<endl;
       
       Desencolar(&col);
  }
}


int cantidadClientes(cliente *col){
    int cantidad=0;
    while (!colaVacia(col)) {
       cantidad++;
       Desencolar(&col);
    }
   return cantidad;
}

int cantidadTiempo(cliente *col){
    int tiempoTotal=0; cliente *auxiliar=NULL;
    while (!colaVacia(col)) {
       auxiliar=primeroCola(col);
       tiempoTotal+=auxiliar->tiempoPro;
       Desencolar(&col);
    }
    return tiempoTotal;
}

int altaprioridad(cliente *col){
    int alta2=0;
    while (!colaVacia(col)){
        if(primeroCola(col)->prioridad==2){
                alta2++;
                Desencolar(&col);}
                else{
                    Desencolar(&col);
                }
        }
    
    cout<<"Cantidad de clientes alta:"<<alta2<<endl;
    return alta2;
}


int categoriaFRECUENTE(cliente *col){
    int frecuente=0;
    while(!colaVacia(col)){
        if(primeroCola(col)->categoria==1){
            frecuente++;
            Desencolar(&col);}

            else{
                Desencolar(&col);}
    }
}

int aleatorio(cliente *col){
    int aletoriosuma=0;
    while(!colaVacia(col)){
        if(primeroCola(col)->aleatorio % 2==0){
            aletoriosuma++;
            Desencolar(&col);}
            else{
                Desencolar(&col);}
    }
    return aletoriosuma;
}

void cola(cliente **col1, cliente **col2){
    //tiempos
    int temp1=cantidadTiempo(*col1);
    int temp2=cantidadTiempo(*col2);
    //prioridades
    int altacol1=altaprioridad(*col1);
    int altacol2=altaprioridad(*col2);
    //Categoria
    int clientefrecuente1=categoriaFRECUENTE(*col1);
    int clientefrecuente2=categoriaFRECUENTE(*col2);
    //cantidad clientes
    int clientes1=cantidadClientes(*col1);
    int clientes2=cantidadClientes(*col2);
    //aleatorio de con numeros pares wiwiwi
    int aleatorio1=aleatorio(*col1);
    int aleatorio2=aleatorio(*col2);

    if(temp1>temp2){
        Encolar(&*col2);
        cout<<"La cola con menor tiempo es la cola 2 "<<temp2<<"min"<<endl;
        }
    if(temp2>temp1){
        Encolar(&*col1);
        cout<<"La cola con menor tiempo es la cola 1 "<<temp1<<"min"<<endl;
        }
    
    //tiempos iguales comparacion prioridades
    if(temp1==temp2 && altacol1!=altacol2){
        if(altacol1>altacol2){
                Encolar(&*col1);
                cout<<"La cola con mayor prioridad es la cola 1 "<<altacol1<<"clientes"<<endl;
            }
        if(altacol1<altacol2){
                Encolar(&*col2);
                cout<<"La cola con mayor prioridad es la cola 2 "<<altacol2<<"clientes"<<endl;
            }
    }
    //tiempos iguales  prioridades iguales comparacion de clientes frecuentes
    if(temp1==temp2 && altacol1==altacol2 && clientefrecuente1!=clientefrecuente2){
        if(clientefrecuente1>clientefrecuente2){
                Encolar(&*col1);
                cout<<"La cola con clientes mas frecuentes es la cola 1 "<<clientefrecuente1<<"clientes"<<endl;
                }

        if(clientefrecuente1<clientefrecuente2){
            Encolar(&*col2);
            cout<<"La cola con mayor prioridad es la cola 2 "<<altacol2<<"clientes"<<endl;
            }
    }
    //tiempos iguales  prioridades iguales clientes frecuantes iguales cantidad de clientes comparacion
    if(temp1==temp2 && altacol1==altacol2 && clientefrecuente1==clientefrecuente2 && clientes1!=clientes2){
        if(clientes1>clientes2){
            Encolar(&*col2);
            cout<<"La cola con  mas clientes es la cola 1 "<<clientes1<<"clientes"<<endl;
                }

        if(clientes1<clientes2){
            Encolar(&*col1);
            cout<<"La cola con mas clientes es la cola 2 "<<clientes2<<"clientes"<<endl;}
    }
    //TODO IGUAL 
    if(clientes1==clientes2 && clientefrecuente1==clientefrecuente2 && altacol1==altacol2 && clientes1==clientes2){
        if (aleatorio1>aleatorio2){
            Encolar(&*col1);}
            else{
                Encolar(&*col2);
            }
    }

}


main(){
    cliente *cli1 = NULL;
    cliente *cli2 = NULL;
    llenarCola(&cli1, "uno");
    llenarCola(&cli2,"dos");

    cout<<"Personas formadas en la cola 1: "<<endl;
    mostrarCola(cli1);
    cout<<"Personas formadas en la cola 2: "<<endl;
    mostrarCola(cli2);
    cout<<endl;
    cola(&cli1,&cli2);




    

}
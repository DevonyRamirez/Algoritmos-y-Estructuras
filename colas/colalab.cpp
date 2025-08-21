#include <iostream>
using namespace std;
// Operaciones básicas de Colas, faltan validaciones
// Elaborado por Lia Mendoza

struct Cola{
   int   dato;
   Cola *prox;
};

struct Pila{
    int dato;
    Pila *prox;
};

Pila* crearPila(int valor){
    Pila *nuevo = new Pila;
    nuevo->dato = valor;
    nuevo->prox = NULL;
    return nuevo;
}

bool PilaVacia(Pila *pila){
    return pila==NULL;
}

Pila*  Tope(Pila *pila){
    if (!PilaVacia(pila))
        return pila; 
    else   
        return nullptr;    
}

void Apilar(Pila **pila, int valor){
    Pila *nuevo = crearPila(valor);
    nuevo->prox=*pila;
    *pila=nuevo;
}

void Desapilar(Pila **pila){
    if (!PilaVacia(*pila))
         *pila = (*pila)->prox; 
    else
        cout<<"Pila vacia imposible desapilar "<<endl;
}

Cola* crearCola(int valor){
    Cola *nuevo = new Cola;
    nuevo->dato = valor;
    nuevo->prox = NULL;
    return nuevo;
}

bool ColaVacia(Cola *col){
    return col==NULL;
}

Cola*  PrimeroCola(Cola *col){
   if (!ColaVacia(col))
      return col; 
   else   
      return nullptr;    
}

void Encolar(Cola **col, int valor){
   Cola *nuevo = crearCola(valor);
 
   if (ColaVacia(*col)) {
       *col = nuevo;
    } 
    else {
       Cola *auxiliar = *col;
       while (auxiliar->prox != NULL) {
           auxiliar = auxiliar->prox;
       }
       auxiliar->prox = nuevo;
  }
   
}

void Desencolar(Cola **col){
     if (!ColaVacia(*col))
        *col=(*col)->prox;
     else
       cout<<"Cola vacia imposible desencolar "<<endl;
}

// no es primitiva
void mostrarCola(Cola *col){
  if (ColaVacia(col))
     cout<<"La cola esta vacía "<<endl;
  else
     {
        while (!ColaVacia(col)) {
            cout <<PrimeroCola(col)->dato<< "  ";
            Desencolar(&col);
         }
         cout<<endl;
     }    
}
void mostrarPila(Pila *pila){
    while (!PilaVacia(pila)) {
        cout <<Tope(pila)->dato<< "  ";
        Desapilar(&pila);
    }
}
// no es primitiva
void llenarCola(Cola **col){
  int cantidad,i,valor; 
  cout<<"Indica cantidad de elementos a ser colocados en la Cola: ";
  cin>>cantidad; i=0;
  while (i != cantidad) {
      cout << "Indica valor a colocar: ";
      cin>>valor;
      Encolar(*&col,valor);
      i++;
   }

}

void invertirn(Cola *col){
    int n, cont=0;
    Cola *colainvertida=nullptr;
    cout<<"Imgrese el valor n para invertir"<<endl;
    cin>>n;

    Pila *aux=NULL;

    while(!ColaVacia(col)&& cont!=n){
        int valor =PrimeroCola(col)->dato;
        Apilar(&aux,valor);
        Desencolar(&col);
        cont++;
        }
    while(!PilaVacia(aux)){
        int valorp=Tope(aux)->dato;
        Encolar(&colainvertida,valorp);
        Desapilar(&aux);
    }
        
    while(!ColaVacia(col)){
        Encolar(&colainvertida,PrimeroCola(col)->dato);
        Desencolar(&col);}


    mostrarCola(colainvertida);
}




main(){
Cola *cola = NULL;
llenarCola(&cola);
cout<<"Contenido de la Cola: "<<endl;
mostrarCola(cola);
invertirn(cola);





}
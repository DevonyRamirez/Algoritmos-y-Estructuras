#include <iostream>
using namespace std;
// Operaciones básicas de Pilas
// Elaborado por Lia Mendoza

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

void mostrarPila(Pila *pila){
    while (!PilaVacia(pila)) {
        cout <<Tope(pila)->dato<<endl;
        Desapilar(&pila);
    }
}

void copiar(Pila *pila){
    Pila *aux=NULL;
    Pila *copia= NULL;

    while(!PilaVacia(pila)){
        Apilar(&aux, Tope(pila)->dato);
        Desapilar(&pila);
        }

    while(!PilaVacia(aux)){
        Apilar(&copia, Tope(aux)->dato);
        Desapilar(&aux);
        }
    
    cout<<endl;
    cout<<"Copia: "<<endl;
    mostrarPila(copia);

}
main(){
    int cantidad,i,valor; 
    Pila *pila = NULL;
    cout<<"Indica cantidad de elementos a ser colocados en la pila 1: ";
    cin>>cantidad; i=0;
    while (i != cantidad) {
        cout << "Indica valor a colocar: ";
        cin>>valor;
        Apilar(&pila,valor);
        i++;
    }
    cout<<"Pila 1 sin copiar"<<endl;
    mostrarPila(pila);
    copiar(pila);
    cout<<endl;
    cout<<"Verificar si pila 1 sigue igual:"<<endl;
    mostrarPila(pila);
}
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

void comprobar2pilasiguales(Pila *pila1, Pila *pila2 ){
    Pila *iguales=NULL;

    while(!PilaVacia(pila1) && !PilaVacia(pila2) && Tope(pila1)->dato==Tope(pila2)->dato){
        Apilar(&iguales,Tope(pila1)->dato);
        Desapilar(&pila1);
        Apilar(&iguales,Tope(pila2)->dato);
        Desapilar(&pila2);
        }
        
    if(PilaVacia(pila1) && PilaVacia(pila2)){
        cout<<"son iguales"<<endl;}
    else{
        cout<<"No son iguales "<<endl;}
    
}

main(){
    int cantidad,i,valor; 
    Pila *pila1 = NULL;
    Pila *pila2 = NULL;
    cout<<"Indica cantidad de elementos a ser colocados en la pila 1: ";
    cin>>cantidad; i=0;
    while (i != cantidad) {
        cout << "Indica valor a colocar: ";
        cin>>valor;
        Apilar(&pila1,valor);
        i++;
    }
    cout<<"Indica cantidad de elementos a ser colocados en la pila 2: ";
    cin>>cantidad; i=0;
    while (i != cantidad) {
        cout << "Indica valor a colocar: ";
        cin>>valor;
        Apilar(&pila2,valor);
        i++;
    }

mostrarPila(pila1);
cout<<endl;
mostrarPila(pila2);
comprobar2pilasiguales(pila1,pila2);


}
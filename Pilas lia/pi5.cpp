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
        cout <<Tope(pila)->dato<< "  ";
        Desapilar(&pila);
    }
}

void ordenarAscendente(Pila *pila) {
    Pila *pilaAux = NULL;

    while (!PilaVacia(pila)) {
        int temp = Tope(pila)->dato;
        Desapilar(&pila);

        while (!PilaVacia(pilaAux) && Tope(pilaAux)->dato < temp) {
            Apilar(&pila, Tope(pilaAux)->dato);
            Desapilar(&pilaAux);
        }
        Apilar(&pilaAux, temp);
    }

    while (!PilaVacia(pilaAux)) {
        Apilar(&pila, Tope(pilaAux)->dato);
        Desapilar(&pilaAux);
    }
    mostrarPila(pila);

}

void ordenarDescendente(Pila *pila) {
    Pila *pilaAux = NULL;

    while (!PilaVacia(pila)) {
        int temp = Tope(pila)->dato;
        Desapilar(&pila);

        while (!PilaVacia(pilaAux) && Tope(pilaAux)->dato > temp) {
            Apilar(&pila, Tope(pilaAux)->dato);
            Desapilar(&pilaAux);
        }
        Apilar(&pilaAux, temp);
    }

    while (!PilaVacia(pilaAux)) {
        Apilar(&pila, Tope(pilaAux)->dato);
        Desapilar(&pilaAux);
    }
    cout<<"el minimo elemento de la pilita es: "<< Tope(pila)->dato<<endl;

}

main(){
    int cantidad,i,valor; 
    Pila *pila = NULL;
    cout<<"Indica cantidad de elementos a ser colocados en la pila: ";
    cin>>cantidad; i=0;
    while (i != cantidad) {
        cout << "Indica valor a colocar: ";
        cin>>valor;
        Apilar(&pila,valor);
        i++;
    }

mostrarPila(pila);
cout<<endl;
ordenarDescendente(pila);
cout<<endl<<"la pilita original no modificada: "<<endl;
mostrarPila(pila);
}
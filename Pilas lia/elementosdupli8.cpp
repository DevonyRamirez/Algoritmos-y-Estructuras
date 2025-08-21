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
bool buscarElemento(Pila *pila, int valor) {
    while (!PilaVacia(pila)) {
        if (Tope(pila)->dato == valor) {
            return true;
        }
        else
            Desapilar(&pila);
    }
    return false;
}


void eliminarDuplicados(Pila **pila) {
    Pila *aux = NULL;        
    Pila *duplis = NULL;    

    while (!PilaVacia(*pila)) {
        int dato = Tope(*pila)->dato; 
        Desapilar(pila); 

        if (!buscarElemento(duplis, dato)) {
            Apilar(&aux, dato); 
        }
        Apilar(&duplis, dato);
    }
    while (!PilaVacia(aux)) {
        Apilar(pila, Tope(aux)->dato);
        Desapilar(&aux);
    }
}

void eliminarDuplicadosdevo(Pila **pila) {
    Pila *aux = NULL;        
    Pila *duplis = NULL;
    int comparar;    

    while (!PilaVacia(*pila)) {
        comparar=Tope(*pila)->dato;
        Desapilar(pila);
        
        if (!buscarElemento(duplis,comparar)) {
            Apilar(&aux,comparar); 
        }
        Apilar(&duplis, comparar);
    }
    while (!PilaVacia(aux)) {
        Apilar(pila, Tope(aux)->dato);
        Desapilar(&aux);
    }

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
cout<<"eliminaremos duplicados "<<endl;
eliminarDuplicadosdevo(&pila);
cout<<endl;
mostrarPila(pila);

}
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

Pila *Voltearpila(Pila *pila){
    Pila *pilaaux=NULL;
    while(!PilaVacia(pila)){
        Apilar(&pilaaux,Tope(pila)->dato);
        Desapilar(&pila);
    }
    return pilaaux;
}


void Duplicarpila(Pila **pila){
    if (!PilaVacia(*pila)){
        Pila *aux=Voltearpila(*pila);
            while(!PilaVacia(aux)){
                Apilar(pila,Tope(aux)->dato);
                Desapilar(&aux);
            }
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


cout<<"Duplicaremos sus elementos: "<<endl;
Duplicarpila(&pila);
cout<<endl;
mostrarPila(pila);

}


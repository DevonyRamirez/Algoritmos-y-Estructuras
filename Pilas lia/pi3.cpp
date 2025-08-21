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


void intercambiar2(Pila *pila){
    Pila *pila1=NULL;
    Pila *pila2=NULL;

    if(!PilaVacia(pila)){
        cout<<"intercambiaremos sus dos primeros elementos: "<<endl;
        //pila1
        Apilar(&pila1,Tope(pila)->dato);
        Desapilar(&pila);
        //pila2
        Apilar(&pila2,Tope(pila)->dato);
        Desapilar(&pila);



        Apilar(&pila,Tope(pila1)->dato);
        Desapilar(&pila1);
        Apilar(&pila,Tope(pila2)->dato);
        Desapilar(&pila2);

        mostrarPila(pila);}
        else{
            cout<<"No hay nada chico deje la guebonada"<<endl;}
        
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

intercambiar2(pila);
cout<<endl;

}
#include <iostream>
using namespace std;

//Elaborado por Lia Mendoza

// Definicion de la estructura de un nodo de lista doblemente enlazada
struct Nodo {
    int dato;
    Nodo *previo;
    Nodo *prox;
};

// Funcion para crear un nuevo nodo de lista doblemente enlazada
Nodo* crearNodo(int dato) {
    Nodo *nuevo = new Nodo;
    nuevo->dato = dato;
    nuevo->previo = NULL;
    nuevo->prox = NULL;
    return nuevo;
}

// Funcion para insertar un elemento al principio de una lista doblemente enlazada
void insertarInicio(Nodo **inicio, int valor) {
    Nodo *nuevo = crearNodo(valor);
    nuevo->prox = *inicio;
    if (*inicio != NULL) {
        (*inicio)->previo = nuevo;
    }
   *inicio = nuevo;
}

// Funcion para comprobar si una lista doblemente enlazada esta vacia
bool listaVacia(Nodo *inicio) {
    return inicio == NULL;
}

// Funcion para mostrar el contenido de una lista doblemente enlazada
void mostrarLista(Nodo *inicio) {
    if (!listaVacia(inicio)) {
    Nodo *actual = inicio;
    while (actual != NULL) {
        cout << actual->dato << "->"; 
        actual = actual->prox;
    }
    cout<<"NULL"<<endl;
    } else {
        cout << "La lista esta vacia" << endl;
    }
}

// Funcion para eliminar un elemento de una lista doblemente enlazada
void eliminar(Nodo **inicio, int dato) {
  Nodo *actual = *inicio;

    if (listaVacia(*inicio))
        cout<<"Lista esta vacia"<<endl;
    else {   
        while (actual != NULL && actual->dato != dato) {
                actual = actual->prox;
            } 

          // Si el elemento no se encuentra en la lista
            if (actual == NULL) 
                    cout<<"El elemento no existe en la lista: ";
            else {
                  // Si el elemento a eliminar es el primero de la lista
                    if (actual->previo == NULL){
                       *inicio = actual->prox;
                        if (*inicio != NULL)
                            (*inicio)->previo=NULL;

                        }
                    else {
                    if (actual->prox == NULL)  //si es el ultimo
                        actual->previo->prox= NULL;
                    else
                    { // si es cualquier posicion
                        actual->previo->prox = actual->prox;
                        actual->prox->previo = actual->previo;
                    }
                }                 
                
                // Liberamos la memoria del nodo eliminado
                delete actual;
            } 
    }
}    

// Funcion para buscar un elemento en una lista doblemente enlazada
bool buscar(Nodo *inicio, int dato) {
    Nodo *actual = inicio;
    while (actual != NULL && actual->dato != dato) {
    actual = actual->prox;
    }

  // Si el elemento se encuentra en la lista
    return actual != NULL;
}


void insertarUltimo(Nodo **inicio, int valor) 
{

   Nodo *nuevo = crearNodo(valor);
    
  // Si la lista esta vacia
    if (listaVacia(*inicio))
       *inicio = nuevo;
    else 
    {

       // Recorremos la lista hasta el ultimo nodo
       Nodo *actual = *inicio;
        while (actual->prox != NULL) {
            actual = actual->prox;
        }

      // Insertamos el nuevo nodo al final de la lista
        actual->prox = nuevo;
        actual->prox->previo = actual;
    }
}

// No es una operacion basica, es para imprimir de derecha a izquierda
void moverIZD (Nodo *inicio){
 Nodo *actual;

    actual = inicio;
    while (actual->prox != NULL)
    {
        actual=actual->prox;
    } 
    while (actual  != NULL){
        cout<<actual->dato<<"->";
        actual=actual->previo;
    }

    cout<<"inicio"<<endl;


}

void llenarLista(Nodo **inicio, string mensaje){
    int cantidad,i=1,valor;
    cout<<"Indica cantidad de nodos a ser colocados  en la "<<mensaje;
    cin>>cantidad;
    while (i <= cantidad) {
            cout<<"Indica valor: ";
            cin>>valor;
            insertarInicio(*&inicio,valor);
            i++;
    }
}

void evaluar(Nodo **inicio, Nodo** inicioim, Nodo ** iniciopar){
    Nodo *aux = *inicio;
    int contador = 1;
    while(aux != NULL){
        if(contador %2 !=0){
            insertarInicio(*&inicioim, aux->dato);
        }
        else{
            insertarInicio(*&iniciopar, aux->dato);
        }
        aux=aux->prox;
        contador++;
    }
}

main() {
    Nodo *primero1 = NULL;
    Nodo *primeropar = NULL;
    Nodo *primeroimpar= NULL;

    llenarLista(&primero1, "Lista 1 ");

    mostrarLista(primero1);
    evaluar(&primero1, &primeroimpar, &primeropar);

    cout<<"lista de posiciones impares: "<<endl;
    mostrarLista(primeroimpar);

    cout<<"lista de posiciones pares: "<<endl;
    mostrarLista(primeropar);


}
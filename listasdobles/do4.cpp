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
int buscar(Nodo *inicio, int dato) {
    Nodo *actual = inicio;
    int index = 1;
    while (actual != NULL && actual->dato != dato) {
    actual = actual->prox;
    index++;
    }

  // Si el elemento se encuentra en la lista
    return index;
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
int par(Nodo *inicio1){
    Nodo *aux1 = inicio1;
    int variable=0;
    while ((aux1!=NULL)){
        if((aux1->dato%2==0)&& (variable < aux1->dato)){
            variable=aux1->dato;}
            aux1=aux1->prox;
        }
    cout<<"El numero par mayor es: "<<variable<<endl;
    return variable;
    }

int impar(Nodo *inicio2){
    Nodo *aux2 = inicio2;
    int variable;
    bool encontradin = false;

    while ((aux2!=NULL)){
        if((aux2->dato%2!=0) && (variable > aux2->dato)){
            if (!encontradin && aux2->dato%2!=0){
                variable = aux2->dato;
                encontradin = true;
                }
            variable=aux2->dato;}
            aux2=aux2->prox;
        }
    return variable;
    }


void intercambiar(Nodo **inicio1, Nodo **inicio2){
    Nodo *aux1=*inicio1;
    Nodo *aux2=*inicio2;

    int ola;

    int indice1 = buscar(*inicio1,par(*inicio1));
    int indice2 = buscar(*inicio2,impar(*inicio2));
    int cont1=1, cont2=1;

    while(aux1!=NULL && cont1<indice1){
        aux1=aux1->prox;
        cont1++;
    }
    while(aux2!=NULL && cont2<indice2){
        aux2=aux2->prox;
        cont2++;
    }
    ola=aux1->dato;
    aux1->dato=aux2->dato;
    aux2->dato=ola;
    
    

}




main() {
    Nodo *primero1 = NULL;
    Nodo *primero2 = NULL;
    

    llenarLista(&primero1, "Lista 1 ");
    llenarLista(&primero2, "Lista 1 ");
    

    mostrarLista(primero1);
    mostrarLista(primero2);
    

    intercambiar(&primero1,&primero2);
    mostrarLista(primero1);
    mostrarLista(primero2);

//Dadas dos listas calcular en la primera lista el valor mínimo impar y luego intercambiarlo con el valor máximo par de la segunda lista

    
    
}
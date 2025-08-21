//5) Implementar una función o procedimiento que combine dos colas ordenadas en una sola cola
//ordenada (no hay que aplicar ningún algoritmo de ordenamiento, sólo a través del recorrido).
//Ejemplo: sean C1= {1,2,3,4,4,7} y C2={1,2,5,6,8,8,9} el resultado es:

//C3= {1,2,3,4,5,6,7,8,9}
#include <iostream>
using namespace std;
// Operaciones básicas de Colas, faltan validaciones
// Elaborado por Lia Mendoza

struct Cola{
   int   dato;
   Cola *prox;
};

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

bool ExisteEnCola(Cola *c, int valor) {
       
    bool encontrado = false;
    while (!ColaVacia(c)) {
        if (PrimeroCola(c)->dato == valor) {
            encontrado = true;
        }
        Desencolar(&c);
    }
    
    return encontrado;
}

Cola* EliminarRepetidos(Cola *c) {
    Cola *nuevaCola=nullptr;
    
    while (!ColaVacia(c)) {
        int valor = PrimeroCola(c)->dato;
        Desencolar(&c);
        if (ExisteEnCola(c, valor)==false) {
            Encolar(&nuevaCola, valor);
        }
       
    }

    return nuevaCola;
}

void todosordenados(Cola *c1, Cola *c2) {
    Cola *c3 = nullptr; 
    while (!ColaVacia(c1) && !ColaVacia(c2)) {
        if (PrimeroCola(c1)->dato == PrimeroCola(c2)->dato) {
            Encolar(&c3, PrimeroCola(c1)->dato);
            Desencolar(&c1);
            Desencolar(&c2);
        } 
        else if (PrimeroCola(c1)->dato < PrimeroCola(c2)->dato) {
            Encolar(&c3, PrimeroCola(c1)->dato);
            Desencolar(&c1);
        } 
        else {
            Encolar(&c3, PrimeroCola(c2)->dato);
            Desencolar(&c2);
        }
    }

    
    while (!ColaVacia(c1)) {
        Encolar(&c3, PrimeroCola(c1)->dato);
        Desencolar(&c1);
    }
    while (!ColaVacia(c2)) {
        Encolar(&c3, PrimeroCola(c2)->dato);
        Desencolar(&c2);
    }


    // Mostrar la cola resultante

    c3= EliminarRepetidos(c3);
    mostrarCola(c3);
}





main(){
 
Cola *cola1 = NULL;
Cola *cola2 = NULL;

llenarCola(&cola1);
llenarCola(&cola2);
cout<<"Contenido de la Cola1: "<<endl;
mostrarCola(cola1);
cout<<"Contenido de la Cola2: "<<endl;
mostrarCola(cola2);
todosordenados(cola1,cola2);

}
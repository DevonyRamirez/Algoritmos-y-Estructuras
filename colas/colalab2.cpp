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

void paresimpares(Cola **col){
    Cola *pares=nullptr;
    Cola *impares=nullptr;
    Cola *nueva=nullptr;
    while(!ColaVacia(*col)){
        if(PrimeroCola(*col)->dato%2==0){
            Encolar(&pares,PrimeroCola(*col)->dato);
            Desencolar(*&col);
        }
        else{
            Encolar(&impares,PrimeroCola(*col)->dato);
            Desencolar(*&col);
        }
    }
    while(!ColaVacia(pares)){
        Encolar(&nueva,PrimeroCola(pares)->dato);
        Desencolar(&pares);
    }
    while(!ColaVacia(impares)){
        Encolar(&nueva,PrimeroCola(impares)->dato);
        Desencolar(&impares);
    }

    mostrarCola(nueva);
}

main(){
Cola *cola = NULL;
llenarCola(&cola);
cout<<"Contenido de la Cola: "<<endl;
mostrarCola(cola);
paresimpares(&cola);
}
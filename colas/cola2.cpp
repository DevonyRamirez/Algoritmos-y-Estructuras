#include <iostream>
using namespace std;
//2)Escribir un procedimiento que reemplace todos los elementos de un valor dado en una cola con
//otro valor especificado, ambos valores proporcionados por el usuario.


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

void intercambiar(Cola *c, int usuario, int cambiar){
    while(!ColaVacia(c)){
        int valor=PrimeroCola(c)->dato;
            if (valor!=usuario){
                Desencolar(&c);
                }
            else{
                PrimeroCola(c)->dato=cambiar;
                Desencolar(&c);
            }
            
    }
}


main(){
int usuario, cmabiar;
Cola *cola = NULL;
llenarCola(&cola);
cout<<"Contenido de la Cola: "<<endl;
mostrarCola(cola);
cout<<"Elemento que quieres cambiar de la cola: "<<endl;
cin>>usuario;
cout<<"Elemento a colocar en la cola "<<endl;
cin>>cmabiar;
intercambiar(cola,usuario,cmabiar);
mostrarCola(cola);
}
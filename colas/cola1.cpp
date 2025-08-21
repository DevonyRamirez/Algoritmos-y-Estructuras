//Desarrolla una función que divida una cola en dos colas, una con la primera mitad de los elementos
//y otra con la segunda mitad.
#include <iostream>
using namespace std;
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
//Desarrolla una función que divida una cola en dos colas, una con la primera mitad de los elementos
//y otra con la segunda mitad.
int contarelementos(Cola *c){
    int k=0;
    while(!ColaVacia(c)){
        k++;
        Desencolar(&c);
        
        }
    return k;
}




void mitades(Cola *c){
    Cola *c1 = NULL;  
    Cola *c2 = NULL;

    int total = contarelementos(c);
    
    // Calculamos la mitad
    int mitad = total / 2;
    
    int k=0;
    while(k < mitad){
        Encolar(&c1, PrimeroCola(c)->dato); 
        Desencolar(&c);
        k++;
    }

    
    while (!ColaVacia(c)) {
        Encolar(&c2, PrimeroCola(c)->dato);  
        Desencolar(&c); 
    }

    mostrarCola(c1);  
    mostrarCola(c2);  
}
            

main(){
Cola *cola = NULL;
llenarCola(&cola);
cout<<"Contenido de la Cola: "<<endl;
mostrarCola(cola);
mitades(cola);




}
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
void fusion(Cola **c1, Cola **c2){
    Cola *fusion=NULL;
    int inicial, final;
    cout<<"Ingrese el valor inicial: "<<endl;
    cin>> inicial;
    cout<<"Ingrese el valor final: "<<endl;
    cin>> final;
    while (!ColaVacia(*c1)){
        if(PrimeroCola(*c1)->dato!=inicial){
            Encolar(&fusion,PrimeroCola(*c2)->dato);
            Desencolar(&*c2);
            Desencolar(&*c1);} 
        else {
            Encolar(&fusion, PrimeroCola(*c1)->dato);
            Desencolar(&*c1);  // Quitamos el inicial de *c1

            while (!ColaVacia(*c1) && PrimeroCola(*c1)->dato != final) {
                Encolar(&fusion, PrimeroCola(*c1)->dato);
                Desencolar(&*c1);
            }
            if (!ColaVacia(*c1) && PrimeroCola(*c1)->dato == final) {
                Encolar(&fusion, PrimeroCola(*c1)->dato);
                Desencolar(&*c1);
            }
            break; 
        }
    }
    while(!ColaVacia(*c2)){
        Encolar(&fusion,PrimeroCola(*c2)->dato);
        Desencolar(&*c2);}  


    mostrarCola(fusion);
}   

    


main(){
 
Cola *cola1 = NULL;
llenarCola(&cola1);
Cola *cola2 = NULL;
llenarCola(&cola2);
cout<<"Contenido de la Cola1: "<<endl;
mostrarCola(cola1);
cout<<"Contenido de la Cola1: "<<endl;
mostrarCola(cola2);
fusion(&cola1,&cola2);

}
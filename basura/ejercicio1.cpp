#include<iostream>
using namespace std;
void insertarordenado(Nodo **inicio, int valor){
    Nodo *nuevo=CrearNodo(valor);
    if(listavacia(*inicio))
        *inicio=nuevo;
    else 
        {
            while(aux->prox->dato!=valor)
                aux= aux-.prox;
            nuevo->prox=aux->prox;
            aux->prox=nuevo;

        }

}

void buscarElemento(Nodo *inicio, int valor) {
  Nodo *aux = inicio; bool encontrado = false;
  if (listaVacia(inicio))
     cout<<"Lista vacia"<<endl;
  else
    {   
      while (aux != NULL && encontrado == false) {
         if (aux->dato == valor) {
            return true;
         }
      else 
          aux = aux->prox;
     }
     if (encontrado == false)
        return false;
    }   
}

void lista3de2y1(Nodo *inicio1, Nodo *inicio2){
    nodo *lista3=NULL;
    Nodo *aux1=Inicio1;
    Nodo *aux2=Inicio2;


    if(!listavacia(inicio1)&&!listavacia(inicio2)){
        while(aux1!=NULL && aux2!=NULL){
            if(aux1->dato < aux2->dato)
                if((buscarelemento)==*dato)

                insertarultimo(&lista3, aux1->dato);
                aux1=aux1->prox;
            else{
                insertarultimo(&lista3, aux2->dato)
                aux2=aux2->prox;
            
        if(aux1!=NUll)
            while(aux1!=NULL)
                    if((buscarelemento)==*dato)

                    else
                        insertarultimo(lista3,aux1->dato);
                        aux1=aux1->prox
        else
            while(aux2!=NULL)
                insertarultimo(lista3,aux2->dato);
                aux2=aux2->prox
            }
        }
    }
}
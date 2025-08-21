#include <iostream>
#include <string>
#include<cstdlib>
using namespace std;
#define color SetConsoleTextAttribute
#include <windows.h>

/* Elaborado por: Itzel La Rosa y Devony Ramirez */


/*
estan las primitivas, yo estaba probando que funcone el llenarlistaseries, y mostrar, despues hay que ver como funciona el llenar temporadas y episodios.
para ver como se implementa el menu, ademas, el archivo  text. muchas cosas, pero ahi te dejo para que veas lo que hice, cualquier duda, preguntas.
el lunes nos vemos para compartir ideas.
*/

struct episodios {
    string nombreEpisodio;
    int duracionEpisodio;
    int numeroEpisodio;
    episodios* proxEpisodio;
};



struct serie {
    string nombreSerie;
    string genero;
    int audienciaSerie;
    int clasSerie;
    int fechaSerie;
    episodios* listaEpisodio;
    serie* proxSerie;
};

// Crear nodos
serie* crearSerie(string nom, string gen, int aud, int clas, int fecha) {
    serie* nuevaSerie = new serie();
    nuevaSerie->nombreSerie = nom;
    nuevaSerie->genero = gen;
    nuevaSerie->audienciaSerie = aud;
    nuevaSerie->clasSerie = clas;
    nuevaSerie->fechaSerie = fecha;
    nuevaSerie->listaEpisodio = NULL;
    nuevaSerie->proxSerie = NULL;
    return nuevaSerie;
}


episodios* crearEpisodio(string nom, float duracion, int numero) {
    episodios* nuevoEpisodio = new episodios();
    nuevoEpisodio->nombreEpisodio = nom;
    nuevoEpisodio->duracionEpisodio = duracion;
    nuevoEpisodio->numeroEpisodio = numero;
    nuevoEpisodio->proxEpisodio = NULL;
    return nuevoEpisodio;
}
//


// Verificar listas vacías
bool listaVaciaSerie(serie* lista) {
    return lista == NULL;
}

bool listaVaciaEpisodio(episodios* lista) {
    return lista == NULL;
}

//


// Mostrar listas
void mostrarSeries(serie *lista){
   // Mostrar lista de Cantantes solamente
   serie *mover;
   int i = 1;

   if (!listaVaciaSerie(lista)){
        mover = lista;
        cout<<"Lista de series: "<<endl;
        while (mover != NULL){
            cout<<"___________________________________________________________________"<<endl;
            cout<<"| "<<i<<". Nombre de la serie: "<<mover->nombreSerie<<"\n";
            cout<<"|   Genero: "<<mover->genero<<endl;
            cout<<"|   Audiencia: "<<mover->audienciaSerie<<endl;
            cout<<"|   clasificacion: +"<<mover->clasSerie<<endl;
            cout<<"|   Fecha: "<<mover->fechaSerie<<endl;
            cout<<" -------------------------------------------------------------------"<<endl;           
            mover = mover->proxSerie;
            i++;
        }
   }  
  else{ 
    cout<<"No existen series registradas"<<endl;
  }
}

void mostrarSeriesEpisodios(serie* lista) {
    serie* aux = lista;
    episodios* aux2;
    if(!listaVaciaSerie(lista)){
        while(aux!= NULL){
            cout<<endl;
            cout<<"___________________________________________________________________"<<endl;
            cout<<"|  Serie: "<<aux->nombreSerie<<endl;
            cout<<"| Genero: "<<aux->genero<<endl;
            cout<<"|  Audiencia: "<<aux->audienciaSerie<<endl;
            cout<<"|  Clasificacion: "<<aux->clasSerie<<endl;
            cout<<"|  Fecha: "<<aux->fechaSerie<<endl;
            cout<<" ------------------------------------------------------------------- "<<endl;
            cout<<"|  EPISODIOS: "<<endl;
            aux2 = aux->listaEpisodio;
            if(aux2 == NULL){
                cout<<"|     No existen episodios registrados en esta serie."<<endl;
            }
            while(aux2 != NULL){
                cout<<endl;
                cout<<"|   ┌────────────────────┐"<<endl;
                cout<<"|   | Episodio "<<aux2->numeroEpisodio<<". ";
                cout<<"|   | Nombre: "<<aux2->nombreEpisodio<<endl; 
                cout<<"|   | Duracion: "<<aux2->duracionEpisodio<<endl;
                cout<<"|   └───────────────────────────────────────────────┘"<<endl;
                aux2 = aux2->proxEpisodio;
            }
            
            cout<<"└────────────────────────────────────────────────────────────────┘";
            aux = aux->proxSerie;
        }
    }
    else{
        cout<<"No existen series registradas"<<endl;
    }
}
//


// Insertar al final de la lista
void insertarUltimaSerie(serie** lista, string nom, string gen, int aud, int clas, int fecha) {
    serie* nuevaSerie = crearSerie(nom, gen, aud, clas, fecha);
    if (listaVaciaSerie(*lista)) {
        *lista = nuevaSerie;
    } else {
        serie* aux = *lista;
        while (aux->proxSerie != NULL) {
            aux = aux->proxSerie;
        }
        aux->proxSerie = nuevaSerie;
    }
}

void insertarUltimoEpisodio(episodios** lista, string nom, float duracion, int numero) {
    episodios* nuevoEpisodio = crearEpisodio(nom, duracion, numero);
    if (listaVaciaEpisodio(*lista)) {
        *lista = nuevoEpisodio;
    } else {
        episodios* aux = *lista;
        while (aux->proxEpisodio != NULL) {
            aux = aux->proxEpisodio;
        }
        aux->proxEpisodio = nuevoEpisodio;
    }
}
//


// Buscar elementos
serie* buscarSerie(serie* lista, string nom) {
    serie* aux = lista;
    while (aux != NULL && aux->nombreSerie != nom) {
        aux = aux->proxSerie;
    }
    return aux;
}

episodios* buscarEpisodio(episodios* lista, string nom) {
    episodios* aux = lista;
    while (aux != NULL && aux->nombreEpisodio != nom) {
        aux = aux->proxEpisodio;
    }
    return aux;
}
//


// Eliminar elementos
// Eliminar una serie, incluyendo sus temporadas y episodios
void eliminarSerie(serie** lista, string nom) {
    serie* mover = *lista;
    serie* anterior = NULL;
    while (mover != NULL && mover->nombreSerie != nom) {
        anterior = mover;
        mover = mover->proxSerie;
    }

    if (mover == NULL) {
        cout<<"La serie no está registrada."<<endl;
    } else {
        // Eliminar las temporadas y episodios
        episodios* temp = mover->listaEpisodio;
        while (temp != NULL) {
            episodios* borrarepisodio = temp;
            temp = temp->proxEpisodio;
            delete borrarepisodio;
        }

        // Eliminar la serie
        if (mover == *lista) {
            *lista = (*lista)->proxSerie;
        } else {
            anterior->proxSerie = mover->proxSerie;
        }
        delete mover;
    }
}

// Eliminar un episodio
void eliminarEpisodio(episodios** lista, string nom) {
    episodios* mover = *lista;
    episodios* anterior = NULL;
    while (mover != NULL && mover->nombreEpisodio != nom) {
        anterior = mover;
        mover = mover->proxEpisodio;
    }

    if (mover == NULL) {
        cout<<"El episodio no está registrado." <<endl;
    } else {
        // Eliminar el episodio
        if (mover == *lista) {
            *lista = (*lista)->proxEpisodio;
        } else {
            anterior->proxEpisodio = mover->proxEpisodio;
        }
        delete mover;
    }
}
//

void llenarSeries(serie** lista) {

    if(listaVaciaSerie(*lista)){
        int cantidad, i=1, aud, clas, fecha;
        float duracion;
        string nombrelist, nombreSerie, genero;

        cout<<"\nIndica el nombre que quieres ponerle a la lista de series: "; getline(cin, nombrelist); //getline lo  use para guardar nombres con espacio  en la variable string, sirve gracias a la libreria <string>
        cout<<"Ahora, indica la cantidad de series que quieres agregar en la lista '"<<nombrelist<<"' "; cin>>cantidad; // y asi poder mostrarla aqui, despues de un getline tiene que haber un salto de linea
        while(i <= cantidad){
            cout<<"\nRellena las siguientes preguntas sobre la serie "<<i<<endl; cin.ignore(); //esto sirve para el getline, despues te lo explico devony, en personas que todo esto lo he estado aprendiendo sobre la marcha
            cout<<"Nombre: "; getline(cin, nombreSerie);
            cout<<"Genero.\n(animacion, accion, comedia, romance, etc.): "; getline(cin, genero);
            cout<<"Audiencia.\n(cantidad de televidentes): "; cin>>aud;
            cout<<"clasificacion.\n(¿para mayores de que edad?): "; cin>>clas;
            cout<<"Fecha de lanzamiento\n(ejemplos: 2008, 2011, 1997 etc.): "; cin>>fecha;

            insertarUltimaSerie(lista, nombreSerie, genero, aud, clas, fecha);
            i++;
        }
    }
    else{
        cout<<"La lista ya contiene elementos "<<endl;
        mostrarSeries(*lista);
    }
}


void llenarEpisodiosEnSerie(serie** listaSeries) {
    string nombreSerie;
    int cantidad, numero;
    float duracion;
    string nombreEpisodio;

    cout << "Ingrese el nombre de la serie a la que quiere agregar episodios: ";
    cin.ignore();
    getline(cin, nombreSerie);

    serie* serieSeleccionada = buscarSerie(*listaSeries, nombreSerie);

    if (serieSeleccionada != NULL) {
        cout << "¿Cuántos episodios desea agregar a la serie '"<<serieSeleccionada->nombreSerie<<"'? ";
        cin >> cantidad;

        int i = 1;
        while (i <= cantidad) {
            cout << "\nEpisodio "<<i<<endl; numero = i;
            cout << "Nombre del episodio: "; cin.ignore();
            getline(cin, nombreEpisodio);
            cout << "Duración del episodio (en minutos): ";
            cin >> duracion;

            insertarUltimoEpisodio(&(serieSeleccionada->listaEpisodio), nombreEpisodio, duracion, numero);

            i++;
        }
    } 
    else {
        cout << "Serie no encontrada." << endl;
    }
}

main(){
    serie* listaSeries = NULL;

    llenarSeries(&listaSeries);
    mostrarSeries(listaSeries);
    llenarEpisodiosEnSerie(&listaSeries);
    mostrarSeriesEpisodios(listaSeries);

}

/*

el intento de menu, no esta ni hecho, ni tiene nada como tal, solo el principal tiene lo interesan

void menuPrincipal(serie* lista){
    int opcion;

    do {
        cout<<"\n*** Menu Principal ***\n";
        cout<<"1. Crear lista\n";
        cout<<"2. Agregar a una lista\n";
        cout<<"3. Eliminar\n";
        cout<<"4. Mostrar\n";
        cout<<"5. Buscar\n";
        cout << "Selecciona una opcion: ";
        cin>>opcion;

        switch (opcion) {
            case 1:
                menuCrearLista(); 
                break;
            case 2:
                menuAgregar(); 
                break;
            case 3:
                menuEliminar();
                break;
            case 4:
                menuMostrar();
                break;
            case 5:
                menuBuscar();
            case 6:
                cout<< "Saliendo del programa...\n";
            default:
                cout<<"Opcion no valida, intente de nuevo.\n";
        }
    } while (opcion !=6);  // El bucle se repite hasta que el usuario elija la opción de salir
}


void menuAgregar() {
    int opcion;
    do {
        cout << "\n*** Menu Series ***\n";
        cout << "1. Agregar Serie\n";
        cout << "2. Eliminar Serie\n";
        cout << "3. Mostrar Series\n";
        cout << "4. Volver al Menu Principal\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Agregar Serie\n";
                // Aquí llamas a la función para agregar una serie
                break;
            case 2:
                cout << "Eliminar Serie\n";
                // Aquí llamas a la función para eliminar una serie
                break;
            case 3:
                cout << "Mostrar Series\n";
                // Aquí llamas a la función para mostrar las series
                break;
            case 4:
                cout << "Volviendo al Menu Principal...\n";
                break;
            default:
                cout << "Opcion no valida, intente de nuevo.\n";
        }
    } while (opcion != 4);  // El bucle se repite hasta que el usuario elija la opción de volver
}


void menuEliminar() {
    int opcion;
    do {
        cout << "\n*** Menu Episodios ***\n";
        cout << "1. Agregar Episodio\n";
        cout << "2. Eliminar Episodio\n";
        cout << "3. Mostrar Episodios\n";
        cout << "4. Volver al Menu Principal\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Agregar Episodio\n";
                // Aquí llamas a la función para agregar un episodio
                break;
            case 2:
                cout << "Eliminar Episodio\n";
                // Aquí llamas a la función para eliminar un episodio
                break;
            case 3:
                cout << "Mostrar Episodios\n";
                // Aquí llamas a la función para mostrar los episodios
                break;
            case 4:
                cout << "Volviendo al Menu Principal...\n";
                break;
            default:
                cout << "Opcion no valida, intente de nuevo.\n";
        }
    } while (opcion != 4);  // El bucle se repite hasta que el usuario elija la opción de volver
}

*/



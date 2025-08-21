#include <iostream>
#include <string>
#include <random>
#include <time.h>
#include <cctype>
using namespace std;

/* Elaborado por: Itzel La Rosa y Devony Ramirez */

//STRRUCTS
struct episodios {
    string nombreEpisodio;
    int numeroEpisodio;
    int duracionEpisodio;
    episodios* proxEpisodio;
};

struct serie {
    string nombreSerie;
    string genero;
    int audienciaSerie;
    int clasSerie;
    int fechaSerie;
    int duracionSerie;
    int cantidadEpisodios;
    episodios* listaEpisodio;
    serie* proxSerie;
};


//GENERADOR DE TIEMPO DADO POR LIA BONITA
int generar_tiempo_id(int limiteinf, int limitesup) {
    static default_random_engine generador(time(nullptr));
    uniform_int_distribution<int> distribucion(limiteinf, limitesup);
    return distribucion(generador);
}

//CREADOR DE NODOS
serie* crearSerie(string nom, string gen) {
    serie* nuevaSerie = new serie();
    nuevaSerie->nombreSerie = nom;
    nuevaSerie->genero = gen;
    nuevaSerie->audienciaSerie = generar_tiempo_id(1000,100000);
    nuevaSerie->clasSerie = generar_tiempo_id(3,21);
    nuevaSerie->fechaSerie = generar_tiempo_id(1980,2024);
    nuevaSerie->duracionSerie = 0;
    nuevaSerie->cantidadEpisodios = 0;
    nuevaSerie->listaEpisodio = NULL;
    nuevaSerie->proxSerie = NULL;
    return nuevaSerie;
}

episodios* crearEpisodio(string nom,  int numero) {
    episodios* nuevoEpisodio = new episodios();
    nuevoEpisodio->nombreEpisodio = nom;
    nuevoEpisodio->duracionEpisodio = generar_tiempo_id(10,120);
    nuevoEpisodio->numeroEpisodio = numero;
    nuevoEpisodio->proxEpisodio = NULL;
    return nuevoEpisodio;
}


// VERIFICACION DE LISTAS VACIAS
bool listaVaciaSerie(serie* lista) {
    return lista == NULL;
}

bool listaVaciaEpisodio(episodios* lista) {
    return lista == NULL;
}


// DATO PARA CALCULAR EL TIEMPO QUE DURA EL EPISODIO  CON MAS TIEMPO
int OPepisodioqueduramastiempo(episodios* lista){
    int Tiempo=0;
    episodios *mover = NULL;
    if (!listaVaciaEpisodio(lista)){
        mover = lista;
        while (mover != NULL){
            if(mover->duracionEpisodio >=Tiempo){
                Tiempo=mover->duracionEpisodio;
                mover = mover->proxEpisodio;
            }
            else{
                mover = mover->proxEpisodio;
            }
        }
    }
    return Tiempo;
}

// DURACION DE SERIE
int OPduracionSerie(episodios* lista){
    int duracion = 0;
    episodios *mover;
    if (!listaVaciaEpisodio(lista)){
        mover = lista;
        while (mover != NULL){
            duracion += mover->duracionEpisodio;
            mover = mover->proxEpisodio;
        }
    }
    return duracion;
}

//calcular los episodios de la serie
int cantidadEpisodio(episodios* lista){
    int cantidad = 0;
    episodios *mover;
    if (!listaVaciaEpisodio(lista)){
        mover = lista;
        while (mover != NULL){
            cantidad++;
            mover = mover->proxEpisodio;
        }
    }
    return cantidad;
}


// FUNCIONES DE BUSQUEDA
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

episodios* buscar_episodio_que_dura_mas_tiempo(episodios* lista) {
    episodios* aux = lista;
    int tiempo=OPepisodioqueduramastiempo(aux);
    while (aux != NULL && aux->duracionEpisodio != tiempo) {
        aux = aux->proxEpisodio;
    }
    return aux;
}





//FUNCIONES PARA MOSTRAR
void mostrar_episodio_que_dura_mas_tiempo(serie *lista){
    serie* serieseleccionada = lista;
    episodios* episodio = serieseleccionada->listaEpisodio;
    episodios* aux = buscar_episodio_que_dura_mas_tiempo(episodio);

    if(!listaVaciaSerie(serieseleccionada)){
        cout<<endl;
        cout<<"|"<<endl;
        cout<<"|        EPISODIO QUE DURA MAS TIEMPO "<<endl;
        cout<<"|   |--------------------------------------------|"<<endl;
        cout<<"|   | Episodio "<<aux->numeroEpisodio<<". "<<endl;
        cout<<"|   | Nombre: "<<aux->nombreEpisodio<<endl; 
        cout<<"|   | Duracion: "<<aux->duracionEpisodio<<endl;
        cout<<"|   |--------------------------------------------|"<<endl;
        serieseleccionada = serieseleccionada->proxSerie;

    }
    else{
        cout<<"No se encontro la serie en la lista";
    }
}

//top 3 serie con mas audiencia. 
void mostrarTop3Audiencia(serie* lista) {
    if (lista == NULL) {
        cout << "No existen series registradas para evaluar audiencia." << endl;
    } else {
        // Declarar punteros para las tres series con mayor audiencia
        serie* primera = NULL;
        serie* segunda = NULL;
        serie* tercera = NULL;

        // Recorrer la lista y actualizar los punteros de las tres primeras
        for (serie* aux = lista; aux != NULL; aux = aux->proxSerie) {
            if (primera == NULL || aux->audienciaSerie > primera->audienciaSerie) {
                tercera = segunda;
                segunda = primera;
                primera = aux;
            } else if (segunda == NULL || aux->audienciaSerie > segunda->audienciaSerie) {
                tercera = segunda;
                segunda = aux;
            } else if (tercera == NULL || aux->audienciaSerie > tercera->audienciaSerie) {
                tercera = aux;
            }
        }

        // Mostrar las series con mayor audiencia
        cout << "\n|---------------------------------------------|" << endl;
        cout << "|       TOP 3 SERIES CON MAYOR AUDIENCIA      |" << endl;
        cout << "|---------------------------------------------|" << endl;

        if (primera != NULL) {
            cout << "| 1. " << primera->nombreSerie << " - Audiencia: " << primera->audienciaSerie << endl;
        }
        if (segunda != NULL) {
            cout << "| 2. " << segunda->nombreSerie << " - Audiencia: " << segunda->audienciaSerie << endl;
        }
        if (tercera != NULL) {
            cout << "| 3. " << tercera->nombreSerie << " - Audiencia: " << tercera->audienciaSerie << endl;
        }

        // Mensaje adicional si hay menos de tres series
        if (segunda == NULL) {
            cout << "| Nota: Solo hay 1 serie en la lista." << endl;
        } else if (tercera == NULL) {
            cout << "| Nota: Solo hay 2 series en la lista." << endl;
        }

        cout << "|---------------------------------------------|" << endl;
    }
}



void mostrarSeries(serie *lista){
   // Mostrar lista de Cantantes solamente
   serie *mover;
   int i = 1;

    if (!listaVaciaSerie(lista)){
        mover = lista;
        cout<<"\nLista de Series "<<endl;
        while (mover != NULL){
            cout<<"___________________________________________________________________" << endl;
            cout<<"| "<<i<<". Nombre de la serie: "<<mover->nombreSerie<<"\n";
            cout<<"|   Genero: "<<mover->genero<<endl;
            cout<<"|   Audiencia: "<<mover->audienciaSerie<<endl;
            cout<<"|   clasificacion: +"<<mover->clasSerie<<endl;
            cout<<"|   Fecha: "<<mover->fechaSerie<<endl;
            cout<<"___________________________________________________________________" << endl;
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
            bool nohay = false;
            cout<<endl;
            cout<<"___________________________________________________________________" << endl;
            cout<<"|  Serie: "<<aux->nombreSerie<<endl;
            cout<<"|  Duracion: "<<OPduracionSerie(aux->listaEpisodio)<<" minutos"<<endl;
            cout<<"|  Genero: "<<aux->genero<<endl;
            cout<<"|  Audiencia: "<<aux->audienciaSerie<<endl;
            cout<<"|  Clasificacion: +"<<aux->clasSerie<<endl;
            cout<<"|  Fecha: "<<aux->fechaSerie<<endl;
            cout<<"|" << endl;
            cout<<"|  Cantidad de episodios: "<<cantidadEpisodio(aux->listaEpisodio)<<endl;
            cout<<"|   --------------------------------------------------------    "<<endl;
            cout<<"|             EPISODIOS: ("<<cantidadEpisodio(aux->listaEpisodio)<<")  "<<endl;
            cout<<"|   --------------------------------------------------------    "<<endl;
            aux2 = aux->listaEpisodio;
            if(aux2 == NULL){
                nohay = false;
                cout<<"|     No existen episodios registrados en esta serie."<<endl;
            }
            else{
                nohay = true;
            }

            while(aux2 != NULL){
                cout<<endl;
                cout<<"|---------------------------------------------"<<endl;
                cout<<"|   | Episodio "<<aux2->numeroEpisodio<<". "<<endl;
                cout<<"|   | Nombre: "<<aux2->nombreEpisodio<<endl; 
                cout<<"|   | Duracion: "<<aux2->duracionEpisodio<<endl;
                cout<<"|---------------------------------------------"<<endl;
                aux2 = aux2->proxEpisodio;
            }
            
            if(nohay == true){
                cout<<" ---------------- DATOS SOBRE LA SERIE : ---------------- "<<endl;
                serie* serieseleccionada = buscarSerie(aux, aux->nombreSerie);
                mostrar_episodio_que_dura_mas_tiempo(serieseleccionada);
            }
            cout<<"___________________________________________________________________" << endl;
            aux = aux->proxSerie;
        }
        mostrarTop3Audiencia(lista);
    }
    else{
        cout<<"No existen series registradas"<<endl;
    }
}



//FUNCIONES DE INSERCION
void insertarUltimaSerie(serie** lista, string nom, string gen) {
    serie* nuevaSerie = crearSerie(nom, gen);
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

void insertarUltimoEpisodio(episodios** lista, string nom, int numero) {
    episodios* nuevoEpisodio = crearEpisodio(nom, numero);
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

//FUNCIONES ELIMINADAS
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

void eliminarEpisodio(episodios** lista, string nom) {
    episodios* mover = *lista;
    episodios* anterior = NULL;
    while (mover != NULL && mover->nombreEpisodio != nom) {
        anterior = mover;
        mover = mover->proxEpisodio;
    }

    if (mover == NULL) {
        cout<<"El episodio no esta registrado." <<endl;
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

//LLENAR COSITAS
void llenarSeries(serie** lista) {

    if(listaVaciaSerie(*lista)){
        int cantidad, i=1;
        string nombrelist, nombreSerie, genero;

        cout<<"\nIndica el nombre que quieres ponerle a la lista de series: "; getline(cin, nombrelist); //getline lo  use para guardar nombres con espacio  en la variable string, sirve gracias a la libreria <string>
        cout<<"Ahora, indica la cantidad de series que quieres agregar en la lista '"<<nombrelist<<"' "; cin>>cantidad; // y asi poder mostrarla aqui, despues de un getline tiene que haber un salto de linea
        cin.ignore();
        while(i <= cantidad){
            cout<<"\nRellena las siguientes preguntas sobre la serie "<<i<<endl; 
             //esto sirve para el getline, despues te lo explico devony, en personas que todo esto lo he estado aprendiendo sobre la marcha
            cout<<"Nombre: "; getline(cin, nombreSerie);
            cout<<"Genero.\n(animacion, accion, comedia, romance, etc.): "; getline(cin, genero); 
            insertarUltimaSerie(lista, nombreSerie, genero);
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
    int cantidad;
    string nombreEpisodio;

    cout<<"Ingrese el nombre de la serie a la que quiere agregar episodios: ";
    getline(cin, nombreSerie);

    serie* serieSeleccionada = buscarSerie(*listaSeries, nombreSerie);

    if (serieSeleccionada != NULL) {
        int i = 1;
        cout<<"Cuantos episodios desea agregar a la serie '"<<serieSeleccionada->nombreSerie << "'? ";
        cin>>cantidad;//Ignorar salto de línea después de la entrada numerica
        cin.ignore();

        while( i <= cantidad) {
            cout<<"Nombre del episodio "<<i<< ": ";
            getline(cin, nombreEpisodio);

            insertarUltimoEpisodio(&(serieSeleccionada->listaEpisodio), nombreEpisodio, i);
            i++;
        }
    } else {
        cout<<"La serie '"<<nombreSerie<<"' no fue encontrada."<<endl;
    }
}

// FUNCION PARA COLOCAR MINUSCULITAS
string toLowerCase(const string& str) {
    string result = str;
    for (char& c : result) {
        c = tolower(c); 
    }
    return result;
}

// ORDENACION ALFABETICA
void ordenarSeriesAlfabeticamente(serie** inicio) {
    if (listaVaciaSerie(*inicio)) {
        cout << "La lista de series está vacía" << endl;
        return;
    }

    serie* aux1 = *inicio;
    serie* aux2;
    string temp;


    while (aux1 != NULL) {
        aux2 = aux1->proxSerie;
        while (aux2 != NULL) {
            //AQUI ES PARA COLOCARLO MINUSCULA PA Q HAGA LA COMPARACIO BN
            if (toLowerCase(aux1->nombreSerie) > toLowerCase(aux2->nombreSerie)) {
                temp = aux1->nombreSerie;
                aux1->nombreSerie = aux2->nombreSerie;
                aux2->nombreSerie = temp;
            }
            aux2 = aux2->proxSerie;
        }
        aux1 = aux1->proxSerie;
    }
}





main(){
    serie* listaSeries = NULL;

    cout<<"hola ";
    llenarSeries(&listaSeries);
    mostrarSeries(listaSeries);
    ordenarSeriesAlfabeticamente(&listaSeries);
    cout<<endl;
    cout<<"*******************ALLLLLLLLLLLLLLLLLLLLLLLELUYA *****************************************"<<endl;
    cout<<endl;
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

void menuCrearLista(){
    int opcion;
    do {
        cout << "\n*** Menu Temporadas ***\n";
        cout << "1. Agregar Temporada\n";
        cout << "2. Eliminar Temporada\n";
        cout << "3. Mostrar Temporadas\n";
        cout << "4. Volver al Menu Principal\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Agregar Temporada\n";
                // Aquí llamas a la función para agregar una temporada
                break;
            case 2:
                cout << "Eliminar Temporada\n";
                // Aquí llamas a la función para eliminar una temporada
                break;
            case 3:
                cout << "Mostrar Temporadas\n";
                // Aquí llamas a la función para mostrar las temporadas
                break;
            case 4:
                cout << "Volviendo al Menu Principal...\n";
                break;
            default:
                cout << "Opcion no valida, intente de nuevo.\n";
        }
    } while (opcion != 4);  // El bucle se repite hasta que el usuario elija la opción de volver
}

void menuBuscar() {
    int opcion;
    do {
        cout << "\n*** Menu Temporadas ***\n";
        cout << "1. Agregar Temporada\n";
        cout << "2. Eliminar Temporada\n";
        cout << "3. Mostrar Temporadas\n";
        cout << "4. Volver al Menu Principal\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Agregar Temporada\n";
                // Aquí llamas a la función para agregar una temporada
                break;
            case 2:
                cout << "Eliminar Temporada\n";
                // Aquí llamas a la función para eliminar una temporada
                break;
            case 3:
                cout << "Mostrar Temporadas\n";
                // Aquí llamas a la función para mostrar las temporadas
                break;
            case 4:
                cout << "Volviendo al Menu Principal...\n";
                break;
            default:
                cout << "Opcion no valida, intente de nuevo.\n";
        }
    } while (opcion != 4);  // El bucle se repite hasta que el usuario elija la opción de volver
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

void menuMostrar() {
    int opcion;
    do {
        cout << "\n*** Menu Temporadas ***\n";
        cout << "1. Agregar Temporada\n";
        cout << "2. Eliminar Temporada\n";
        cout << "3. Mostrar Temporadas\n";
        cout << "4. Volver al Menu Principal\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1:
                cout << "Agregar Temporada\n";
                // Aquí llamas a la función para agregar una temporada
                break;
            case 2:
                cout << "Eliminar Temporada\n";
                // Aquí llamas a la función para eliminar una temporada
                break;
            case 3:
                cout << "Mostrar Temporadas\n";
                // Aquí llamas a la función para mostrar las temporadas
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
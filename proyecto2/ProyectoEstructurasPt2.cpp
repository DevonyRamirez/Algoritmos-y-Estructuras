#include <iostream>
#include <limits>
#include <bits/stdc++.h>
#include <fstream>
using namespace std;
// Proyecto Estructuras Samuel Parra 
// Profesora: Lia Roxana

// Definicion Colores

#define RESET_COLOR    "\x1b[0m"
#define NEGRO_T        "\x1b[30m"
#define NEGRO_F        "\x1b[40m"
#define ROJO_T     "\x1b[31m"
#define ROJO_F     "\x1b[41m"
#define VERDE_T        "\x1b[32m"
#define VERDE_F        "\x1b[42m"
#define AMARILLO_T "\x1b[33m"
#define    AMARILLO_F  "\x1b[43m"
#define AZUL_T     "\x1b[34m"
#define    AZUL_F      "\x1b[44m"
#define MAGENTA_T  "\x1b[35m"
#define MAGENTA_F  "\x1b[45m"
#define CYAN_T     "\x1b[36m"
#define CYAN_F     "\x1b[46m"
#define BLANCO_T   "\x1b[37m"
#define BLANCO_F   "\x1b[47m"

// cout <<AZUL_T<< "hola"<<RESET_COLOR<<endl;

//Structs

struct Episodio {
    string titulo;
    int numeroEp;
    float duracion;
    float calificacion;
    Episodio *siguienteEp;
};

struct Serie {
    string nombre;
    Episodio *primerEp;
    Serie *siguienteSerie;
    int audiencia;
    string genero;
};

//Funcion que convierte a minusculas
string ToLowerCase(const string& str) {
    string result = str;
    for (char& c : result) {
        c = tolower(c); 
    }
    return result;
}

//Primitivas Episodios

bool EpisodiosVacios(Episodio *inicio){
    return inicio==NULL;
}

Episodio* crearEp(string titulo, float duracion, float calificacion) {
    Episodio *nuevoEp = new Episodio;
    nuevoEp->titulo = titulo;
    nuevoEp->duracion = duracion;
    nuevoEp->calificacion = calificacion;
    nuevoEp->siguienteEp = NULL;
    return nuevoEp;
}

void agregarEpisodio(Episodio **inicio, string titulo, float duracion, float calificacion) {
    Episodio *nuevoEp = crearEp(titulo, duracion, calificacion);
    if (EpisodiosVacios(*inicio)) {
        nuevoEp->numeroEp = 1;
        *inicio = nuevoEp;
    } else {
        Episodio *auxiliar = *inicio;
        while (auxiliar->siguienteEp != NULL) {
            auxiliar = auxiliar->siguienteEp;
        }
        nuevoEp->numeroEp = auxiliar->numeroEp + 1;
        auxiliar->siguienteEp = nuevoEp;
    }
}

void eliminarEpisodioPorNumero(Episodio **inicio, int numeroEp) {
    Episodio *auxiliar = *inicio;
    Episodio *anterior = NULL;
    while (auxiliar != NULL && auxiliar->numeroEp != numeroEp) {
        anterior = auxiliar;
        auxiliar = auxiliar->siguienteEp;
    }
    if (auxiliar == NULL) {
        cout << AMARILLO_T"El episodio no existe." RESET_COLOR<< endl;
    } else {
        if (auxiliar == *inicio) {
            *inicio = auxiliar->siguienteEp;
        } else {
            anterior->siguienteEp = auxiliar->siguienteEp;
        }
        delete auxiliar;
    }
}

void eliminarEpisodioPorTitulo(Episodio **inicio, string titulo) {
    Episodio *auxiliar = *inicio;
    Episodio *anterior = NULL;
    while (auxiliar != NULL && ToLowerCase(auxiliar->titulo) != ToLowerCase(titulo)) {
        anterior = auxiliar;
        auxiliar = auxiliar->siguienteEp;
    }
    if (auxiliar == NULL) {
        cout << AMARILLO_T"El episodio no existe." RESET_COLOR<< endl;
    } else {
        if (auxiliar == *inicio) {
            *inicio = auxiliar->siguienteEp;
        } else {
            anterior->siguienteEp = auxiliar->siguienteEp;
        }
        delete auxiliar;
    }
}

//Primitivas Series

bool SerieVacia(Serie *inicio){
    return inicio==NULL;
}

int NumerosRandom(int limiteinf, int limitesup) {
    static default_random_engine generador(time(nullptr));
    uniform_int_distribution<int> distribucion(limiteinf, limitesup);
    return distribucion(generador);
}

Serie* crearSerie(string nombre, string genero) {
    Serie *nuevaSerie = new Serie;
    nuevaSerie->nombre = nombre;
    nuevaSerie->primerEp = NULL;
    nuevaSerie->siguienteSerie = NULL;
    nuevaSerie->audiencia = NumerosRandom(50, 98);
    nuevaSerie->genero = genero;
    return nuevaSerie;
}

void agregarSerie(Serie **inicio, string nombre, string genero) {
    Serie *nuevaSerie = crearSerie(nombre, genero);
    if (SerieVacia(*inicio)) {
        *inicio = nuevaSerie;
    } else {
        Serie *auxiliar = *inicio;
        while (auxiliar->siguienteSerie != NULL) {
            auxiliar = auxiliar->siguienteSerie;
        }
        auxiliar->siguienteSerie = nuevaSerie;
    }
}

void eliminarSerie(Serie **inicio, string nombre) {
    Serie *auxiliar = *inicio;
    Serie *anterior = NULL;
    while (auxiliar != NULL && ToLowerCase(auxiliar->nombre) != ToLowerCase(nombre)) {
        anterior = auxiliar;
        auxiliar = auxiliar->siguienteSerie;
    }
    if (auxiliar == NULL) {
        cout << AMARILLO_T"La serie no existe." RESET_COLOR<< endl;
    } else {
        if (auxiliar == *inicio) {
            *inicio = auxiliar->siguienteSerie;
        } else {
            anterior->siguienteSerie = auxiliar->siguienteSerie;
            Episodio *auxiliar2 = auxiliar->primerEp;
            while (auxiliar->primerEp != NULL) {                        
                if(auxiliar2->siguienteEp == NULL){
                    delete auxiliar2;
                    auxiliar2=auxiliar->primerEp;
                }
                else auxiliar2 = auxiliar2->siguienteEp;
            }   
        }
        delete auxiliar;
    }
}

Serie* BuscarSerie(Serie *inicio, string nombre) {
    Serie *auxiliar = inicio;
    while (auxiliar != NULL && ToLowerCase(auxiliar->nombre) != ToLowerCase(nombre)) {
        auxiliar = auxiliar->siguienteSerie;
    }
    return auxiliar;
}



void MostrarEpisodios(Serie *serie) {
    if (serie == NULL) {
        cout << AMARILLO_T"La serie no existe." << RESET_COLOR << endl;
    } else {
        Episodio *auxiliar = serie->primerEp;
        cout << "Serie: " << serie->nombre << endl;
        cout << "Episodios:" << endl;
        while (auxiliar != NULL) {
            cout << "Numero Episodio: " << auxiliar->numeroEp << endl;
            cout << "Titulo: " << auxiliar->titulo << endl;
            cout << "Duracion: " << auxiliar->duracion << endl;
            cout << "Calificacion: " << auxiliar->calificacion << endl;
            auxiliar = auxiliar->siguienteEp;
        }
    }
}

void ordernarAlfabeticamente(Serie **inicio) {
    if (SerieVacia(*inicio)) {
        cout << "La lista de series esta vacia" << endl;
        return;
    }
    Serie *aux1, *aux2;
    aux1 = *inicio;
    while (aux1 != NULL) {
        aux2 = aux1->siguienteSerie;
        while (aux2 != NULL) {
        if (ToLowerCase(aux1->nombre) > ToLowerCase(aux2->nombre)) {
            swap(aux1->nombre, aux2->nombre);
            swap(aux1->genero, aux2->genero);
            swap(aux1->audiencia, aux2->audiencia);
            swap(aux1->primerEp, aux2->primerEp);
        }
        aux2 = aux2->siguienteSerie;
        }
        aux1 = aux1->siguienteSerie;
    }
    cout << AMARILLO_T << "La lista de series ha sido ordenada alfabeticamente!!" << RESET_COLOR << endl;
}

void ordernarAudiencia(Serie **inicio) {
    if (SerieVacia(*inicio)) {
        cout << "La lista esta vacia" << endl;
        return;
    }

    bool huboIntercambio;
    Serie *auxiliar;

    do {
        huboIntercambio = false;
        auxiliar = *inicio;

        while (auxiliar->siguienteSerie != NULL) {
            if (auxiliar->audiencia < auxiliar->siguienteSerie->audiencia) {
                // Intercambiar todos los datos de las series
                swap(auxiliar->nombre, auxiliar->siguienteSerie->nombre);
                swap(auxiliar->genero, auxiliar->siguienteSerie->genero);
                swap(auxiliar->audiencia, auxiliar->siguienteSerie->audiencia);
                swap(auxiliar->primerEp, auxiliar->siguienteSerie->primerEp);
                
                huboIntercambio = true;
            }
            auxiliar = auxiliar->siguienteSerie;
        }
    } while (huboIntercambio);
}

// Función que devuelve la serie con mayor audiencia
Serie* obtenerSerieConMayorAudiencia(Serie *inicio) {
    if (SerieVacia(inicio)) {
        return NULL;
    }

    Serie *serieMayorAudiencia = inicio;
    Serie *auxiliar = inicio->siguienteSerie;

    while (auxiliar != NULL) {
        if (auxiliar->audiencia > serieMayorAudiencia->audiencia) {
            serieMayorAudiencia = auxiliar;
        }
        auxiliar = auxiliar->siguienteSerie;
    }

    return serieMayorAudiencia;
}

//Funciones


int sumarDuracionTotalDeLosCapitulosDeUnaSerie(Serie *serie) {
    int duracionTotal = 0;
    Episodio *auxiliar = serie->primerEp;
    while (auxiliar != NULL) {
        duracionTotal += auxiliar->duracion;
        auxiliar = auxiliar->siguienteEp;
    }
    return duracionTotal;
}

void mostrarSeriesEpisodios(Serie *inicio) {
    if (inicio == NULL) {
        cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
        cout << endl;
        cout << AMARILLO_T"La lista de series esta vacia." RESET_COLOR << endl;
        cout << endl;
        cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
    } else { 
        Serie *auxiliar = inicio;
        cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
        cout << MAGENTA_T <<"SERIE: " RESET_COLOR<< endl;
        while (auxiliar != NULL) {
            cout << "Nombre: " << auxiliar->nombre << endl;
            cout << "Genero: " << auxiliar->genero << endl;
            cout << "El "<<auxiliar->audiencia<<"%" << " de los usuarios han visto esta serie." << endl;
            cout << "Duracion: " <<sumarDuracionTotalDeLosCapitulosDeUnaSerie(auxiliar)<< "min" << endl;
            cout << endl;
            cout << AMARILLO_T ">>> EPISODIOS: <<<" RESET_COLOR << endl;
            cout << endl;
            Episodio *auxiliar2 = auxiliar->primerEp;
            if (auxiliar2 == NULL) {
                cout << AMARILLO_T "No hay episodios." << RESET_COLOR <<endl;
                cout << ROJO_T "---------------------------------------------------------" RESET_COLOR <<endl;
            }
            while (auxiliar2 != NULL) {
                cout << "-> Numero Episodio: " << auxiliar2->numeroEp << endl;
                cout << "-> Titulo: " << auxiliar2->titulo << endl;
                cout << "-> Duracion: " << auxiliar2->duracion << "min" << endl;
                cout << "-> Calificacion: " << auxiliar2->calificacion << endl;
                cout << ROJO_T"---------------------------------------------------------" RESET_COLOR <<endl;
                auxiliar2 = auxiliar2->siguienteEp;
            }
            auxiliar = auxiliar->siguienteSerie;
        }
    }
}

int validarInputInt() {
    int input;
    cin.clear();
    while (!(cin >> input)) {
        cout << AMARILLO_T << "Numero Invalido!! Intenta de nuevo -> "<< RESET_COLOR;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return input;
}

float validarInputFloat() {
    float input;
    while (!(cin >> input)) {
        cout << AMARILLO_T << "Numero Invalido!! Intenta de nuevo -> "<< RESET_COLOR;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return input;
}


float validarInputFloatLimites(float min, float max) {
    float input;
    while (!(cin >> input) || input < min || input > max) {
        cout << AMARILLO_T << "Numero Invalido!! Intenta de nuevo -> "<< RESET_COLOR;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return input;
}

void mostrarLasTresSeriesConMayorAudiencia(Serie *inicio) {
    if (inicio == NULL) {
        cout << ROJO_T "---------------------------------------------------------" RESET_COLOR<<endl;
        cout << AMARILLO_T "La lista de series esta vacia." RESET_COLOR << endl;
    } else {
        Serie *auxiliar = inicio;
        Serie *listaTemporal = NULL;
        
        while (auxiliar != NULL) {
            agregarSerie(&listaTemporal, auxiliar->nombre, auxiliar->genero);
            Serie *nuevaSerie = BuscarSerie(listaTemporal, auxiliar->nombre);
            nuevaSerie->audiencia = auxiliar->audiencia;
            nuevaSerie->primerEp = auxiliar->primerEp;
            auxiliar = auxiliar->siguienteSerie;
        }

        int contador = 0; ordernarAudiencia(&listaTemporal);
        while (listaTemporal != NULL && contador < 3) {
            cout << ROJO_T<<"---------------------------------------------------------"<< RESET_COLOR <<endl;
            cout << "Serie #" << contador + 1 << endl;
            cout << endl;
            cout << "Nombre: " << listaTemporal->nombre << endl;
            cout << "Genero: " << listaTemporal->genero << endl;
            cout << "Audiencia: " << listaTemporal->audiencia << "%" << " de los usuarios han visto esta serie." << endl; 
            cout << ROJO_T "---------------------------------------------------------" RESET_COLOR <<endl;
            listaTemporal = listaTemporal->siguienteSerie;
            contador++;
        }

        Serie *auxTemp = listaTemporal;

        while (auxTemp != NULL) {
            eliminarSerie(&listaTemporal,auxTemp->nombre);
            auxTemp = listaTemporal;
        }
    }
}

void episodioConMayorDuracion(Serie *inicio) {
    cout << ROJO_T "---------------------------------------------------------"<<endl;
    cout << ">              EPISODIO CON MAYOR DURACION:             <" RESET_COLOR <<endl;    
    if (inicio == NULL) {
        cout << ROJO_T "---------------------------------------------------------" RESET_COLOR <<endl;
        cout << AMARILLO_T"La lista de series esta vacia." RESET_COLOR << endl;
        cout << ROJO_T "---------------------------------------------------------" RESET_COLOR <<endl;
    } else {
        cout << ROJO_T "---------------------------------------------------------" RESET_COLOR <<endl;
        Serie *auxiliar = inicio;
        Episodio *auxiliar2 = auxiliar->primerEp;
        Episodio *mayorDuracion = auxiliar2;
        Serie *nombreDeSerieConCapMasDuradero = auxiliar;
        while (auxiliar != NULL) {
            auxiliar2 = auxiliar->primerEp;
            while (auxiliar2 != NULL) {
                if (auxiliar2->duracion > mayorDuracion->duracion) {
                    mayorDuracion = auxiliar2;
                    nombreDeSerieConCapMasDuradero = auxiliar;
                }
                auxiliar2 = auxiliar2->siguienteEp;
            }
            auxiliar = auxiliar->siguienteSerie;
        }
        if (mayorDuracion == NULL) {
            cout << AMARILLO_T "No hay episodios." RESET_COLOR << endl;
        }
        else {
            cout << "La serie con el capitulo mas largo es: " << nombreDeSerieConCapMasDuradero->nombre << endl;
            cout << "El capitulo mas largo es: " << mayorDuracion->titulo << endl;
            cout << "Duracion: " << mayorDuracion->duracion << "min" << endl;
            cout << "Calificacion: " << mayorDuracion->calificacion << endl;
        }
        cout << ROJO_T "---------------------------------------------------------" RESET_COLOR <<endl;
    }
}

Episodio *buscarEpisodioEnUnaSerieEspecifico(Serie *inicio) {
    Episodio *auxiliar = NULL;
    int opcion;
    if (!SerieVacia(inicio)) {
        auxiliar = inicio->primerEp;
        cout << "Desea buscar por:"<<endl<<"Numero de episodio[1] o por titulo[2] ->" << endl;
        do {
            opcion = validarInputInt();
            if (opcion == 1) {
                cout << "Ingrese el numero de episodio a buscar: ";
                
                int numeroEp = validarInputInt();
                while (auxiliar != NULL && auxiliar->numeroEp != numeroEp) {
                    auxiliar = auxiliar->siguienteEp;
                }
            } else if (opcion == 2) {
                cout << "Ingrese el titulo de episodio a buscar: ";
                string titulo;
                cin.clear();
                cin.ignore();
                getline(cin,titulo);
                while (auxiliar != NULL && ToLowerCase(auxiliar->titulo) != ToLowerCase(titulo)) {
                    auxiliar = auxiliar->siguienteEp;
                }
            } else {
                cout << AMARILLO_T "Opcion invalida!! Intente de nuevo -> " RESET_COLOR;
            }
        } while (opcion !=1 && opcion != 2);
    }  return auxiliar;
}

void limpiarConsola() {
    system("cls");
}

// Defensa #1

float calcularPromedioCalificacion(Episodio *inicio){
    if (!EpisodiosVacios(inicio)){
        float suma;
        float elementos;
        suma=0;
        elementos=0;
        Episodio *aux = inicio;
        while (aux!=NULL)
        {
            suma+=aux->calificacion;
            elementos++;
            aux=aux->siguienteEp;
        }
        return suma/elementos;
    }
    return 0;
}

// Defensa #2

void mostrarCapitulosConMayorRatingPorSerie(Serie *inicio){
    if (SerieVacia(inicio))
    {
        cout << "No existen series." << endl;
    }
    else {
        Serie *auxSerie = inicio; float mayorPuntuacion = 0; Episodio *capituloMejorPuntuado = NULL;
        while (auxSerie!=NULL)
        {
            Episodio *auxEp = auxSerie->primerEp;

            while (auxEp!=NULL)
            {
                if (auxEp->calificacion > mayorPuntuacion)
                {
                    mayorPuntuacion=auxEp->calificacion;
                    capituloMejorPuntuado=auxEp;
                }
                auxEp=auxEp->siguienteEp;
            }
            cout << "Serie: " << auxSerie->nombre << endl;
            if (capituloMejorPuntuado!=NULL)
            {
                cout << "Capitulo mejor puntado:" << endl;
                cout << "-> Titulo: " << capituloMejorPuntuado->titulo<<endl;
                cout << "-> Numero del Capitulo: " << capituloMejorPuntuado->numeroEp<<endl;
                cout << "-> Duracion: " << capituloMejorPuntuado->duracion<<endl;
                cout << "-> Puntuacion: " << capituloMejorPuntuado->calificacion<<endl;
            }
            else {
                cout << "NO HAY CAPITULOS"<< endl;
            }
            cout<<">---------------------------------------------------------------<"<< endl;
            capituloMejorPuntuado=NULL;
            mayorPuntuacion=0;
            auxSerie=auxSerie->siguienteSerie;
        }
        
    }
}

// MANEJO DE ARCHIVOS

void guardarDatosEnArchivo(Serie *inicio, string archivoDir){
    ofstream archivo(archivoDir);
    if (!archivo.is_open()){
        cout << AMARILLO_T "Error al abrir el archivo para guardar." RESET_COLOR << endl;
        return;
    }

    Serie *auxSerie = inicio;
    while (auxSerie !=NULL)
    {
        archivo << "SERIE\n";
        archivo << auxSerie->nombre << "\n";
        archivo << auxSerie->genero << "\n";
        archivo << auxSerie->audiencia << "\n";

        Episodio *auxEp = auxSerie->primerEp;
        while (auxEp != NULL)
        {
            archivo << "EPISODIO\n";
            archivo << auxEp->titulo << "\n";
            archivo << auxEp->numeroEp << "\n";
            archivo << auxEp->duracion << "\n";
            archivo << auxEp->calificacion << "\n";
            auxEp = auxEp->siguienteEp;
        }
        

        archivo << "FIN_SERIE\n";
        auxSerie = auxSerie->siguienteSerie;
    }

    archivo.close();
    cout << VERDE_T "Datos guardados exitosamente!" RESET_COLOR << endl;

    
}

void guardarSerieConMayorAudienciaEnArchivo(Serie *inicio, string archivoDir){
    ofstream archivo(archivoDir+"serie_con_mayor_audiencia.txt");
    if (!archivo.is_open()){
        cout << AMARILLO_T "Error al abrir el archivo para guardar." RESET_COLOR << endl;
        return;
    }

    Serie *serieConMayorAudiencia = obtenerSerieConMayorAudiencia(inicio);
    archivo << "SERIE\n";
    archivo << serieConMayorAudiencia->nombre << "\n";
    archivo << serieConMayorAudiencia->genero << "\n";
    archivo << serieConMayorAudiencia->audiencia << "\n";

    Episodio *auxEp = serieConMayorAudiencia->primerEp;
    while (auxEp != NULL)
    {
        archivo << "EPISODIO\n";
        archivo << auxEp->titulo << "\n";
        archivo << auxEp->numeroEp << "\n";
        archivo << auxEp->duracion << "\n";
        archivo << auxEp->calificacion << "\n";
        auxEp = auxEp->siguienteEp;
    }
    

    archivo << "FIN_SERIE\n";
    

    archivo.close();
    cout << VERDE_T "Serie con mayor audiciencia guardada exitosamente!" RESET_COLOR << endl;
    system("pause");

    
}

void cargarDatosDesdeArchivo(Serie **inicio, string archivoDir){
    ifstream archivo(archivoDir);
    if (!archivo.is_open()){
        cout << AMARILLO_T "Error al abrir el archivo para cargar." RESET_COLOR << endl;
        return;
    }

    string linea;
    Serie *serieActual = NULL;

    while (getline(archivo, linea)) {
        if (linea == "SERIE") {
            string nombre, genero;
            int audiencia;
            getline(archivo, nombre);
            getline(archivo, genero);

            archivo >> audiencia;
            archivo.ignore(); // Ignorar el salto de línea

            agregarSerie(inicio, nombre, genero);
            serieActual = BuscarSerie(*inicio, nombre);
            serieActual->audiencia = audiencia;
        }
        else if (linea == "EPISODIO" && serieActual != NULL) {
            string titulo;
            int numeroEp;
            float duracion, calificacion;

            getline(archivo, titulo);

            archivo >> numeroEp;
            archivo >> duracion;
            archivo >> calificacion;
            archivo.ignore(); // Ignorar el salto de línea

            agregarEpisodio(&(serieActual->primerEp), titulo, duracion, calificacion);

        }
    }

    archivo.close();
    cout << VERDE_T "Datos cargados" << endl;
}


main(){
    int opcion = 0;
    Serie *serie = NULL;
    string nombre; string genero; int numeroEp; float duracion; float calificacion,promedio;Episodio *auxiliarEp;Serie *auxiliarSerie;
    limpiarConsola();
    cargarDatosDesdeArchivo(&serie,"C:\\datos\\series_data.txt");
    system("pause");
    do {
        cout << ROJO_T <<"---------------------------------------------------------"<<endl;
        cout <<">                         "<<RESET_COLOR<<"SAMU"<<ROJO_T<<"FLIX                      <"<<endl;
        cout <<"---------------------------------------------------------"<< RESET_COLOR <<endl;
        cout << "1. Agregar serie" << endl;
        cout << "2. Eliminar serie" << endl;
        cout << "3. Mostrar series y episodios" << endl;
        cout << "4. Agregar episodio" << endl;
        cout << "5. Eliminar episodio" << endl;
        cout << "6. Ordenar series alfabeticamente" << endl;
        cout << "7. Mostar las 3 series con mayor porcentaje de audiencia" << endl;
        cout << "8. Mostrar el episodio con mayor duracion" << endl;
        cout << "9. Buscar episodio especifico de una serie" << endl;
        cout << "10. Calcular promedio de calificaciones de episodios [DEFENSA]"<<endl;
        cout << "11. Episodios con más puntuacion por cada Serie [DEFENSA]"<<endl;
        cout << "12. Guardar serie con mayor audiencia en un archivo" << endl;
        cout << "13. Salir" << endl;
        cout <<ROJO_T <<"---------------------------------------------------------"<< RESET_COLOR <<endl;
        cout << "Ingrese una opcion: ";
        cin >> opcion;    
        cin.clear();
        cin.ignore();
        limpiarConsola();
        switch (opcion) {
            case 1:
                cout << ROJO_T <<"---------------------------------------------------------"<<endl;
                cout <<">                    AGREGAR SERIE:                     <" << endl;
                cout <<"---------------------------------------------------------"<< RESET_COLOR <<endl;
                cout << endl;
                cout << "Ingrese el nombre de la serie a agregar: ";
                getline(cin,nombre);
                if (BuscarSerie(serie,nombre) != NULL) {
                     cout << AMARILLO_T<<"La serie ya existe, no se puede agregar." <<RESET_COLOR<<endl;
                }
                else {
                    cout << "Ingrese el genero de la serie: ";
                    getline(cin,genero);
                    cout << endl;
                    agregarSerie(&serie, nombre, genero);
                    cout << AMARILLO_T<<"Serie agregada con exito!!" <<RESET_COLOR<<endl;
                }
                cout <<ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
                cout << endl;
                system("pause");
                limpiarConsola();

                break;
            case 2:
                cout << ROJO_T <<"---------------------------------------------------------"<<endl;
                cout << ">                   ELIMINAR SERIE:                    <" << endl;
                cout <<"---------------------------------------------------------" RESET_COLOR <<endl;
                cout << "Ingrese el nombre de la serie a eliminar: ";
                getline(cin,nombre);
                cout << endl;
                eliminarSerie(&serie, nombre);
                cout << AMARILLO_T<<"La Serie ha sido eliminada exitosamente!!" <<RESET_COLOR<< endl;
                cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
                system("pause");
                limpiarConsola();
                break;
            case 3:
                limpiarConsola();
                cout << ROJO_T <<"---------------------------------------------------------" <<endl;
                cout << ">                  SERIES Y EPISODIOS:                  <" RESET_COLOR << endl;
                mostrarSeriesEpisodios(serie);
                system("pause");
                limpiarConsola();
                break;
            case 4:
                auxiliarSerie = NULL;
                cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
                cout << ROJO_T ">                   AGREGAR EPISODIO:                   <" RESET_COLOR << endl;
                cout <<ROJO_T "---------------------------------------------------------" RESET_COLOR<<endl;
                cout << endl;
                cout << "Ingrese el nombre de la serie a la que quiere agregarle un capitulo: ";
                getline(cin,nombre);
                auxiliarSerie = BuscarSerie(serie, nombre);
                if (auxiliarSerie == NULL)
                {
                    cout << AMARILLO_T << "La serie no existe." RESET_COLOR << endl;
                }
                else
                {
                    cout << "Ingrese el titulo del episodio: ";
                    getline(cin,nombre);
                    cout << "Ingrese la duracion del episodio en minutos: ";
                    duracion = validarInputFloat();
                    cout << "Ingrese la calificacion del episodio (0-10): ";
                    calificacion = validarInputFloatLimites(0,10);
                    agregarEpisodio(&auxiliarSerie->primerEp, nombre, duracion, calificacion);
                }
                cout << ROJO_T << "---------------------------------------------------------" RESET_COLOR <<endl;
                cout << endl;
                system("pause");
                limpiarConsola();
                break;
            case 5:
                cout << ROJO_T << "---------------------------------------------------------" <<endl;
                cout << ">                   ELIMINAR EPISODIO:                  <" << endl;
                cout << "---------------------------------------------------------" RESET_COLOR <<endl;
                cout << "Ingrese el nombre de la serie cuyo episodio desea eliminar: ";
                getline(cin,nombre);
                auxiliarSerie = BuscarSerie(serie, nombre);
                if (auxiliarSerie == NULL){
                    cout <<AMARILLO_T "La serie no existe." RESET_COLOR<< endl;
                }
                else
                {
                    opcion = 0;
                    cout << "Desea eliminar por Titulo[1] o por Numero[2] de episodio -> ";
                    do {
                        opcion = validarInputInt();
                        if (opcion == 1)
                        {
                            cout << "Ingrese el titulo del episodio a eliminar: ";
                            cin.clear();
                            cin.ignore();
                            getline(cin,nombre);
                            eliminarEpisodioPorTitulo(&auxiliarSerie->primerEp, nombre);
                        }
                        else if (opcion == 2)
                        {
                            cout << "Ingrese el numero del episodio a eliminar: ";
                            numeroEp = validarInputInt();
                            eliminarEpisodioPorNumero(&auxiliarSerie->primerEp, numeroEp);
                        }
                        else if (opcion == 3)
                        {
                            cout << "Opcion Invalida!! Intente nuevamente -> ";
                        }
                    } while (opcion != 1 && opcion != 2);
                }
                cout << ROJO_T << "---------------------------------------------------------" RESET_COLOR <<endl;
                cout << endl;
                system("pause");
                limpiarConsola();
                break;
            case 6:
                if (SerieVacia(serie)){
                    cout << AMARILLO_T "No hay series existentes." RESET_COLOR<< endl;
                }
                else{
                    ordernarAlfabeticamente(&serie);
                }
                cout << endl;
                system("pause");
                limpiarConsola();
                break;
            case 7:
                cout << ROJO_T << "---------------------------------------------------------" <<endl;
                cout << ">            TOP 3 SERIES CON MAYOR AUDIENCIA           <" << endl;
                mostrarLasTresSeriesConMayorAudiencia(serie);
                cout <<ROJO_T "---------------------------------------------------------" RESET_COLOR <<endl;
                cout << endl;
                system("pause");
                limpiarConsola();
                break;
            case 8:
                episodioConMayorDuracion(serie);
                system("pause");
                limpiarConsola();
                break;
            case 9:
                cout << ROJO_T << "---------------------------------------------------------"<<endl;
                cout << ">                    BUSCAR EPISODIO:                   <" << endl;
                cout << "---------------------------------------------------------" RESET_COLOR <<endl;
                cout << "Ingrese el nombre de la serie cuyo capitulo desea buscar: ";
                getline(cin,nombre);
                serie = BuscarSerie(serie, nombre);
                if (serie == NULL)
                {
                    cout << AMARILLO_T"La serie no existe." RESET_COLOR<< endl;
                    cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
                }
                else {
                    auxiliarEp = buscarEpisodioEnUnaSerieEspecifico(serie);
                    if (auxiliarEp == NULL)
                    {
                        cout << AMARILLO_T"No existe el episodio." RESET_COLOR<< endl;
                        cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
                    }
                    else
                    {
                        cout << "Serie: " << serie->nombre << endl;
                        cout << "Episodio buscado: " << endl;
                        cout << "Titulo: " << auxiliarEp->titulo << endl;
                        cout << "Numero de episodio: " << auxiliarEp->numeroEp << endl;
                        cout << "Duracion: " << auxiliarEp->duracion << "min" << endl;
                        cout << "Calificacion: " << auxiliarEp->calificacion << endl;
                        cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
                    }
                }
                cout<<endl;
                system("pause");
                limpiarConsola();
                break;
            case 10:
                cout << ROJO_T "---------------------------------------------------------" <<endl;
                cout << ">          PROMEDIO DE CALIFICACION DE EPISODIOS:       <" << endl;
                cout << "---------------------------------------------------------" RESET_COLOR <<endl;
                cout << "Ingrese el nombre de la serie cuyos episodios desea saber su promedio de calificacion: ";
                getline(cin,nombre);
                auxiliarSerie = BuscarSerie(serie, nombre);
                //cout << auxiliarSerie->nombre;
                if (SerieVacia(auxiliarSerie))
                {
                    cout << AMARILLO_T"La serie no existe." RESET_COLOR<< endl;
                    cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
                }
                else{
                    promedio = calcularPromedioCalificacion(auxiliarSerie->primerEp);
                    cout << "La puntuacion promedio de la serie " << auxiliarSerie->nombre << " es: " << promedio << RESET_COLOR<< endl;
                    cout << ROJO_T <<"---------------------------------------------------------" RESET_COLOR <<endl;
                }
                cout<<endl;
                system("pause");
                limpiarConsola();
                break;
            case 11:
                mostrarCapitulosConMayorRatingPorSerie(serie);
                cout<<endl;
                system("pause");
                limpiarConsola();
                break;
            case 12:
                guardarSerieConMayorAudienciaEnArchivo(serie,"C:\\datos\\");
                break;
            case 13:
                guardarDatosEnArchivo(serie,"C:\\datos\\series_data.txt");
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion no valida" << endl;
                cout << endl;
                system("pause");
                limpiarConsola();
                cin.clear();
                cin.ignore();
                break;
        }
    } while (opcion != 13);
}
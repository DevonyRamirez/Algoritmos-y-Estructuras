#include <iostream>
#include <string>
#include <vector>
#include <random>// 
#include <time.h>// libreria de tiempo, generar tiempitos
#include <windows.h>//libreria de colores wiiii
#include <sstream>//convertir cadena de texto en numeros, agregada para el menu
#include <limits>//libreria para validacion de datos, agregada para el 
#include <cstdlib> //limpiar pantalla
#include <conio.h>
using namespace std;

/* Elaborado por: Itzel La Rosa y Devony Ramirez
    Profesora: Lia Mendoza
 */
void limpiarPantalla() {
    system("cls");
}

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

//GENERADOR DE TIEMPO DADO POR LIA
int generar_tiempo_id(int limiteinf, int limitesup) {
    static default_random_engine generador(time(nullptr));
    uniform_int_distribution<int> distribucion(limiteinf, limitesup);
    return distribucion(generador);
}

//COLORES
void SetColor(int textColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);  
    SetConsoleTextAttribute(hConsole, textColor);  
}

//GENERAR GENERO ALEATORIO
string obtenerGeneroAleatorio() {
    // Vector de géneros disponibles
    vector<string> generos = {
        "Accion", "Comedia", "Drama", "Terror",
        "Ciencia Ficcion", "Fantasia", "Documental",
        "Romance", "Suspenso", "Animacion","Historia","Musical"
    };

    // Elegir un índice aleatorio del vector
    int indiceAleatorio = generar_tiempo_id(0, generos.size() - 1);

    // Retornar el género correspondiente
    return generos[indiceAleatorio];
}

serie* crearSerie(string nom) {
    serie* nuevaSerie = new serie();
    nuevaSerie->nombreSerie = nom;
    nuevaSerie->genero = obtenerGeneroAleatorio();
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

// FUNCION PARA COLOCAR MINUSCULITAS para loa ordenacion
string toLowerCase(const string& str) {
    string result = str;
    for (char& c : result) {
        c = tolower(c); 
    }
    return result;
}

//RESPUESTAS VALIDAS 
bool esRespuestaValida() {
    string respuesta;
    getline(cin, respuesta);

    if (respuesta.empty()) {
        cout << "|| La respuesta no puede estar vacia. Por favor, ingresa una respuesta.\n";
        return false; 
    }
    
    return true; 
}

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

//CALCULAR LOS EPISODIOS DE LA SERIES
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

//esto son las series que se muestran en todo el menu, estan aqui arrriba porque son llamadas varias veces
void mostrarSeriesmenu(serie* lista){
    SetColor(15);
    cout<<"-------------------------------------------\n";
    SetColor(14);
    cout<<"|      Series disponibles en la lista      |\n";
    SetColor(15);
    cout<<"-------------------------------------------\n";
    if(listaVaciaSerie(lista)){
        SetColor(13);
        cout<<"|  No hay series disponibles en la lista   |\n";
    }
    else{
        int i =1;
        while(!listaVaciaSerie(lista)){
            int cantidadEp = cantidadEpisodio(lista->listaEpisodio);
            SetColor(15);
            cout<<"| "<<i<<". "<< lista->nombreSerie<<" ";
            cout<<" ("<<cantidadEp<<" episodios)\n";
            SetColor(4);
            cout<<"  _______________________________________  \n";        
            i++;
            lista=lista->proxSerie;
            
        }
    }
    SetColor(15);
    cout<<"-------------------------------------------\n";

}


// FUNCIONES DE BUSQUEDA
serie* buscarSerie(serie* lista, string nom) {
    serie* aux = lista;
    while (aux != NULL && toLowerCase(aux->nombreSerie) != toLowerCase(nom)) {
        aux = aux->proxSerie;
    }
    return aux;
}

episodios* buscarEpisodio(episodios* lista, string nom) {
    episodios* aux = lista;

    while (aux != NULL && toLowerCase(aux->nombreEpisodio)!=toLowerCase(nom)) {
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


//FUNCIONES DE INSERCION**
void insertarUltimaSerie(serie** lista, string nom) {
    serie* nuevaSerie = crearSerie(nom);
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

void eliminarSerie(serie** lista, string nom) {
    serie* mover = *lista;
    serie* anterior = NULL;
    while (mover != NULL && toLowerCase(mover->nombreSerie) != toLowerCase(nom)) {
        anterior = mover;
        mover = mover->proxSerie;
    }

    if (mover == NULL) {
        SetColor(13);
        cout<<"|| La serie no esta registrada."<<endl;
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
    while (mover != NULL && toLowerCase(mover->nombreEpisodio) != toLowerCase(nom)) {
        anterior = mover;
        mover = mover->proxEpisodio;
    }

    if (mover == NULL) {
        SetColor(13);
        cout<<"|| El episodio no esta registrado." <<endl;
    } else {

        if (mover == *lista) {
            *lista = (*lista)->proxEpisodio;
        } else {
            anterior->proxEpisodio = mover->proxEpisodio;
        }
        delete mover;
    }
}


// ORDENACION ALFABETICA
void ordenarSeriesAlfabeticamente(serie** inicio) {
    if (listaVaciaSerie(*inicio)) {
        SetColor(13);
        cout << "|| La lista de series esta vacia para hacer ordenamiento, por favor llenala :D." << endl;
        return;
    }

    bool intercambio; 
    serie* aux1;
    serie* aux2;

    do {
        intercambio = false;  
        aux1 = *inicio;

        while (aux1 != NULL && aux1->proxSerie != NULL) {
            aux2 = aux1->proxSerie;

            if (toLowerCase(aux1->nombreSerie) > toLowerCase(aux2->nombreSerie)) {

                swap(aux1->nombreSerie, aux2->nombreSerie);
                swap(aux1->genero, aux2->genero);
                swap(aux1->audienciaSerie, aux2->audienciaSerie);
                swap(aux1->clasSerie, aux2->clasSerie);
                swap(aux1->fechaSerie, aux2->fechaSerie);
                swap(aux1->duracionSerie, aux2->duracionSerie);
                swap(aux1->listaEpisodio, aux2->listaEpisodio);

                intercambio = true;  
            }
            aux1 = aux1->proxSerie;
        }
    } while (intercambio);  

    SetColor(14);
    cout << "Se ordenaron las series de manera alfabetica." << endl;
    cout << endl;
    mostrarSeriesmenu(*inicio);  
}

//funcion para pausar hasta dar enter
void pausarPantalla() {
    SetColor(14);
    cout<< "\nPresiona Enter para continuar.";
    cin.get();  
}
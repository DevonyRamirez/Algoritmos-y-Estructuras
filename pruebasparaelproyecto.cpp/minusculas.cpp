#include <iostream>
#include <string>

using namespace std;  // Esto permite usar directamente las funciones y tipos del espacio de nombres std

int main() {
    string frase;  // Ahora puedes usar 'string' directamente sin std::
    
    cout << "Introduce una frase: " << endl;  // Puedes usar 'cout' directamente
    getline(cin, frase);  // Puedes usar 'cin' directamente
    
    // Convierte cada caracter de la frase a minúsculas manualmente
    for (char& c : frase) {
        if (c >= 'A' && c <= 'Z') {  // Si el caracter es una mayúscula
            c = c + ('a' - 'A');  // Convierte a minúscula sumando la diferencia en ASCII
        }
    }
    
    cout << "La frase en minúsculas es: " << frase << endl;  // Puedes usar 'cout' directamente
    
    return 0;
}
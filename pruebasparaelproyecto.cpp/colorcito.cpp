#include <iostream>
#include <windows.h>
using namespace std;

int main() {
    // Definir el manejador de la consola
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // Iterar sobre los 16 colores posibles (0 a 15)
    for (int i = 0; i < 16; i++) {
        // Cambiar el color del texto en la consola
        SetConsoleTextAttribute(hConsole, i);

        // Imprimir el texto con el color actual
        cout << "Color " << i << endl;
    }

    // Restaurar el color original (blanco sobre fondo negro)
    SetConsoleTextAttribute(hConsole, 7); // 7 es blanco sobre fondo negro
    return 0;
}
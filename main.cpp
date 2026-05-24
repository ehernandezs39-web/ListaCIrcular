#include <iostream>
#include <string>
#include <conio.h>

// by EmersonHernandez


using namespace std;

struct Cancion {
    string nombre;
    string artista;
    string duracion;
    Cancion* siguiente;
    Cancion* anterior;
};

Cancion* inicio = NULL;

void agregarCancion() {
    Cancion* nueva = new Cancion();

    cin.ignore();

    cout << "Ingrese nombre de la cancion: ";
    getline(cin, nueva->nombre);

    cout << "Ingrese artista: ";
    getline(cin, nueva->artista);

    cout << "Ingrese duracion: ";
    getline(cin, nueva->duracion);

    if (inicio == NULL) {
        inicio = nueva;
        nueva->siguiente = nueva;
        nueva->anterior = nueva;
    } else {
        Cancion* ultimo = inicio->anterior;

        ultimo->siguiente = nueva;
        nueva->anterior = ultimo;

        nueva->siguiente = inicio;
        inicio->anterior = nueva;
    }

    cout << "\nCancion agregada correctamente.\n";
}

void mostrarLista() {

    if (inicio == NULL) {
        cout << "\nNo hay canciones registradas.\n";
        return;
    }

    Cancion* actual = inicio;
    int contador = 1;

    cout << "\n--- LISTA COMPLETA ---\n";

    do {

        cout << "\nCancion #" << contador << endl;
        cout << "Nombre: " << actual->nombre << endl;
        cout << "Artista: " << actual->artista << endl;
        cout << "Duracion: " << actual->duracion << endl;

        actual = actual->siguiente;
        contador++;

    } while (actual != inicio);
}

void mostrarCancion(Cancion* actual) {

    system("cls");

    cout << "=== REPRODUCIENDO ===\n\n";

    cout << "Cancion: " << actual->nombre << endl;
    cout << "Artista: " << actual->artista << endl;
    cout << "Duracion: " << actual->duracion << endl;

    cout << "\nFlecha derecha -> siguiente";
    cout << "\nFlecha izquierda -> anterior";
    cout << "\nESC -> salir\n";
}

void reproducirPlaylist() {

    if (inicio == NULL) {
        cout << "\nNo hay canciones registradas.\n";
        return;
    }

    Cancion* actual = inicio;

    int tecla;

    mostrarCancion(actual);

    do {

        tecla = getch();

        if (tecla == 0 || tecla == 224) {

            tecla = getch();

            if (tecla == 77) {

                actual = actual->siguiente;
                mostrarCancion(actual);

            } else if (tecla == 75) {

                actual = actual->anterior;
                mostrarCancion(actual);
            }
        }

    } while (tecla != 27);
}

int main() {

    int opcion;

    do {

        system("cls");

        cout << "===== REPRODUCTOR DE MUSICA =====\n";
        cout << "1. Agregar cancion\n";
        cout << "2. Mostrar lista completa\n";
        cout << "3. Reproducir playlist\n";
        cout << "4. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch(opcion) {

            case 1:
                agregarCancion();
                break;

            case 2:
                mostrarLista();
                break;

            case 3:
                reproducirPlaylist();
                break;

            case 4:
                cout << "\nSaliendo...\n";
                break;

            default:
                cout << "\nOpcion invalida.\n";
        }

        if(opcion != 4) {

            cout << "\nPresione una tecla para continuar...";
            getch();
        }

    } while(opcion != 4);

    return 0;
}

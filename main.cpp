#include <iostream>
using namespace std;

struct Nodo {
  int dato;
  Nodo *siguiente;
};

// Función para insertar al final de la lista para mantener el orden de ingreso
void insertarFinal(Nodo *&cabeza, int dato) {
  Nodo *nuevo = new Nodo(); // Se reserva memoria con new
  nuevo->dato = dato;
  nuevo->siguiente = nullptr;

  if (cabeza == nullptr) {
    cabeza = nuevo;
  } else {
    Nodo *actual = cabeza;
    while (actual->siguiente != nullptr) {
      actual = actual->siguiente;
    }
    actual->siguiente = nuevo;
  }
}

void mostrarLista(Nodo *cabeza) {
  Nodo *actual = cabeza;

  cout << "\nContenido de la lista:\n\n";
  if (actual == nullptr) {
    cout << "La lista esta vacia." << endl;
    return;
  }

  // Recorrido de la lista y formato de impresion
  while (actual != nullptr) {
    cout << "[" << actual->dato << " | ";
    if (actual->siguiente != nullptr) {
      cout << "* ] -> ";
    } else {
      cout << "NULL]";
    }
    actual =
        actual
            ->siguiente; // Avanza al siguiente nodo para evitar bucle infinito
  }
  cout << "\n" << endl;
}

// Funcion para liberar la memoria dinamicamente usando delete
void liberarMemoria(Nodo *&cabeza) {
  Nodo *actual = cabeza;
  while (actual != nullptr) {
    Nodo *siguiente = actual->siguiente;
    delete actual; // Se libera la memoria de cada nodo
    actual = siguiente;
  }
  cabeza = nullptr;
}

void mostrarMenu() {
  cout << "--- MENU ---\n";
  cout << "1-Ingresar datos\n";
  cout << "2-Mostrar lista\n";
  cout << "3-Salir\n";
  cout << "Ingrese una opcion: ";
}

int main() {
  Nodo *cabeza = nullptr;
  int seleccion;
  char seleccion2;
  int dato;

  // Bucle principal para que el menu se repita hasta elegir Salir
  do {
    mostrarMenu();
    cin >> seleccion;

    switch (seleccion) {
    case 1:
      do {
        cout << "Ingrese dato: ";
        cin >> dato;
        insertarFinal(cabeza,
                      dato); // Se inserta enlazando los nodos dinamicamente

        cout << "¿Desea ingresar un nuevo valor? (S/N): ";
        cin >> seleccion2;
      } while (seleccion2 == 'S' || seleccion2 == 's'); // Ciclo de insercion
      break; // El break evita que pase al case 2

    case 2:
      mostrarLista(cabeza);
      break;

    case 3:
      cout << "Saliendo del programa y liberando memoria..." << endl;
      break;

    default:
      cout << "Opcion no valida. Intente de nuevo.\n" << endl;
    }
  } while (seleccion != 3);

  // Se llama a la funcion que libera toda la memoria al terminar el programa
  liberarMemoria(cabeza);

  return 0;
}
/**
 * @file main.cpp
 * @brief Programa principal para la gestion de eventos
 * @author Adam Ben Chacha
 */

#include "arboleventos.hpp"
#include <iostream>
#include <string>

using namespace std;

/**
 * @brief Muestra el menu de opciones
 */
void mostrarMenu() {
    cout << "\n===== SISTEMA DE GESTION DE EVENTOS =====" << endl;
    cout << "1. Cargar eventos desde fichero" << endl;
    cout << "2. Insertar evento manualmente" << endl;
    cout << "3. Buscar evento por fecha" << endl;
    cout << "4. Mostrar todos los eventos (orden cronologico)" << endl;
    cout << "5. Mostrar informacion del arbol" << endl;
    cout << "6. Recorrer con iterador" << endl;
    cout << "0. Salir" << endl;
    cout << "Opcion: ";
}

/**
 * @brief Funcion principal
 */
int main() {
    ArbolEventos arbol;
    int opcion;
    
    do {
        mostrarMenu();
        cin >> opcion;
        cin.ignore(); //limpiar buffer
        
        switch(opcion) {
            case 1: {
                string nombreFichero;
                cout << "Introduce el nombre del fichero: ";
                getline(cin, nombreFichero);
                
                if (arbol.cargarDesdeFichero(nombreFichero)) {
                    cout << "Eventos cargados correctamente." << endl;
                } else {
                    cout << "Error: No se pudo abrir el fichero." << endl;
                }
                break;
            }
            
            case 2: {
                int dia, mes, anio;
                string descripcion;
                
                cout << "Dia: ";
                cin >> dia;
                cout << "Mes: ";
                cin >> mes;
                cout << "Anio: ";
                cin >> anio;
                cin.ignore();
                cout << "Descripcion: ";
                getline(cin, descripcion);
                
                Evento e(dia, mes, anio, descripcion);
                arbol.insertar(e);
                cout << "Evento insertado correctamente." << endl;
                break;
            }
            
            case 3: {
                int dia, mes, anio;
                cout << "Dia: ";
                cin >> dia;
                cout << "Mes: ";
                cin >> mes;
                cout << "Anio: ";
                cin >> anio;
                
                const Evento* encontrado = arbol.buscar(dia, mes, anio);
                if (encontrado != nullptr) {
                    cout << "Evento encontrado: " << *encontrado << endl;
                } else {
                    cout << "No existe ningun evento en esa fecha." << endl;
                }
                break;
            }
            
            case 4: {
                if (arbol.estaVacio()) {
                    cout << "El arbol esta vacio." << endl;
                } else {
                    cout << "\n--- EVENTOS EN ORDEN CRONOLOGICO ---" << endl;
                    arbol.mostrarInorden();
                }
                break;
            }
            
            case 5: {
                cout << "\n--- INFORMACION DEL ARBOL ---" << endl;
                cout << "Numero de eventos: " << arbol.tamano() << endl;
                cout << "Altura del arbol: " << arbol.altura() << endl;
                cout << "Esta vacio: " << (arbol.estaVacio() ? "Si" : "No") << endl;
                break;
            }
            
            case 6: {
                if (arbol.estaVacio()) {
                    cout << "El arbol esta vacio." << endl;
                } else {
                    cout << "\n--- RECORRIDO CON ITERADOR ---" << endl;
                    ArbolEventos::Iterator it = arbol.obtenerIterador();
                    int contador = 1;
                    
                    while (it.hayMas()) {
                        cout << contador++ << ". " << it.siguiente() << endl;
                    }
                }
                break;
            }
            
            case 0:
                cout << "Saliendo del programa..." << endl;
                break;
                
            default:
                cout << "Opcion no valida." << endl;
        }
        
    } while (opcion != 0);
    
    return 0;
}
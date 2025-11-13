#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Vuelo.h"
#include "GeneradorVuelos.h"
#include "ArbolVuelos.h"
#include "OrdenadorVuelos.h"
#include "HashTable.h"
using namespace std;

// Función para imprimir vuelo (para el árbol)
void imprimirVuelo(Vuelo v) {
    v.mostrar();
}

int main() {
    srand(time(0)); 

    GeneradorVuelos generador;
    HashTable* hashTable = nullptr;
    int opcion;

    do {
        cout << "\n========================================" << endl;
        cout << "  SISTEMA DE REGISTRO DE VUELOS" << endl;
        cout << "========================================" << endl;
        cout << "1. Generar datos" << endl;
        cout << "2. Indexar en arbol binario de busqueda" << endl;
        cout << "3. Ordenar por ID VUELO" << endl;
        cout << "4. Hash Table" << endl;
        cout << "5. Salir" << endl;
        cout << "========================================" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
        case 1: {
            cout << "\n=== GENERAR DATOS ===" << endl;
            cout << "1. Generar dataset completo (10,000 - 50,000)" << endl;
            cout << "2. Generar 10 vuelos (para dibujar arbol)" << endl;
            cout << "Opcion: ";
            int subopcion;
            cin >> subopcion;

            if (subopcion == 1) {
                generador.generarDatos();
                generador.mostrarPrimeros(10);
            }
            else if (subopcion == 2) {
                generador.generarDatosPequeno();
            }
            break;
        }

        case 2: {
            if (generador.getCantidad() == 0) {
                cout << "\nError: Primero debe generar datos (opcion 1)" << endl;
                break;
            }

            cout << "\n=== INDEXAR EN ARBOL BINARIO ===" << endl;
            cout << "Seleccione campo para indexar:" << endl;
            cout << "1. ID AEROLINEA" << endl;
            cout << "2. ID VUELO" << endl;
            cout << "3. MATRICULA AVION" << endl;
            cout << "Opcion: ";
            int criterio;
            cin >> criterio;

            if (criterio < 1 || criterio > 3) {
                cout << "Opcion invalida" << endl;
                break;
            }

            ArbolVuelos arbol(imprimirVuelo, criterio);

            cout << "\nInsertando " << generador.getCantidad() << " vuelos en el arbol..." << endl;

            int insertados = 0;
            for (auto& v : generador.getDataset()) {
                if (arbol.insertar(v)) {
                    insertados++;
                }
            }

            cout << "Vuelos insertados: " << insertados << endl;
            cout << "Total de nodos en arbol: " << arbol.cantidad() << endl;

            cout << "\nMostrar recorrido INORDEN? (1=Si, 0=No): ";
            int mostrar;
            cin >> mostrar;

            if (mostrar == 1) {
                cout << "\n=== RECORRIDO INORDEN ===" << endl;
                Vuelo::mostrarEncabezado();
                arbol.inOrden();
                cout << string(55, '-') << endl;
            }

            break;
        }

        case 3: {
            // OPCIÓN 3: Ordenar
            if (generador.getCantidad() == 0) {
                cout << "\nError: Primero debe generar datos (opcion 1)" << endl;
                break;
            }

            cout << "\n=== ORDENAR VUELOS ===" << endl;
            cout << "Seleccione campo para ordenar:" << endl;
            cout << "1. ID AEROLINEA" << endl;
            cout << "2. ID VUELO" << endl;
            cout << "3. MATRICULA AVION" << endl;
            cout << "Opcion: ";
            int criterio;
            cin >> criterio;

            if (criterio < 1 || criterio > 3) {
                cout << "Opcion invalida" << endl;
                break;
            }

            // Crear copia del dataset para ordenar
            vector<Vuelo> copia = generador.getDataset();

            cout << "\nOrdenando " << copia.size() << " vuelos..." << endl;

            OrdenadorVuelos ordenador(criterio);
            ordenador.ordenar(copia);

            cout << "Ordenamiento completado!" << endl;

            cout << "\nMostrar primeros 20 vuelos ordenados? (1=Si, 0=No): ";
            int mostrar;
            cin >> mostrar;

            if (mostrar == 1) {
                cout << "\n=== PRIMEROS 20 VUELOS ORDENADOS ===" << endl;
                Vuelo::mostrarEncabezado();
                for (int i = 0; i < 20 && i < copia.size(); i++) {
                    copia[i].mostrar();
                }
                cout << string(55, '-') << endl;
            }

            break;
        }

        case 4: {
            // OPCIÓN 4: Hash Table
            if (generador.getCantidad() == 0) {
                cout << "\nError: Primero debe generar datos (opcion 1)" << endl;
                break;
            }

            cout << "\n=== HASH TABLE ===" << endl;
            cout << "1. Crear e indexar Hash Table" << endl;
            cout << "2. Buscar por matricula" << endl;
            cout << "3. Mostrar estadisticas" << endl;
            cout << "4. Mostrar contenido" << endl;
            cout << "Opcion: ";
            int subopcion;
            cin >> subopcion;

            if (subopcion == 1) {
                // Crear nueva tabla
                if (hashTable != nullptr) {
                    delete hashTable;
                }
                hashTable = new HashTable();

                cout << "\nIndexando " << generador.getCantidad() << " vuelos..." << endl;

                for (auto& v : generador.getDataset()) {
                    hashTable->insertar(v);
                }

                cout << "Indexacion completada!" << endl;
                hashTable->mostrarEstadisticas();
            }
            else if (subopcion == 2) {
                if (hashTable == nullptr) {
                    cout << "\nError: Primero debe crear la Hash Table (opcion 4.1)" << endl;
                    break;
                }

                cout << "\nIngrese matricula a buscar (ej: AB456): ";
                string mat;
                cin >> mat;

                Vuelo resultado;
                if (hashTable->buscar(mat, resultado)) {
                    cout << "\nVuelo encontrado:" << endl;
                    Vuelo::mostrarEncabezado();
                    resultado.mostrar();
                    cout << string(55, '-') << endl;
                }
                else {
                    cout << "\nVuelo no encontrado" << endl;
                }
            }
            else if (subopcion == 3) {
                if (hashTable == nullptr) {
                    cout << "\nError: Primero debe crear la Hash Table (opcion 4.1)" << endl;
                    break;
                }
                hashTable->mostrarEstadisticas();
            }
            else if (subopcion == 4) {
                if (hashTable == nullptr) {
                    cout << "\nError: Primero debe crear la Hash Table (opcion 4.1)" << endl;
                    break;
                }
                hashTable->mostrarContenido();
            }

            break;
        }

        case 5:
            cout << "\nSaliendo del sistema..." << endl;
            break;

        default:
            cout << "\nOpcion invalida" << endl;
            break;
        }

    } while (opcion != 5);

    if (hashTable != nullptr) {
        delete hashTable;
    }

    return 0;
}

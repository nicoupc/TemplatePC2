#pragma once
#include <vector>
#include <iostream>
#include "Vuelo.h"
using namespace std;

class GeneradorVuelos {
private:
    vector<Vuelo> dataset;
    int cantidadVuelos;

public:
    GeneradorVuelos() {
        cantidadVuelos = 0;
    }

    // Generar dataset con N vuelos aleatorios (10,000 <= N <= 50,000)
    void generarDatos() {
        // Limpiar dataset anterior
        dataset.clear();

        // Generar cantidad aleatoria entre 10,000 y 50,000
        cantidadVuelos = 10000 + rand() % 40001;

        cout << "\nGenerando " << cantidadVuelos << " vuelos..." << endl;

        // Generar cada vuelo
        for (int i = 0; i < cantidadVuelos; i++) {
            int nro = i + 1;
            int aerolinea = 1000 + rand() % 9000;  // 4 dígitos (1000-9999)
            int vuelo = 10000 + rand() % 90000;    // 5 dígitos (10000-99999)
            string matricula = Vuelo::generarMatricula();

            Vuelo v(nro, aerolinea, vuelo, matricula);
            dataset.push_back(v);
        }

        cout << "Datos generados exitosamente!" << endl;
    }

    // Generar solo 10 vuelos para dibujar árbol
    void generarDatosPequeno() {
        dataset.clear();
        cantidadVuelos = 10;

        cout << "\nGenerando 10 vuelos para dibujo:" << endl;
        Vuelo::mostrarEncabezado();

        for (int i = 0; i < cantidadVuelos; i++) {
            int nro = i + 1;
            int aerolinea = 1000 + rand() % 9000;
            int vuelo = 10000 + rand() % 90000;
            string matricula = Vuelo::generarMatricula();

            Vuelo v(nro, aerolinea, vuelo, matricula);
            dataset.push_back(v);
            v.mostrar();  // Mostrar para captura
        }

        cout << string(55, '-') << endl;
    }

    // Obtener el dataset
    vector<Vuelo>& getDataset() {
        return dataset;
    }

    // Obtener cantidad
    int getCantidad() {
        return cantidadVuelos;
    }

    // Mostrar primeros N vuelos
    void mostrarPrimeros(int n) {
        cout << "\nMostrando primeros " << n << " vuelos:" << endl;
        Vuelo::mostrarEncabezado();
        for (int i = 0; i < n && i < cantidadVuelos; i++) {
            dataset[i].mostrar();
        }
        cout << string(55, '-') << endl;
    }
};

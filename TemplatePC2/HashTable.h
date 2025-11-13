#pragma once
#include <list>
#include <string>
#include <iostream>
#include "Vuelo.h"
using namespace std;

class HashTable {
private:
    static const int TAMANO = 1000;  // Tamaño de la tabla
    list<Vuelo>* tabla;  // Array de listas

    // Función hash basada en MATRICULA
    // Ejemplo: "AB456" -> (A*26 + B)*1000 + 456
    int funcionHash(string matricula) {
        int suma = 0;
        
        // Primera letra (A=0, B=1, ..., Z=25)
        suma += (matricula[0] - 'A') * 26;
        
        // Segunda letra
        suma += (matricula[1] - 'A');
        
        // Los 3 dígitos
        int digitos = stoi(matricula.substr(2, 3));
        suma += digitos;
        
        // Aplicar módulo para mantener dentro del rango
        return suma % TAMANO;
    }

public:
    HashTable() {
        tabla = new list<Vuelo>[TAMANO];
    }

    ~HashTable() {
        delete[] tabla;
    }

    // Insertar con colisión en posición ALEATORIA
    void insertar(Vuelo v) {
        int indice = funcionHash(v.getMatricula());
        
        if (tabla[indice].empty()) {
            // Si la lista está vacía, agregar al final
            tabla[indice].push_back(v);
        }
        else {
            // COLISIÓN: Insertar en posición aleatoria
            int tamano = tabla[indice].size();
            int posAleatoria = rand() % (tamano + 1);  // 0 hasta tamano
            
            auto it = tabla[indice].begin();
            advance(it, posAleatoria);
            tabla[indice].insert(it, v);
        }
    }

    // Buscar por matrícula
    bool buscar(string matricula, Vuelo& resultado) {
        int indice = funcionHash(matricula);
        
        for (auto& v : tabla[indice]) {
            if (v.getMatricula() == matricula) {
                resultado = v;
                return true;
            }
        }
        return false;
    }

    // Mostrar estadísticas de la tabla
    void mostrarEstadisticas() {
        int usados = 0;
        int colisiones = 0;
        int maxColisiones = 0;

        for (int i = 0; i < TAMANO; i++) {
            int tam = tabla[i].size();
            if (tam > 0) {
                usados++;
                if (tam > 1) {
                    colisiones++;
                    if (tam > maxColisiones) {
                        maxColisiones = tam;
                    }
                }
            }
        }

        cout << "\n=== ESTADISTICAS HASH TABLE ===" << endl;
        cout << "Tamano tabla: " << TAMANO << endl;
        cout << "Indices usados: " << usados << endl;
        cout << "Indices con colisiones: " << colisiones << endl;
        cout << "Maxima colision: " << maxColisiones << " elementos" << endl;
        cout << "Factor de carga: " << (usados * 100.0 / TAMANO) << "%" << endl;
    }

    // Mostrar contenido (solo primeros 10 índices con datos)
    void mostrarContenido() {
        cout << "\n=== CONTENIDO HASH TABLE (primeros 10 indices) ===" << endl;
        int mostrados = 0;
        
        for (int i = 0; i < TAMANO && mostrados < 10; i++) {
            if (!tabla[i].empty()) {
                cout << "\n[Indice " << i << " - " << tabla[i].size() << " elementos]" << endl;
                Vuelo::mostrarEncabezado();
                for (auto& v : tabla[i]) {
                    v.mostrar();
                }
                cout << string(55, '-') << endl;
                mostrados++;
            }
        }
    }
};

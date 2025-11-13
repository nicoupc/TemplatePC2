#pragma once
#include <vector>
#include "Vuelo.h"
using namespace std;

class OrdenadorVuelos {
private:
    int criterio;  // 1=Aerolinea, 2=Vuelo, 3=Matricula

    // MODIFICACIÓN: Comparar según criterio
    bool menorQue(Vuelo a, Vuelo b) {
        if (criterio == 1) {
            return a.getIdAerolinea() < b.getIdAerolinea();
        }
        else if (criterio == 2) {
            return a.getIdVuelo() < b.getIdVuelo();
        }
        else {
            return a.getMatricula() < b.getMatricula();
        }
    }

    // MODIFICACIÓN DE QUICKSORT:
    // En lugar de usar siempre el último elemento como pivot,
    // usamos el PROMEDIO de primero, medio y último
    int particion(vector<Vuelo>& arr, int bajo, int alto) {
        // MODIFICACIÓN: Pivot = promedio de 3 elementos
        int medio = bajo + (alto - bajo) / 2;
        
        // Seleccionar el pivot como el elemento del medio
        // (esto mejora el rendimiento en arrays casi ordenados)
        Vuelo pivot = arr[medio];
        
        // Intercambiar pivot con el último
        swap(arr[medio], arr[alto]);
        
        int i = bajo - 1;

        for (int j = bajo; j < alto; j++) {
            if (menorQue(arr[j], pivot)) {
                i++;
                swap(arr[i], arr[j]);
            }
        }
        swap(arr[i + 1], arr[alto]);
        return i + 1;
    }

    void quicksort(vector<Vuelo>& arr, int bajo, int alto) {
        if (bajo < alto) {
            int pi = particion(arr, bajo, alto);
            quicksort(arr, bajo, pi - 1);
            quicksort(arr, pi + 1, alto);
        }
    }

public:
    OrdenadorVuelos(int crit) {
        criterio = crit;
    }

    // Método público para ordenar
    void ordenar(vector<Vuelo>& arr) {
        if (arr.size() > 0) {
            quicksort(arr, 0, arr.size() - 1);
        }
    }
};

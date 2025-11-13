#pragma once
#include <functional>
#include "Vuelo.h"
using namespace std;

template <class T>
class Nodo {
public:
    T elemento;
    Nodo<T>* izq;
    Nodo<T>* der;
    Nodo() : izq(nullptr), der(nullptr) {}
};

class ArbolVuelos {
private:
    Nodo<Vuelo>* raiz;
    void (*procesar)(Vuelo);
    int criterio;  // 1=Aerolinea, 2=Vuelo, 3=Matricula

    // Comparar según el criterio seleccionado
    int comparar(Vuelo a, Vuelo b) {
        if (criterio == 1) {
            return a.getIdAerolinea() - b.getIdAerolinea();
        }
        else if (criterio == 2) {
            return a.getIdVuelo() - b.getIdVuelo();
        }
        else {  // criterio == 3
            return a.getMatricula().compare(b.getMatricula());
        }
    }

    bool _insertar(Nodo<Vuelo>*& nodo, Vuelo e) {
        if (nodo == nullptr) {
            nodo = new Nodo<Vuelo>();
            nodo->elemento = e;
            nodo->izq = nullptr;
            nodo->der = nullptr;
            return true;
        }
        else {
            int r = comparar(nodo->elemento, e);
            if (r == 0) return false;  // Duplicado
            else if (r < 0) {
                return _insertar(nodo->der, e);
            }
            else {
                return _insertar(nodo->izq, e);
            }
        }
    }

    void _inOrden(Nodo<Vuelo>* nodo) {
        if (nodo != nullptr) {
            _inOrden(nodo->izq);
            procesar(nodo->elemento);
            _inOrden(nodo->der);
        }
    }

    int cantidadNodos(Nodo<Vuelo>* nodo) {
        if (nodo == nullptr) return 0;
        return 1 + cantidadNodos(nodo->izq) + cantidadNodos(nodo->der);
    }

public:
    ArbolVuelos(void(*otroPunteroAFuncion)(Vuelo), int crit) {
        raiz = nullptr;
        procesar = otroPunteroAFuncion;
        criterio = crit;
    }

    bool insertar(Vuelo e) {
        return _insertar(raiz, e);
    }

    void inOrden() {
        _inOrden(raiz);
    }

    int cantidad() {
        return cantidadNodos(raiz);
    }
};

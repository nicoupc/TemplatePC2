#pragma once
#include <string>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <iomanip>
using namespace std;

class Vuelo {
private:
    int nro_registro;
    int id_aerolinea;
    int id_vuelo;      // 5 dígitos
    string matricula;   // 2 letras + 3 dígitos (ej: AB456)

public:
    Vuelo() {
        nro_registro = 0;
        id_aerolinea = 0;
        id_vuelo = 0;
        matricula = "";
    }

    Vuelo(int nro, int aerolinea, int vuelo, string mat) {
        nro_registro = nro;
        id_aerolinea = aerolinea;
        id_vuelo = vuelo;
        matricula = mat;
    }

    int getNroRegistro() { return nro_registro; }
    int getIdAerolinea() { return id_aerolinea; }
    int getIdVuelo() { return id_vuelo; }
    string getMatricula() { return matricula; }

    void setNroRegistro(int nro) { nro_registro = nro; }
    void setIdAerolinea(int aerolinea) { id_aerolinea = aerolinea; }
    void setIdVuelo(int vuelo) { id_vuelo = vuelo; }
    void setMatricula(string mat) { matricula = mat; }

    static string generarMatricula() {
        string mat = "";
        // 2 letras aleatorias (A-Z)
        mat += char('A' + rand() % 26);
        mat += char('A' + rand() % 26);
        // 3 dígitos aleatorios
        for (int i = 0; i < 3; i++) {
            mat += char('0' + rand() % 10);
        }
        return mat;
    }

    void mostrar() {
        cout << setw(10) << nro_registro 
             << setw(15) << id_aerolinea 
             << setw(15) << id_vuelo 
             << setw(15) << matricula << endl;
    }

    static void mostrarEncabezado() {
        cout << setw(10) << "Nro.Reg" 
             << setw(15) << "ID Aerolinea" 
             << setw(15) << "ID Vuelo" 
             << setw(15) << "Matricula" << endl;
        cout << string(55, '-') << endl;
    }
};

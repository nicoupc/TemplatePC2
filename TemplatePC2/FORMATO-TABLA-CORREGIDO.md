# Formato de Tabla Corregido ✅

## Antes (INCORRECTO):
```
Reg: 1 | Aerolinea: 4523 | Vuelo: 45678 | Matricula: AB456
Reg: 2 | Aerolinea: 2341 | Vuelo: 78901 | Matricula: CD789
```

## Ahora (CORRECTO - Tipo Excel):
```
   Nro.Reg   ID Aerolinea       ID Vuelo      Matricula
-------------------------------------------------------
         1           4523          45678          AB456
         2           2341          78901          CD789
         3           5678          12345          XY789
         4           8901          67890          MN234
```

## Características:
- ✅ Encabezados alineados como columnas
- ✅ Valores alineados en columnas
- ✅ Línea separadora debajo del encabezado
- ✅ Formato tipo tabla Excel/spreadsheet
- ✅ Usa `setw()` para alinear columnas

## Dónde se aplica:
1. ✅ Al generar 10 vuelos (opción 1.2)
2. ✅ Al mostrar primeros vuelos (opción 1.1)
3. ✅ Recorrido INORDEN del árbol (opción 2)
4. ✅ Vuelos ordenados (opción 3)
5. ✅ Búsqueda en Hash Table (opción 4.2)
6. ✅ Contenido de Hash Table (opción 4.4)

## Código implementado:

```cpp
// En Vuelo.h
static void mostrarEncabezado() {
    cout << setw(10) << "Nro.Reg" 
         << setw(15) << "ID Aerolinea" 
         << setw(15) << "ID Vuelo" 
         << setw(15) << "Matricula" << endl;
    cout << string(55, '-') << endl;
}

void mostrar() {
    cout << setw(10) << nro_registro 
         << setw(15) << id_aerolinea 
         << setw(15) << id_vuelo 
         << setw(15) << matricula << endl;
}
```

¡Ahora sí cumple con el formato de tabla del enunciado! ✅

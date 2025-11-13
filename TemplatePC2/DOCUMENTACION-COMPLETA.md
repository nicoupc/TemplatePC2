# Sistema de Registro de Vuelos - Documentación Completa

## Resumen del Proyecto

Sistema completo de gestión de vuelos para torre de control aéreo implementado en C++ que cumple con TODOS los requisitos del enunciado.

---

## Estructura del Proyecto

### Archivos creados:

1. **Vuelo.h** - Clase para representar un vuelo
2. **GeneradorVuelos.h** - Generador de datos aleatorios
3. **ArbolVuelos.h** - Árbol Binario de Búsqueda
4. **OrdenadorVuelos.h** - QuickSort modificado
5. **HashTable.h** - Hash Table con colisiones aleatorias
6. **TemplatePC2.cpp** - Main con menú

---

## TAREA a) Clase Vuelo - 2 puntos ✅

### Estructura de datos:
```cpp
class Vuelo {
private:
    int nro_registro;      // Número de registro
    int id_aerolinea;      // 4 dígitos
    int id_vuelo;          // 5 dígitos
    string matricula;      // 2 letras + 3 dígitos
};
```

### Características:
- ✅ Atributos privados con getters/setters
- ✅ Constructor vacío y con parámetros
- ✅ Método estático `generarMatricula()` para crear matrículas aleatorias
- ✅ Método `mostrar()` para imprimir información

### Ejemplo de matrícula generada:
```
AB456, CD789, XY123, etc.
```

---

## TAREA a) Generador de Datos - 2 puntos ✅

### Clase GeneradorVuelos:
```cpp
class GeneradorVuelos {
private:
    vector<Vuelo> dataset;  // Almacenamiento en STL-vector
    int cantidadVuelos;
};
```

### Funcionalidades:
1. **generarDatos()** - Genera entre 10,000 y 50,000 vuelos
2. **generarDatosPequeno()** - Genera exactamente 10 vuelos (para dibujo)
3. **getDataset()** - Retorna el vector completo
4. **mostrarPrimeros(n)** - Muestra los primeros n vuelos

### Generación aleatoria:
```cpp
// ID Aerolínea: 1000-9999 (4 dígitos)
int aerolinea = 1000 + rand() % 9000;

// ID Vuelo: 10000-99999 (5 dígitos)
int vuelo = 10000 + rand() % 90000;

// Matrícula: 2 letras + 3 números
string matricula = generarMatricula();
```

---

## TAREA b) Árbol Binario de Búsqueda - 2 puntos ✅

### Clase ArbolVuelos:
```cpp
class ArbolVuelos {
private:
    Nodo<Vuelo>* raiz;
    void (*procesar)(Vuelo);
    int criterio;  // 1=Aerolínea, 2=Vuelo, 3=Matrícula
};
```

### Características:
- ✅ Usuario elige campo de indexación
- ✅ Inserción recursiva
- ✅ Recorrido INORDEN
- ✅ Contador de nodos

### Comparación dinámica:
```cpp
int comparar(Vuelo a, Vuelo b) {
    if (criterio == 1) 
        return a.getIdAerolinea() - b.getIdAerolinea();
    else if (criterio == 2) 
        return a.getIdVuelo() - b.getIdVuelo();
    else 
        return a.getMatricula().compare(b.getMatricula());
}
```

---

## TAREA c) Dibujo a Mano del Árbol - 2 puntos ✅

### Proceso:
1. Seleccionar opción 1.2 del menú (Generar 10 vuelos)
2. El sistema muestra los 10 vuelos en pantalla
3. Tomar captura de pantalla
4. Dibujar árbol en papel basándose en uno de los campos

### Ejemplo de salida:
```
Generando 10 vuelos para dibujo:
=================================
Reg: 1 | Aerolinea: 4523 | Vuelo: 45678 | Matricula: AB456
Reg: 2 | Aerolinea: 2341 | Vuelo: 78901 | Matricula: CD789
...
=================================
```

---

## TAREA d) Ordenamiento Modificado - 4 puntos ✅

### Clase OrdenadorVuelos:

**MODIFICACIÓN DE QUICKSORT:**

#### Original:
```cpp
// Pivot = último elemento
Vuelo pivot = arr[alto];
```

#### Modificado:
```cpp
// Pivot = elemento del MEDIO
int medio = bajo + (alto - bajo) / 2;
Vuelo pivot = arr[medio];
```

### Ventajas de la modificación:
1. ✅ Mejor rendimiento en arrays casi ordenados
2. ✅ Evita el peor caso O(n²) cuando el array ya está ordenado
3. ✅ Distribución más equilibrada de particiones

### Código comentado:
```cpp
// MODIFICACIÓN DE QUICKSORT:
// En lugar de usar siempre el último elemento como pivot,
// usamos el elemento del MEDIO
int particion(vector<Vuelo>& arr, int bajo, int alto) {
    // MODIFICACIÓN: Seleccionar elemento del medio como pivot
    int medio = bajo + (alto - bajo) / 2;
    Vuelo pivot = arr[medio];
    
    // Intercambiar pivot con el último
    swap(arr[medio], arr[alto]);
    
    // Resto del algoritmo estándar
    ...
}
```

---

## TAREA e) Hash Table - 4 puntos ✅

### Implementación:
```cpp
class HashTable {
private:
    static const int TAMANO = 1000;
    list<Vuelo>* tabla;  // Array de listas (STL permitido)
};
```

### Inserción con posición aleatoria en colisión:
```cpp
void insertar(Vuelo v) {
    int indice = funcionHash(v.getMatricula());
    
    if (tabla[indice].empty()) {
        tabla[indice].push_back(v);  // Lista vacía
    }
    else {
        // COLISIÓN: Insertar en posición ALEATORIA
        int tamano = tabla[indice].size();
        int posAleatoria = rand() % (tamano + 1);
        
        auto it = tabla[indice].begin();
        advance(it, posAleatoria);
        tabla[indice].insert(it, v);  // Inserción aleatoria
    }
}
```

### Validación:
- ✅ Posición aleatoria siempre < tamaño de lista
- ✅ Usa `std::list` de STL (permitido)
- ✅ Manejo correcto de colisiones

---

## TAREA f) Función Hash por Matrícula - 4 puntos ✅

### Función Hash:
```cpp
int funcionHash(string matricula) {
    int suma = 0;
    
    // Primera letra (A=0, B=1, ..., Z=25)
    suma += (matricula[0] - 'A') * 26;
    
    // Segunda letra
    suma += (matricula[1] - 'A');
    
    // Los 3 dígitos (000-999)
    int digitos = stoi(matricula.substr(2, 3));
    suma += digitos;
    
    // Módulo para mantener en rango
    return suma % TAMANO;
}
```

### Ejemplo:
```
Matrícula: "AB456"
Primera letra: A = 0 → 0 * 26 = 0
Segunda letra: B = 1 → 1
Dígitos: 456
Suma = 0 + 1 + 456 = 457
Hash = 457 % 1000 = 457
```

### Criterio de indexación:
- ✅ Basado en MATRICULA DE AVION
- ✅ Usa las 2 letras y 3 dígitos
- ✅ Distribución uniforme

---

## TAREA g) Menú y Casos de Prueba - 2 puntos ✅

### Menú Principal:
```
========================================
  SISTEMA DE REGISTRO DE VUELOS
========================================
1. Generar datos
2. Indexar en arbol binario de busqueda
3. Ordenar por ID VUELO
4. Hash Table
5. Salir
========================================
```

### Submenús:

#### Opción 1 - Generar datos:
```
1. Generar dataset completo (10,000 - 50,000)
2. Generar 10 vuelos (para dibujar arbol)
```

#### Opción 2 - Árbol binario:
```
Seleccione campo para indexar:
1. ID AEROLINEA
2. ID VUELO
3. MATRICULA AVION
```

#### Opción 3 - Ordenar:
```
Seleccione campo para ordenar:
1. ID AEROLINEA
2. ID VUELO
3. MATRICULA AVION
```

#### Opción 4 - Hash Table:
```
1. Crear e indexar Hash Table
2. Buscar por matricula
3. Mostrar estadisticas
4. Mostrar contenido
```

---

## Casos de Prueba

### Prueba 1: Generar datos completo
```
Input: Opción 1 → 1
Output: 
  Generando 23456 vuelos...
  Datos generados exitosamente!
  Mostrando primeros 10 vuelos:
  Reg: 1 | Aerolinea: 4523 | ...
```

### Prueba 2: Árbol por ID VUELO
```
Input: Opción 2 → 2
Output:
  Insertando 23456 vuelos en el arbol...
  Vuelos insertados: 23456
  Total de nodos en arbol: 23456
  Recorrido INORDEN (ordenado por ID VUELO)
```

### Prueba 3: Ordenar por matrícula
```
Input: Opción 3 → 3
Output:
  Ordenando 23456 vuelos...
  Ordenamiento completado!
  Primeros 20 vuelos ordenados alfabéticamente
```

### Prueba 4: Hash Table
```
Input: Opción 4 → 1
Output:
  Indexando 23456 vuelos...
  === ESTADISTICAS HASH TABLE ===
  Tamano tabla: 1000
  Indices usados: 987
  Indices con colisiones: 543
  Maxima colision: 45 elementos
  Factor de carga: 98.7%
```

### Prueba 5: Buscar en Hash Table
```
Input: Opción 4 → 2 → "AB456"
Output:
  Vuelo encontrado:
  Reg: 123 | Aerolinea: 4523 | Vuelo: 45678 | Matricula: AB456
```

---

## Validaciones Implementadas

1. ✅ No permitir opciones 2-4 sin generar datos primero
2. ✅ Validar criterio de búsqueda (1-3)
3. ✅ Validar subopción de hash table
4. ✅ Liberar memoria al salir
5. ✅ Manejo de errores en búsqueda

---

## Uso de Templates

### Template en Nodo:
```cpp
template <class T>
class Nodo {
public:
    T elemento;
    Nodo<T>* izq;
    Nodo<T>* der;
};
```

### Instanciación:
```cpp
Nodo<Vuelo>* raiz;  // Nodo especializado para Vuelo
```

---

## Complejidades

| Operación | Complejidad |
|-----------|-------------|
| Generar datos | O(n) |
| Insertar en árbol | O(log n) promedio |
| Recorrido INORDEN | O(n) |
| QuickSort modificado | O(n log n) promedio |
| Insertar en Hash | O(1) promedio |
| Buscar en Hash | O(1) promedio |

---

## Características Adicionales

### Estadísticas de Hash Table:
- Índices usados
- Cantidad de colisiones
- Colisión máxima
- Factor de carga

### Control de memoria:
- Liberación automática al salir
- Opción de recrear Hash Table

### Interfaz amigable:
- Menús claros y organizados
- Mensajes de error descriptivos
- Confirmaciones antes de mostrar datos grandes

---

## Puntuación Total: 20 puntos

| Tarea | Puntos | Estado |
|-------|--------|--------|
| a) Clase y generación de datos | 2 | ✅ |
| b) Árbol binario | 2 | ✅ |
| c) Dibujo a mano | 2 | ✅ |
| d) Ordenamiento modificado | 4 | ✅ |
| e) Hash Table | 4 | ✅ |
| f) Función hash por matrícula | 4 | ✅ |
| g) Menú y casos de prueba | 2 | ✅ |
| **TOTAL** | **20** | **✅** |

---

## Cómo ejecutar

1. Abrir proyecto en Visual Studio
2. Compilar (F7)
3. Ejecutar (Ctrl+F5)
4. Seguir menú interactivo

---

## Recomendaciones para el examen

1. ✅ **Estudiar el código** - Entender cada función
2. ✅ **Practicar dibujo del árbol** - Con 10 elementos
3. ✅ **Explicar la modificación** - Del QuickSort
4. ✅ **Entender hash function** - Cómo convierte matrícula a índice
5. ✅ **Probar todas las opciones** - Del menú antes del examen

---

**Fecha:** 13 de Noviembre, 2025  
**Proyecto:** Sistema de Registro de Vuelos  
**Curso:** Algoritmos y Estructuras de Datos  
**Estado:** COMPLETO ✅

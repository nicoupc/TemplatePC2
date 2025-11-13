# Resumen Rápido - Sistema de Vuelos

## ✅ TODO COMPLETO - 20/20 PUNTOS

### Archivos creados:
1. **Vuelo.h** - Clase con 4 campos (registro, aerolínea, vuelo, matrícula)
2. **GeneradorVuelos.h** - Genera 10k-50k vuelos aleatorios
3. **ArbolVuelos.h** - ABB con criterio dinámico
4. **OrdenadorVuelos.h** - QuickSort modificado (pivot = medio)
5. **HashTable.h** - Hash con inserción aleatoria
6. **TemplatePC2.cpp** - Main con menú completo

---

## Puntos clave para defender:

### 1. Modificación de QuickSort (4 pts):
```cpp
// ANTES: pivot = último elemento
Vuelo pivot = arr[alto];

// DESPUÉS: pivot = elemento del medio
int medio = bajo + (alto - bajo) / 2;
Vuelo pivot = arr[medio];
```
**Ventaja:** Mejor en arrays casi ordenados

### 2. Hash con inserción aleatoria (4 pts):
```cpp
// Colisión: insertar en posición ALEATORIA
int posAleatoria = rand() % (tamano + 1);
auto it = tabla[indice].begin();
advance(it, posAleatoria);
tabla[indice].insert(it, v);
```

### 3. Función Hash basada en matrícula (4 pts):
```cpp
// "AB456" → (A*26 + B) + 456 → índice
suma = (mat[0]-'A')*26 + (mat[1]-'A') + stoi(mat.substr(2));
return suma % TAMANO;
```

---

## Flujo de uso:

1. **Generar datos** → Opción 1
2. **Árbol** → Opción 2 (elegir campo)
3. **Ordenar** → Opción 3 (elegir campo)
4. **Hash Table** → Opción 4.1 (crear) → 4.2 (buscar)

---

## Para el dibujo del árbol:

1. Opción 1 → 2 (generar 10 vuelos)
2. Captura de pantalla
3. Dibujar en papel eligiendo un campo

---

## Código SIMPLE y FÁCIL de entender ✅

Todo siguiendo tu estilo de código básico para principiantes.

# Caso de Estudio: Sistema de Registro de Vuelos

## Descripción General

Una torre de control de tráfico aéreo necesita un programa para generar y administrar un dataset de los vuelos que ocurren en un aeropuerto. El programa debe ser capaz de manejar una cantidad considerable de registros y ofrecer funcionalidades específicas para la manipulación y consulta de los datos.

### Estructura del Registro de Datos

Cada registro de vuelo en el dataset debe contener la siguiente información:

| Campo               | Descripción                                              | Formato                                    |
| :------------------ | :------------------------------------------------------- | :----------------------------------------- |
| Nro. registro       | numero de registro                                       | Entero (ej: `1`,`2`,`3`,`etc`)             |
| **ID AEROLÍNEA**    | Número de identificación de 4 dígitos para la aerolínea. | Entero (ej: `4564`)                        |
| **ID VUELO**        | Número de identificación de 5 dígitos para el vuelo.     | Entero (ej: `45648`)                       |
| **MATRICULA AVIÓN** | Cadena de caracteres y números que identifica al avión.  | String (2 letras y 3 dígitos, ej: `AB456`) |

## Requisitos del Programa

1.  **Generación de Datos:** El programa debe generar un dataset con un número aleatorio de registros **N**, donde `10,000 <= N <= 50,000`.
2.  **Uso de Templates:** Es obligatorio el uso de `templates` en C++ para la implementación de las estructuras de datos.
3.  **Menú de Opciones:** El programa debe funcionar a través de un menú interactivo con las siguientes opciones:

    ```
    MENU
    1- Generar datos
    2- Indexar en árbol binario de búsqueda
    3- Ordenar por ID VUELO
    4- Hash Table
    5- Salir
    ```

## Tareas a Desarrollar y Ponderación

A continuación se detallan los puntos específicos que se deben implementar, junto con su puntuación en la calificación.

**a) (2 puntos) Clase para la generación y almacenamiento de datos:**
*   Crear una clase para generar los datos de los vuelos según la estructura definida.
*   Almacenar el dataset generado en un `STL-vector`.

**b) (2 puntos) Indexación en Árbol Binario de Búsqueda (ABB):**
*   Implementar una función que permita indexar los registros del dataset en un Árbol Binario de Búsqueda (ABB).
*   El usuario debe poder elegir el campo (`ID AEROLÍNEA`, `ID VUELO` o `MATRICULA AVIÓN`) por el cual se construirán los nodos del árbol.
*   Mostrar el `recorrido INORDEN` del árbol generado.

**c) (2 puntos) Dibujo a mano del Árbol Binario:**
*   Generar un conjunto pequeño de **10 elementos** de forma aleatoria.
*   Tomar una captura de pantalla de estos 10 elementos generados.
*   Basado en esa captura, dibujar a mano el Árbol Binario de Búsqueda resultante, eligiendo uno de los campos como criterio de inserción.

**d) (4 puntos) Algoritmo de Ordenamiento Propio (Modificación de Mergesort o Quicksort):**
*   Implementar un algoritmo de ordenamiento que sea una **modificación propia** de `Mergesort` o `Quicksort`.
*   El usuario debe poder elegir el campo por el cual se ordenarán los registros.
*   Comentar en el código la lógica utilizada en la modificación del algoritmo.
*   Mostrar los registros ordenados en pantalla.

**e) (4 puntos) Implementación de una Hash Table:**
*   Implementar una `Hash Table` que sea un arreglo de punteros a listas (encadenamiento separado).
*   Las colisiones deben manejarse agregando el nuevo elemento en una **posición aleatoria** dentro de la lista correspondiente a la colisión. Se debe validar que el índice aleatorio generado sea menor al tamaño actual de la lista.
*   Se permite el uso de funciones de la STL (Standard Template Library) para la implementación de las listas.

**f) (4 puntos) Indexación en la Hash Table por Matrícula de Avión:**
*   Indexar los registros del dataset en la `Hash Table` implementada.
*   El criterio para la función hash debe ser la **MATRICULA DE AVION**.

**g) (2 puntos) Implementación del Menú y Casos de Prueba:**
*   Implementar el menú principal de manera funcional.
*   Desarrollar casos de prueba para cada una de las opciones del menú.
*   Asegurar que el programa funcione sin errores y cumpla con todo lo solicitado en el enunciado.
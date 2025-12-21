# Resolución – Advent of Code 2025 · Día 9 (Movie Theater)

## 1. Elección del Problema

Se ha seleccionado el **Día 9 del Advent of Code 2025: Movie Theater**.  
La elección se basa en que representa un desafío de **geometría computacional** y **procesamiento de datos masivos**.  

El problema requiere encontrar el **rectángulo de mayor área** definido por dos puntos (baldosas rojas) en un plano infinito, lo que permite demostrar cómo optimizar una búsqueda que, a primera vista, podría resolverse mediante fuerza bruta.

---

## 2. Estructura de Datos y Técnica Empleada

Para resolver este problema se han empleado las siguientes herramientas:

### Estructura de Datos: Tabla Hash

Se utiliza una **tabla hash** para clasificar los puntos por su coordenada **X**.  
Cada entrada de la tabla identifica una columna específica y contiene un listado de todos los puntos **Y** que pertenecen a ella.

Gracias a este diseño, el algoritmo puede extraer instantáneamente todos los puntos de cualquier columna, permitiendo que el cálculo de áreas se realice de forma mucho más organizada y rápida. Esto permite:

- Organizar los puntos dispersos de forma indexada.
- Acceder a todas las baldosas de una columna específica en tiempo constante **O(1)**.
- Evitar comparaciones innecesarias entre puntos que comparten la misma coordenada **X** (ya que el área sería cero).

### Técnica: Agrupamiento Espacial y Doble Iteración

En lugar de comparar cada punto contra todos los demás en una lista plana, se itera sobre las **claves de la tabla hash**.  
Este enfoque reduce la carga computacional y organiza el flujo de datos de manera lógica y eficiente.

---

## 3. Descripción de la Resolución

El abordaje del problema se dividió en dos fases:

### 1. Construcción del Índice (Hash Map)

A medida que se leen los puntos, se insertan en el `std::unordered_map`.  
Si la coordenada **X** ya existe, se añade la coordenada **Y** a su lista correspondiente.  
En caso contrario, se crea una nueva entrada en la tabla hash.

### 2. Algoritmo de Maximización de Área

Se extraen las coordenadas **X** únicas de la tabla hash y se ejecuta una **doble iteración** para comparar pares de columnas distintas.  

Para cada par, se calculan las áreas resultantes combinando todas sus coordenadas **Y** mediante la fórmula:



## DÍA 4

### GRAFOS

* Hemos elegido este problema porque al leer el enunciado vimos que todo se basa en la **vecindad entre los rollos**, es decir, cuántos rollos `@` hay alrededor de otro rollo.
* Este tipo de relación encaja muy bien con grafos, ya que cada rollo puede interpretarse como un **vértice** y la adyacencia entre rollos como una **relación** entre ellos.
* Aunque el problema también se podría resolver recorriendo directamente la matriz, hemos decidido enfocarlo como un problema de grafos porque el concepto en el que se basa el problema es el **grado de un vértice** (número de vecinos).
* Hemos trabajado con un **grafo implícito**, ya que no se almacenan explícitamente las aristas, sino que se aprovecha la cuadrícula para calcular los grados.
* Durante la resolución se han reforzado conocimientos sobre grafos y el uso de estructuras dinámicas como `vector` y funciones como `assign()`.


### EXPLICACIÓN CÓDIGO
*Clases y Atributos:

```cpp
class GrafoDeRollosConGrados {};
```

Clase donde cada vértice corresponde a un rollo de papel y se almacena únicamente el grado de cada uno.

```cpp
vector<PosicionEnMapa> verticesRollo;
vector<int> gradoPorRollo;
```

Atributos de la clase `GrafoDeRollosConGrados`:

* **verticesRollo**: vector que almacena la posición (fila y columna) de cada rollo `@` encontrado en el mapa.
* **gradoPorRollo**: vector que guarda el número de rollos adyacentes (grado) de cada rollo.

Además, se utilizan dos arrays para representar las 8 posibles direcciones de adyacencia:

```cpp
const int DESP_FILA[8]    = {-1, -1, -1,  0, 0,  1, 1, 1};
const int DESP_COLUMNA[8] = {-1,  0,  1, -1, 1, -1, 0, 1};
```



### MÉTODOS

```cpp
bool leerMapaDesdeArchivo(const string &nombreArchivo, vector<vector<char>> &mapa)
```

Método que lee el archivo `input.txt` y guarda el mapa en una matriz de caracteres. Comprueba que el archivo exista y que el formato sea correcto.



```cpp
bool estaDentroDelMapa(const vector<vector<char>> &mapa, int fila, int columna)
```

Método auxiliar que comprueba si una posición está dentro de los límites del mapa. Es necesario para evitar accesos fuera de rango al comprobar vecinos.



```cpp
GrafoDeRollosConGrados(const vector<vector<char>> &mapa)
```

Constructor de la clase que:

* Recorre el mapa y guarda todas las posiciones donde hay un rollo `@`.
* Inicializa el vector de grados usando `assign()`.
* Para cada rollo, revisa sus 8 posiciones adyacentes y cuenta cuántas contienen otro rollo, calculando así su **grado**.



```cpp
int numeroDeVertices() const
```

Devuelve el número total de rollos encontrados en el mapa.



```cpp
int gradoDelVertice(int i) const
```

Devuelve el grado (número de vecinos adyacentes) del rollo `i`.



```cpp
int contarRollosAccesibles(const vector<vector<char>> &mapa)
```

Método que recorre todos los rollos y cuenta cuántos son accesibles, es decir, aquellos que tienen **menos de 4 rollos adyacentes**.

## Compilación y ejecución

### Compilar

*Los archivos deberán de estar en la misma carpeta, es decir input.txt y dia4.cpp deberán estar en mismo directorio

```bash
g++ -std=c++17 dia4.cpp -o dia4.exe```

### Ejecutar con input, tienen que estar .cpp e input en la misma carpta

```bash
>>   Push-Location $carpeta
>>   .\dia4.exe
>>   Pop-Location
>> }
```

El programa lee automáticamente `input.txt` y muestra por pantalla el número de rollos accesibles.


### ¿POR QUÉ NO USAMOS IDs?

* En este problema no se han utilizado IDs porque **no es necesario identificar rollos concretos**, sino únicamente contar cuántos vecinos adyacentes tiene cada uno.
* Cada rollo queda perfectamente identificado por su **posición en el mapa (fila, columna)**.
* Introducir IDs supondría añadir pasos extra y **complejidad innecesaria**, sin aportar ventajas reales al resultado.
* En este caso, usar IDs sería añadir código “por inercia”, ya que la estrategia del problema es clara y local: revisar las 8 posiciones adyacentes y contar.


### CONCLUSIÓN / REFLEXIÓN FINAL

Este ejercicio nos ha permitido ver que muchos problemas en cuadrícula pueden interpretarse como grafos. En este caso, al necesitar únicamente el grado de cada vértice, hemos optado por una solución más simple y eficiente, sin almacenar información innecesaria. La decisión de no usar IDs ni estructuras más complejas de las necesarias está acorde con lo que pide el enunciado y con una buena implementación de la técnica utilizada. 

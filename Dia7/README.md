Para la resolución del Día 7 (Laboratories) se ha utilizado la técnica de Árboles, ya que el comportamiento del rayo de taquiones imita perfectamente la estructura de datos de un Árbol Binario.

El problema se divide de la siguinete forma:

1. El Concepto del Árbol de Decisiones
En este problema, cada vez que un rayo golpea un divisor (^), el camino se divide. Podemos visualizarlo así:

La Raíz: Es el punto de entrada S.

Los Nodos: Cada ^ alcanzado es un nodo del árbol.

Las Ramas: Son los rayos de luz que viajan entre los divisores. Como cada divisor crea exactamente dos rayos (izquierda y derecha), el resultado es un Árbol Binario.

2. La Estrategia: Divide y Vencerás
Para construir este árbol, utilizamos una función recursiva llamada construirTrayectoria. La lógica se basa en tres pasos:

Exploración (Hacia abajo): El algoritmo recibe una coordenada de inicio y "baja" por esa misma columna hasta que encuentra un símbolo ^.

División (Divide): Al encontrar un ^, el problema original ("seguir un rayo") se detiene y se divide en dos problemas más pequeños:

Lanzar un rayo desde la posición (fila+1, columna-1).

Lanzar un rayo desde la posición (fila+1, columna+1).

Unión (Vencer): Cada una de estas ramas devuelve su propio "sub-árbol", que se conecta al nodo actual como hijo izquierdo o derecho.

3. El Rol de la Estructura Hash (std::set)
Aunque el problema se resuelve con árboles, hemos incluido un Set de coordenadas (Estructura Hash) por una razón crítica: la eficiencia.

Evitar bucles infinitos: Si el diseño del laboratorio permitiera que dos rayos se cruzaran y golpearan el mismo ^, el programa podría entrar en un bucle o contar dos veces lo mismo.

Control de visitas: Antes de crear un nuevo nodo en el árbol, consultamos el Set: "¿Ya hemos activado este divisor antes?". Si la respuesta es sí, esa rama del árbol se corta inmediatamente (return nullptr), ahorrando memoria y tiempo de procesamiento.

4. Flujo de Ejecución en el Código C++
Lectura: Cargamos el archivo en un vector<string> (una rejilla de texto).

Búsqueda Inicial: Localizamos la columna donde está la S en la fila 0.

Crecimiento: Llamamos a la función recursiva. El árbol comienza a "crecer" hacia abajo, ramificándose cada vez que toca un ^.

Conteo: Al final, simplemente contamos cuántos elementos únicos hay en nuestro Set de "visitados", lo que nos da el número total de splitters activados.

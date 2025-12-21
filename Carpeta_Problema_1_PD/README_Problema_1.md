# Eleccion_1

Descripción de las diferentes soluciones soluciones 

La caja fuerte tiene un dial numerado del 0 al 99, empezando en 50.
Cada línea instruye un movimiento:
Lx → movimiento hacia la izquierda (resta)
Rx → movimiento hacia la derecha (suma)

    Solución sin recursividad:

Como el dial es circular, usamos:
pos = (pos ± pasos) mod 100

Después de cada rotación comprobamos si el dial apunta al 0.
Si es que sí, incrementaremos el contador.
Terminada la lectura, imprimiremos la contraseña correcta.

    Solución con Recursividad:

Se cargan todas las líneas del fichero input.txt y se guardan en un vector de instrucciones.
Se define una función recursiva que recibe
el índice del movimiento actual,
la posición del dial,
y devuelve cuántas veces se llega a cero desde ese punto.
En cada llamada:
si ya no quedan movimientos, la función devuelve 0 (caso base).
Si quedan movimientos:
se calcula el número de pasos módulo 100.
Si la dirección es L, se resta el valor. Si la dirección es R, se suma el valor. Luego, se hace el módulo de 100 para simular el dial circular.
Se comprueba si la nueva posición es 0:
si es 0, se suma 1; si no, se suma 0.
La función se llama a sí misma (recursión) con:
el siguiente índice,
la nueva posición generada.
La suma acumulada se va devolviendo hacia atrás en la pila de llamadas.
Al terminar, la función principal imprime el total de veces que se obtuvo cero.
Resultado:
La recursión sustituye a un bucle. No guarda resultados, no reduce cálculos ni evita recomputaciones: solo camina hacia adelante.



    Solución con Programacion Dinámica y Memoizacion:

Igual que antes, se leen todas las instrucciones y se guardan.

Definimos una función recursiva con un parámetro extra: un mapa llamado memo. Este mapa memo nos ayudará a guardar los resultados de los cálculos que ya hemos hecho. De esta forma, podremos evitar repetir los mismos cálculos varias veces. El mapa memo almacenará los subresultados que obtenemos a medida que avanzamos en la función recursiva.

Cada estado del problema se expresa como:
(índice del movimiento, posición actual)
Antes de calcular nada:
se genera una clave única para ese estado
se consulta si está guardada en memo
si ya existe, se devuelve inmediatamente.
Si no está memorizado:
se calcula la nueva posición usando módulo 100.
se obtiene 1 si cae en 0 o 0 si no.
Se llama recursivamente a la función con el índice siguiente y la nueva posición.
Se suma el resultado y se guarda en memo para ese estado.
Cuando la función se encuentre de nuevo con ese estado, utilizará el valor que se guardó.
Al final, lo que importa es la suma de todos los estados evaluados una sola vez.
El main solo imprime el total.

Alternativas consideradas:

Valoramos al inicio:
Hacer la simulación con una lista circular → descartada por ser innecesaria.
Guardar todas las posiciones recorridas → innecesario y más costoso.


Lo más interesante de este problema:

Si buscamos la opción mas sencilla (sin técnicas algorítmicas complejas):
Me llamó la atención lo bien que encajaba el uso del operador módulo 100, visto en programación e IIS para manejar dominios circulares. En lugar de complicarnos con condicionales para "darle la vuelta" al dial, con (pos + steps) % 100 resolvíamos todo de forma limpia y segura.

Si buscamos una programación de gestión mas madura:
Al final, en nuestra carrera de Informática Industrial y Robótica se busca que controlemos y trazabilicemos procesos y bases de datos. Y es gracias a estas nuevas técnicas que poco a poco vamos convirtiéndonos en ese perfil que se busca de la carrera.

También fue útil repasar la gestión de ficheros básica de Programación: leer línea a línea con ifstream, procesar el contenido y cerrar correctamente. Algo sencillo pero fundamental.

Al repasar, caímos en la cuenta: solo necesitamos una variable para la posición actual y un contador. No hay que guardar nada más. Fue un buen recordatorio de que, antes de codificar, hay que entender exactamente qué se pide y qué información realmente necesitamos retener.

Valoración personal:
Un primer día perfecto para poco a poco ir mejorando. Nos permitió:
Validar la estructura del repositorio y el flujo de trabajo en equipo. 
Aplicar conceptos básicos pero importantes: aritmética modular (módulo 100) para dominios circulares.
Reafirmar la lectura de ficheros como paso inicial en casi todos los problemas.
Entrenar la técnica de programacion dinamica con memoizacion (la cual hemos pulido mucho gracias a este advent of code)

# Propuesta de alcance del 8-puzzle

Borrador para revisar con el profesor. Las reglas de dificultad y puntuación quedan por confirmar.

## Reglas comunes

- El tablero tiene 3 filas y 3 columnas, con fichas del 1 al 8 y un espacio libre.
- Una ficha se desliza al espacio libre si comparte un lado con él. Cada deslizamiento cuesta un movimiento.
- Para capturar un tablero, el espacio libre se introduce como `0`. El programa valida que los números del `0` al `8` aparezcan una sola vez.

## Modos de juego

| Modo | Operación prevista |
| --- | --- |
| Manual | El jugador desliza fichas con clic hasta alcanzar `1 2 3 / 4 5 6 / 7 8 0`. Puede generar una nueva partida aleatoria y pedir una sugerencia que indique qué ficha mover. |
| Inteligente | El usuario puede generar el inicio aleatoriamente o capturarlo, e introduce el tablero meta. El programa muestra la secuencia de movimientos con un botón **Siguiente**. Si la meta es inalcanzable, muestra un aviso. |

## Niveles propuestos

Los niveles se aplican a los tableros aleatorios. En el modo inteligente se genera el tablero a partir de la meta elegida.

| Nivel | Generación propuesta | Puntos por completar en modo manual |
| --- | --- | ---: |
| Básico | Se parte de la meta y se hacen 8 movimientos legales. Se vuelve a mezclar si el tablero termina en la meta. | 10 |
| Avanzado | Se parte de la meta y se hacen 18 movimientos legales. Se repite la mezcla hasta obtener una distancia Manhattan de al menos 10. | 20 |

La distancia Manhattan se calcula sumando, para cada ficha numerada, sus distancias horizontal y vertical a la meta. Sirve como cota inferior para diferenciar el nivel avanzado.

## Pistas, solución y registro

- La pista usa A* con Manhattan y un límite de profundidad. Si no llega a la meta dentro del límite, sugiere el primer movimiento del camino al estado encontrado con menor distancia Manhattan.
- El modo inteligente comprueba primero si el inicio y la meta son compatibles. Para una pareja resoluble, A* reconstruye la ruta completa a partir de los nodos padre.
- Cada partida manual completada registra el alias, los puntos y la fecha en un archivo local. El reporte suma los puntos por alias y ordena los totales de mayor a menor.
- Se contemplan efectos al mover una ficha y al completar la partida.

# Alcance y reglas del 8-puzzle

## Tablero

La cuadrícula tiene tres filas y tres columnas, con fichas del 1 al 8 y un hueco. Cada movimiento desplaza una sola ficha al hueco. La ficha debe compartir un lado con él. Para capturar una configuración se escribe del 0 al 8 por filas, una vez cada dígito. El 0 representa el hueco.

## Modos

| Modo | Operación |
| --- | --- |
| Manual | El jugador hace clic en las fichas hasta alcanzar `1 2 3 / 4 5 6 / 7 8 0`. Puede generar una partida nueva o pedir una pista. La pista resalta la ficha sugerida y espera la decisión del jugador. Solo los movimientos válidos aumentan el contador. |
| Inteligente | El usuario define la meta y elige un inicio aleatorio o capturado. Si existe solución, puede recorrer la ruta con **Siguiente** y **Anterior**. Si el inicio ya coincide con la meta, la solución tiene cero movimientos. Si la meta es inalcanzable, el juego avisa y deja corregir las capturas. |

## Niveles

| Nivel | Generación de tableros aleatorios | Puntos por completar el modo manual |
| --- | --- | ---: |
| Básico | Ocho desplazamientos legales desde la meta. Se repite la mezcla si regresa a la configuración resuelta. | 10 |
| Avanzado | Dieciocho desplazamientos legales desde la meta. Se repite si la suma de distancias Manhattan es menor que diez. | 20 |

Ambos niveles evitan deshacer de inmediato la última jugada de la mezcla. La mezcla básica siempre tiene una solución de hasta ocho movimientos. La avanzada requiere al menos diez. En el modo inteligente el nivel se aplica al inicio aleatorio, tomando como referencia la meta que se capturó.

Como referencias, [Fifteen de Simon Tatham](https://www.chiark.greenend.org.uk/~sgtatham/puzzles/doc/fifteen.html) permite cambiar el ancho y el alto, y [Taquin de GNOME](https://mail.gnome.org/archives/commits-list/2019-December/msg04134.html) distingue tamaños de 3 × 3, 4 × 4 y 5 × 5. Este proyecto conserva el tablero de 3 × 3 en ambos niveles y ajusta la dificultad mediante la mezcla.

## Búsqueda, puntuaciones y sonidos

- La pista usa A* con distancia Manhattan y una profundidad máxima de diez jugadas. Si encuentra la meta, recomienda el primer paso de la ruta. En otro caso, toma el primer paso hacia el estado explorado con menor distancia Manhattan y usa la longitud de la ruta para desempatar.
- La solución completa comprueba primero la paridad de inversiones. Cuando el inicio y la meta son compatibles, A* explora hasta encontrar la ruta mínima y la reconstruye siguiendo los nodos padre.
- Al completar una partida manual, el jugador puede guardar los puntos con su alias. Cada registro conserva el alias, los puntos y la fecha local. El reporte suma las partidas del mismo alias y ordena los totales de mayor a menor. En caso de empate, ordena por alias.
- Hay efectos breves para movimientos válidos y al completar una partida. El sonido se puede desactivar desde la ventana.

La autorización del alcance corresponde al profesor. Las reglas de esta versión siguen la propuesta del proyecto.

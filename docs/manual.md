# Manual de usuario

## Inicio

En Windows puedes abrir `8puzzle.exe` desde la carpeta del proyecto. Para compilarlo desde el código, sigue los [requisitos e instrucciones de instalación](../README.md#compilar-y-ejecutar-en-windows).

En el menú principal elige **Básico** o **Avanzado**. Después selecciona **Jugar en modo manual**, **Resolver en modo inteligente** o **Ver puntuaciones**. El botón de sonido permite silenciar los efectos.

## Imagen de fondo

Guarda una imagen PNG con el nombre `fondo.png` junto a `8puzzle.exe` y vuelve a abrir el juego. La imagen se oscurece para que los controles se puedan leer. Usa una imagen de 800 × 650 píxeles si quieres que se vea completa. Las imágenes con otras proporciones se recortan desde el centro.

## Jugar en modo manual

1. Haz clic en una ficha que esté inmediatamente arriba, abajo o a un lado del hueco. Cada movimiento válido aumenta el contador.
2. Usa **Pedir pista** si quieres saber qué ficha mover. La ficha sugerida se resalta.
3. Ordena las fichas del 1 al 8 con el hueco abajo a la derecha. La meta aparece junto al contador.
4. Cuando termines, escribe un alias y pulsa **Guardar puntos**. El nivel básico otorga 10 puntos y el avanzado, 20.

**Nuevo juego** genera otra partida del nivel en curso. Para cambiar de nivel, regresa al menú.

## Resolver en modo inteligente

1. Elige **Inicio aleatorio** para generar un tablero del nivel seleccionado o **Capturar inicio** para escribir el tuyo.
2. Escribe la meta por filas, de izquierda a derecha. Usa cada dígito del 0 al 8 una sola vez, con el 0 en la posición del hueco. Por ejemplo, `123456780` es la meta clásica. Usa Supr o Ctrl+A para limpiar un campo.
3. Pulsa **Buscar solución**. Si se indica que la meta es inalcanzable, modifica el inicio o la meta. Si ambos tableros son iguales, verás una solución de cero pasos.
4. Usa **Siguiente** y **Anterior** para recorrer la solución. **Cambiar tableros** vuelve a los campos y conserva lo que escribiste.

## Puntuaciones y teclado

- **Ver puntuaciones** muestra el total por alias, de mayor a menor. Escribe el alias de la misma manera en cada partida. El juego distingue mayúsculas y minúsculas. Se aceptan hasta 20 letras del alfabeto latino admitidas por el campo, números, espacios, guiones o guiones bajos.
- El historial `puntuaciones.tsv` queda en la carpeta desde la que se ejecutó el programa. Para conservar las partidas, conserva ese archivo.
- Usa Tab y Mayús+Tab para recorrer los controles. Enter o Espacio activan botones y fichas. En un campo de captura, Enter busca la solución. En el campo de alias, Enter guarda la puntuación. Esc vuelve al menú o cierra el juego desde el menú.

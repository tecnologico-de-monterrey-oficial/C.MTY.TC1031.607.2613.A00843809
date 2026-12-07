# Act 3.2 — Hash Tables

Juan Ángel Narváez Torres - A00843809

## Archivos

| Archivo | Qué tiene |

| `Hash.h` | `h(k) = número mod m` y mi función polinomial |
| `Casilla.h` | `struct Casilla<T>` con el dato y su estado (VACIA / OCUPADA / BORRADA) |
| `TablaEncadenamiento.h` | `TablaEncadenamiento<T>`: arreglo de `std::list` |
| `TablaSondeo.h` | `TablaSondeo<T>`: arreglo de `Casilla<T>` con sondeo lineal |
| `main.cpp` | Corre el escenario de la Parte 3 y la comparación de la Parte 4 |
| `Students.csv` | Las matrículas del grupo (una por línea) |
| `encadenamiento.out`, `sondeo.out` | Resultado de cada paso del escenario |
| `comparacion.out` | Tabla de comparación de la Parte 4 |

No se usa `std::unordered_map` ni `std::unordered_set`.

Las dos clases son templates y reciben la función hash en el constructor
(`TablaSondeo<string> son(31, hashModulo);`). Tienen los mismos métodos:

| Método | Qué hace |

| `insert(dato)` | Alta. Regresa la casilla donde quedó; lanza `invalid_argument` si ya existe (o si la tabla de sondeo está llena) |
| `remove(dato)` | Baja (encadenamiento quita el nodo; sondeo deja lápida). Lanza `invalid_argument` si no existe |
| `search(dato, costo)` | Regresa si lo encontró y deja en `costo` las comparaciones / sondeos |
| `findPosition(dato)` | Casilla donde está, o -1 |
| `rehash(nuevoM)` | Reconstruye la tabla con tamaño `nuevoM` |
| `print()`, `stats()` | Imprimen la tabla y sus estadísticas (en `cout` o en el `ostream` que les pases) |

## Compilar y ejecutar

```bash
g++ -std=c++17 -Wall -Wextra -o hash main.cpp
./hash                 # lee Students.csv de la misma carpeta
./hash otro.csv        # o el archivo que le pases
```

Compila sin warnings. Al correrlo imprime todo en pantalla y además genera
`encadenamiento.out`, `sondeo.out` y `comparacion.out`.

## Nota sobre los datos: 28 matrículas y m = 31

Las instrucciones dicen 22 matrículas y m = 23, pero el `Students.csv` del grupo trae
**28 matrículas**. Con sondeo lineal no caben 28 en 23
casillas (α = 1.22 > 1), así que el escenario corre con **m = 31**
(α = 28/31 = 0.903). Está en la constante `M_ESCENARIO` de `main.cpp`.

Otro detalle: A00846007 ya viene en el CSV (línea 10), así que en el paso 4
el alta tiene que ser **rechazada por repetida**. Eso es justo lo que prueba
la regla 2.2.

## Cómo cuento las cosas

- **Comparación (encadenamiento):** cada matrícula de la lista que comparo con la que busco. Lista vacía = 0.
- **Sondeo (sondeo lineal):** cada casilla que visito, incluyendo la VACIA donde me detengo.
- **Colisión:** una inserción que no pudo quedarse sola en su casilla h(k). En encadenamiento: la lista ya tenía algo. En sondeo: tuvo que irse a otra casilla.
- **Bloque más largo (sondeo):** casillas seguidas que no están vacías (OCUPADA o BORRADA, porque las dos hacen que la búsqueda siga), contando la vuelta de m-1 a 0.
- **Promedio con éxito:** busco cada matrícula guardada y promedio.
- **Promedio sin éxito:** para cada casilla i, lo que cuesta una búsqueda fallida que cae ahí (encadenamiento: el largo de la lista; sondeo: casillas hasta la primera VACIA). Promedio entre las m casillas.
- **Rehash:** recorre la tabla vieja de la casilla 0 a la m-1 y reinserta; las lápidas no se copian y el contador de colisiones empieza en 0.

## Predicciones (escritas ANTES de ejecutar)

Las hice calculando a mano `número mod 31` de cada matrícula y siguiendo el
orden del CSV.

**Paso 1.**
- Encadenamiento: hay 17 valores de h distintos, entonces 31 − 17 = **14 casillas vacías** y 28 − 17 = **11 colisiones**. La casilla 5 recibe 4 matrículas (A01287373, A01572201, A00845716, A01724225), así que la **lista más larga es 4**.
- Sondeo: solo quedan vacías las casillas **0, 3 y 30**. De la 4 a la 29 todo está ocupado: un **bloque de 26**. Hay **13 colisiones** (13 matrículas no quedan en su casilla).
- A01287161 tiene h = 10 y queda en la casilla 10, en medio del bloque.

**Paso 3.**
- Encadenamiento: A01287161 estaba sola en la lista 10; después de la baja la lista queda vacía → **0 comparaciones**, no la encuentra.
- Sondeo con lápidas: empieza en la 10 (BORRADA), sigue por 11…29 y se detiene en la 30 (VACIA) → **21 sondeos**, no la encuentra.
- Sondeo sin lápidas: la 10 queda VACIA, se detiene luego luego → 1 sondeo.
- **¿Cuántas fallan sin lápidas? Predigo 2:** A01724225 (h = 5, quedó en la 11) y A01287002 (h = 6, quedó en la 14). Las dos pasaron por la casilla 10 para llegar a su lugar. A00843645 (h = 11, en la 19) no falla porque su camino empieza después de la 10.

**Paso 4.** A00846007 ya está (casilla 17 en encadenamiento, casilla 18 en sondeo) → **rechazada en las dos**. En sondeo la encuentra en 2 sondeos (17, 18), antes de pasar por la lápida de la 10.

## Resultados

Todas las predicciones se cumplieron. Lo completo está en los `.out`.

| Paso | Encadenamiento | Sondeo lineal |

| 1. Carga (n = 28, m = 31) | 14 vacías, 11 colisiones, lista más larga 4 | 3 vacías, 13 colisiones, bloque más largo 26 |
| 2. Baja A01287161 | se quita el nodo; lista 10 queda vacía | casilla 10 = BORRADA |
| 3. Buscar A01287161 | no está, 0 comparaciones | con lápidas: no está, **21 sondeos**; sin lápidas: 1 sondeo |
| 3. Inscritos que fallan sin lápidas | — | **2 de 27** (A01724225, A01287002) |
| 4. Alta A00846007 | rechazada (ya existe) | rechazada (ya existe, 2 sondeos) |

Estadísticas:

| Momento | Tabla | n | m | α | Vacías | Colisiones | Lista / bloque más largo | Prom. con éxito | Prom. sin éxito |

| Después del paso 1 | Encadenamiento | 28 | 31 | 0.903 | 14 | 11 | 4 | 1.536 | 0.903 |
| Después del paso 1 | Sondeo | 28 | 31 | 0.903 | 3 | 13 | 26 | 2.821 | 12.419 |
| Después de los pasos 2 y 4 | Encadenamiento | 27 | 31 | 0.871 | 15 | 11 | 4 | 1.556 | 0.871 |
| Después de los pasos 2 y 4 | Sondeo | 27 | 31 | 0.871 | 3 (+1 borrada) | 13 | 26 | 2.889 | 12.419 |

Ojo con el sondeo: después de la baja el promedio sin éxito **no baja** (sigue
en 12.419) aunque haya un alumno menos, porque la lápida sigue contando como
"no vacía". Las colisiones son históricas y por eso no cambian con la baja.

## Parte 4. Mi función hash: polinomial

**Idea.** `h(k)` usa el número completo, pero como las matrículas del grupo se
parecen mucho entre sí (casi todas empiezan con A008 o A012), pensé en una
función que use cada carácter y su posición, como se hace con los strings:

```
h = 0
para cada carácter c de "A01287044":
    h = (h * 31 + código ASCII de c) mod m
```

Así, si cambia cualquier dígito, en cualquier posición, cambia el resultado.
Aplico `mod m` en cada paso para que el número no se desborde.

**Predicción antes de llenar las filas de la polinomial (m = 31):** pensé que
le iría igual o mejor que a `h(k)`, porque mezcla todos los dígitos.

**Tabla de comparación** (sin bajas, n = 28; las filas de m = 37 salen de
llamar `rehash(37)` sobre las tablas de m = 31):

| Función | m | Tabla | α | Vacías | Colisiones | Lista/bloque más largo | Prom. con éxito | Prom. sin éxito |

| h(k) mod m | 31 | Encadenamiento | 0.903 | 14 | 11 | 4 | 1.536 | 0.903 |
| h(k) mod m | 31 | Sondeo | 0.903 | 3 | 13 | 26 | 2.821 | 12.419 |
| h(k) mod m | 37 | Encadenamiento | 0.757 | 13 | 4 | 2 | 1.143 | 0.757 |
| h(k) mod m | 37 | Sondeo | 0.757 | 9 | 6 | 11 | 1.464 | 4.378 |
| polinomial | 31 | Encadenamiento | 0.903 | **21** | **18** | **7** | 2.536 | 0.903 |
| polinomial | 31 | Sondeo | 0.903 | 3 | **23** | **28** | **10.679** | 14.097 |
| polinomial | 37 | Encadenamiento | 0.757 | 15 | 6 | 2 | 1.214 | 0.757 |
| polinomial | 37 | Sondeo | 0.757 | 9 | 6 | 11 | 1.321 | 4.135 |

**Sí me sorprendió: con m = 31 la polinomial es la peor de todas.** Solo usa
10 de las 31 casillas (de la 17 a la 26). En sondeo, buscar a un alumno cuesta
en promedio 10.7 sondeos contra 2.8 de `h(k)`.

**Por qué pasa:** la base es 31 y m también es 31. Como `31 mod 31 = 0`, en
cada paso `h * 31` se vuelve 0 y todo lo anterior se borra. Solo sobrevive el
**último carácter**:

```
h = (... * 31 + c8) mod 31 = c8 mod 31
```

El último carácter siempre es un dígito, así que solo
hay 10 resultados posibles: '0'→17, '1'→18, …, '9'→26. Para que una función
polinomial funcione, **la base y m no pueden compartir factores** (si m es
primo, la base no puede ser múltiplo de m).

**Con m = 37** la polinomial ya funciona bien: en sondeo le
gana un poco a `h(k)` en búsqueda con éxito y sin éxito, con las mismas colisiones. En encadenamiento `h(k)` queda
ligeramente mejor. Con estos datos, `h(k)` con m primo ya
reparte bastante bien, así que la mejora de la polinomial es pequeña. La
lección más grande fue escoger bien m respecto a la base.

## Preguntas

**1. ¿Por qué sin lápidas fallan búsquedas de alumnos que sí están inscritos? ¿Por qué en encadenamiento no pasa?**

En sondeo lineal la búsqueda tiene una regla: si llego a una casilla VACIA, ya
no está, porque al insertarla se habría quedado ahí. Esa regla solo sirve si
el camino que siguió la matrícula al insertarse sigue completo. A01724225 tiene
h = 5 pero quedó en la 11: al insertarla pasó por 5, 6, 7, 8, 9 y 10 (todas
ocupadas). Si la baja de A01287161 deja la 10 VACIA, el camino se rompe: la
búsqueda de A01724225 llega a la 10, ve VACIA y se rinde, aunque el alumno esté
una casilla más adelante. Lo mismo pasa con A01287002 (h = 6, en la 14). Por
eso fallan 2. La lápida dice "aquí hubo alguien, sigue buscando".

En encadenamiento cada matrícula vive en la lista de **su propia** casilla h(k)
y nunca se va a otra. Quitar un nodo de la lista 10 no afecta a nadie que viva
en la lista 5 o 6, y dentro de una lista ligada quitar un nodo vuelve a unir el
anterior con el siguiente. No hay camino que se pueda romper.

**2. En el paso 3, buscar A01287161 (que se dio de baja) cuesta muchos sondeos. ¿Por qué? ¿Qué pasaría si la tabla estuviera más llena?**

Una búsqueda que falla solo se detiene en una VACIA. A01287161 empieza en la
10, que está en medio del bloque de la 4 a la 29, así que tiene que recorrer
10, 11, …, 29 hasta encontrar la 30 vacía: 21 sondeos. La lápida de la 10 no
ayuda porque no detiene la búsqueda. Con α = 0.9 solo quedan 3 casillas vacías,
entonces casi cualquier búsqueda fallida recorre un bloque enorme (por eso el
promedio sin éxito es 12.4).

Si la tabla estuviera más llena, los bloques se juntarían en uno solo y cada
vez quedarían menos VACIAS. Con una sola VACIA, una búsqueda fallida puede
costar casi m sondeos; con ninguna, la tabla tiene que dar la vuelta completa
(m sondeos) para decir "no está". Las lápidas empeoran esto con el tiempo,
porque una baja no regresa casillas VACIAS. La forma de limpiar las lápidas es
hacer rehash.

**3. ¿Qué habría pasado en el paso 4 con A00846007 si insertar usara la primera lápida sin seguir buscando hasta una VACIA?**

Con mis datos, **en este caso no habría pasado nada**: A00846007 tiene h = 17 y
está en la 18, y su recorrido la encuentra antes de llegar a cualquier
lápida. El programa lo simula en el paso 4 de
`sondeo.out`.

Pero fue suerte por dónde quedó la lápida. El mismo programa muestra que con
otros alumnos sí se rompe: si diéramos de alta a **A01724225** o a **A01287002**, el insertar "ingenuo" llegaría
a la lápida de la 10, la usaría y guardaría la matrícula **otra vez**. Quedaría
repetida: una copia en la 10 y otra más adelante. Luego, si se diera de baja,
solo se borraría la primera copia y el alumno seguiría apareciendo como
inscrito. Por eso la regla 2.2: puedes reutilizar la primera lápida, pero antes
tienes que seguir hasta una VACIA para confirmar que no está repetida.

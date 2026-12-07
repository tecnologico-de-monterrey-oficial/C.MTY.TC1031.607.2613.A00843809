# Evidencia 4: Actividad Integral de Estructuras de Datos de Red y de Conjuntos

Juan Ángel Narváez Torres - A00843809
## Archivos

| Archivo | Qué tiene |

| `main.cpp` | Programa principal: Parte A, Opción 2, Opción 3 y experimento B.3 |
| `tests.cpp` | 57 pruebas con casos de borde |
| `Lector.h` | Lectura y validación del CSV |
| `TablaHash.h` | Mi tabla hash con sondeo lineal (nombre de ciudad → id del vértice) |
| `Grafo.h` | Grafo dirigido y ponderado con lista de adyacencias; BFS, DFS y Dijkstra con y sin heap |
| `MinHeap.h`, `Heap.h`, `HeapSort.h` | Mis archivos de clase, sin cambios. MinHeap se usa en Dijkstra y Heap Sort para ordenar |
| `EuropeCities2026.csv` | Datos |
| `PREDICCIONES.md` | Predicciones escritas antes de compilar |
| `salida.txt` | Salida completa de `./evidencia4` |
| `EXPLICACION.md` | Explicación paso a paso de cada algoritmo |

## Compilar y ejecutar

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o evidencia4 main.cpp
./evidencia4                                   # EuropeCities2026.csv, Madrid -> Berlin
./evidencia4 EuropeCities2026.csv Paris Rome   # otro origen y destino

g++ -std=c++17 -Wall -Wextra -o tests tests.cpp
./tests
```

Compila sin warnings con `-Wall -Wextra`, y también con `-Wpedantic`. No uso `std::sort`,
`std::unordered_map` ni `std::priority_queue`. El único contenedor de la STL que uso en los
algoritmos es `std::queue`, para BFS, igual que en el `Graph.h` de clase.

## Diferencias entre la consigna y el CSV (y qué decidí)

La consigna describe un archivo de **22 ciudades** con País, Población, Superficie, Altitud,
Temperatura, Código, Latitud y Longitud. El `EuropeCities2026.csv` que nos dieron es otra cosa:
una **lista de conexiones** (`City A, City B, Time by train, Distance by train, Time by car,
Distance by car`) con **81 ciudades válidas** (88 si cuento las que solo aparecen en filas malas).
Como los datos reales mandan, adapté así:

| Consigna | Lo que hice con el CSV real |

| Validar campos vacíos, población/superficie > 0, lat/long en rango | Validar: 6 campos, ninguno vacío, origen ≠ destino, tiempos en formato `H:MM` con minutos ≤ 59 y > 0, distancias numéricas y > 0 |
| Código de ciudad único; si hay duplicados se queda el primero | La pareja (origen, destino) debe ser única; si se repite se queda la primera y las demás se reportan como error |
| Llave hash = código de ciudad | Llave hash = **nombre** de la ciudad (no hay código) |
| m = 31 | Empieza en m = 31, pero 81 ciudades no caben con sondeo lineal en 31 casillas. Cuando alfa pasaría de 0.5, crece al primo siguiente a 2m: 31 → 67 → 137 → **277** |
| h(k) = suma ASCII del código mod m | h(k) = suma ASCII (bytes UTF-8) del **nombre** mod m |
| Tren y avión; pesos tiempo y costo | **Tren y auto**; pesos **tiempo (min) y distancia (km)**. No hay costo ni avión en el CSV |

Las ciudades que solo salen en filas inválidas (Geneva, Graz, Vigo, Dubrovnik, Reykjavik,
Akureyri, Höfn) no entran al grafo. Por ejemplo, Split↔Dubrovnik solo trae datos de auto y la
regla dice que no se aceptan filas con campos vacíos. Pasa algo parecido con Turku: la fila
`Turku,,…` es inválida, pero Turku sí entra porque aparece en otras filas válidas.

## Parte A: lectura, validación y tabla hash

**Resultado de la lectura:**

- Filas leídas: **237**
- Válidas: **224**
- Inválidas: **13**

| Línea | Razón | Fila |

| 44 | origen y destino son la misma ciudad | `Bern,Bern,0:00,0,0:00,0` |
| 55 | tiempo de tren inválido (1:75) | `Lyon,Geneva,1:75,…` |
| 68 | tiene 4 campos (se esperan 6) | `Graz,Vienna,2:35,210` |
| 103 | campo vacío (columna 2) | `Turku,,2:10,…` |
| 118 | distancia debe ser mayor a 0 | `Porto,Vigo,2:20,-170,…` |
| 191 | conexión duplicada (se conserva la primera) | `Riga,Tallinn,…` |
| 208, 209 | campo vacío (sin datos de tren) | Split↔Dubrovnik |
| 234–238 | campo vacío (sin datos de tren) | Las 5 filas de Islandia |

**Tabla hash final:** n = 81, m = 277, $\alpha = 0.292$, 3 rehashes, 16 colisiones, bloque más largo de
6 y **1.272 sondeos en promedio** por búsqueda exitosa.

La búsqueda regresa la ciudad y los sondeos:
```
buscar("Madrid")    -> encontrada, id = 7,  h = 39, sondeos = 1
buscar("Berlin")    -> encontrada, id = 18, h = 50, sondeos = 1
buscar("Höfn")      -> NO encontrada, sondeos = 3
buscar("Monterrey") -> NO encontrada, sondeos = 1
```

La tabla también sirve dentro del grafo: traduce "Madrid" → 7 en $O(1)$ promedio. El `Graph.h` de
clase hacía esa búsqueda recorriendo todo el vector de vértices, en $O(V)$.

## Parte B: el grafo

Es dirigido y ponderado, con lista de adyacencias: **81 vértices y 224 arcos**. Cada arco guarda
4 pesos: minutos en tren, km en tren, minutos en auto y km en auto. Es dirigido porque las filas
de ida y de vuelta no siempre son iguales (Ankara→Istanbul en auto tarda 4:30 y de regreso 4:51).
Los vecinos de cada ciudad quedan en el orden en que aparecen en el CSV, y ese orden decide los
recorridos.

## Opción 2: BFS y DFS desde Madrid

**Predicción antes de ejecutar** (en `PREDICCIONES.md`):
- BFS nivel 1: Barcelona, Valencia, Málaga, Sevilla, Santiago de Compostela, Santander, Pamplona, Bordeaux
- Nivel 2: Montpellier, Faro, Lyon, Paris
- Nivel 3: Marseille, Lisboa, Bern, Frankfurt, Rennes, Brussels, London
- DFS: Madrid, Barcelona, Montpellier, Marseille, Lyon, Bern, Milan, Bologna, Florence, Rome,
  Napoles, Catania, Venice, Vienna, Budapest, Krakow, Warsaw, Poznan, Berlin, Amsterdam,
  Brussels, Frankfurt, Cologne, Hamburg, Copenhagen, Stockholm, …
- Los dos llegan a las 81 ciudades.

**Resultado:** coincidió en todo lo que predije. El BFS completo tiene 13 niveles (0 a 12) y la
última ciudad es Bari, que solo se conecta con Patras. El DFS completo está en `salida.txt`.

```
nivel 0: Madrid
nivel 1: Barcelona, Valencia, Málaga, Sevilla, Santiago de Compostela, Santander, Pamplona, Bordeaux
nivel 2: Montpellier, Faro, Lyon, Paris
nivel 3: Marseille, Lisboa, Bern, Frankfurt, Rennes, Brussels, London
nivel 4: Nice, Porto, Milan, Rome, Cologne, Hamburg, Munich, Amsterdam, Penzance, Bristol, Birmingham
…
nivel 12: Bari
```

**Diferencias entre BFS y DFS:**
- BFS usa una **cola**: primero visita todas las ciudades a 1 conexión de Madrid, luego las de
  2, y así. Por eso Valencia sale en segundo lugar. BFS encuentra el camino con **menos
  conexiones**, aunque no necesariamente el más corto en km o en tiempo.
- DFS usa **recursión** (una pila): se va por el primer vecino hasta que ya no puede avanzar y
  luego regresa. Por eso se va de Madrid hasta Catania, en Sicilia, antes de visitar Valencia,
  que es vecina directa de Madrid y en DFS sale en el lugar 77 de 81.
- Visitan el mismo **conjunto** de ciudades (las alcanzables), pero en distinto **orden**. Los
  dos son $O(V + E)$.
- Los pesos no afectan a ninguno de los dos. Por eso BFS y DFS dan lo mismo para tren y para auto.

## Opción 3: Dijkstra Madrid → Berlin con mi MinHeap

| Criterio | Predicción | Resultado | ¿Coincide? |

| Tren / tiempo | Madrid, Barcelona, Montpellier, Marseille, Lyon, Paris, Brussels, Cologne, Berlin, 928 min | Igual: **928 min (15:28)** | Sí |
| Tren / distancia | Madrid, Bordeaux, Paris, Brussels, Cologne, Berlin, 2190 km | Igual: **2190 km** | Sí |
| Auto / tiempo | Madrid, Bordeaux, Paris, Brussels, Cologne, Berlin, 1518 min | Igual: **1518 min (25:18)** | Sí |
| Auto / distancia | Madrid, Bordeaux, Paris, Brussels, Cologne, Berlin, 2346 km | Igual: **2346 km** | Sí |

El caso interesante es tren/tiempo. En tren, Madrid→Barcelona dura 2:30 y Madrid→Bordeaux dura
7:45, así que conviene bajar por el Mediterráneo aunque se recorran más km (2,740 contra 2,190).
En las otras tres medidas gana Bordeaux. También verifico que la versión con heap y la versión sin
heap den las mismas distancias para las 81 ciudades en los 4 criterios.

**¿Por qué el heap hace eficiente a Dijkstra?** En cada vuelta, Dijkstra tiene que escoger la
ciudad no fija con la menor distancia conocida. Sin heap hay que recorrer el arreglo completo de
$V$ casillas en cada una de las $V$ vueltas, o sea $O(V^2)$. Con un MinHeap la menor siempre está en la
raíz: sacarla (`pop`) y meter una distancia mejorada (`push`) cuesta $O(\log V)$ cada uno, porque
solo se sube o se baja por una rama del árbol. En total queda $O((V + E) \log V)$. Cuando el grafo
tiene pocos arcos por ciudad (aquí son 224 arcos para 81 ciudades, menos de 3 por ciudad), eso es
mucho menos que $V^2$.

Mi heap es "lazy": no tiene operación para bajarle la prioridad a un elemento, así que cuando
mejoro una distancia meto un par nuevo y, al sacar uno viejo, lo ignoro si esa ciudad ya está
fija. Por eso hay 87 pops para 81 ciudades: 6 pares viejos.

## B.3 Experimento

### Experimento 1: Dijkstra con heap vs sin heap

**Predicción:** sin heap ~$V^2 \approx 6,500$ comparaciones; con heap ~2,800 (de 2 a 3 veces menos). En
tiempo, creía que casi no se iba a notar con solo 81 vértices, y que el heap hasta podría salir
más lento.

**Resultado** (ver `salida.txt`; los microsegundos cambian un poco en cada corrida y en cada computadora):

| Criterio | Comparaciones con heap | Pops | Comparaciones sin heap | Casillas revisadas sin heap | $\mu\text{s}$ con heap | $\mu\text{s}$ sin heap |

| Tren / tiempo | 462 | 87 | 553 | 6561 | 1.63 | 6.95 |
| Tren / distancia | 400 | 83 | 517 | 6561 | 1.52 | 6.79 |
| Auto / tiempo | 399 | 82 | 521 | 6561 | 1.49 | 6.76 |
| Auto / distancia | 414 | 84 | 508 | 6561 | 1.53 | 6.76 |

**Contraste:** me equivoqué en las dos cosas, y al revés de lo que esperaba.
1. Las **6,561 = $81^2$** sí aparecen, pero como casillas revisadas, no como comparaciones de
   distancias. La mayoría de las casillas se descarta luego luego porque la ciudad ya está fija o
   porque su distancia sigue en infinito, y en esos casos nunca se comparan distancias. Por eso
   sin heap solo hay ~520 comparaciones de distancias.
2. El heap hace apenas **~1.3 veces menos comparaciones** (~420 contra ~525), no 2 o 3 veces. Mi
   estimación de $2 \cdot E \cdot \log V$ fue muy pesimista: el heap casi nunca tiene las 81 ciudades adentro y
   muchas veces un elemento sube o baja solo 1 o 2 niveles.
3. Aun así, en tiempo el heap es **~4.5 veces más rápido**. Lo que más pesa en la versión sin heap
   no son las comparaciones sino recorrer las 6,561 casillas. Con heap solo hay ~85 pops.

La conclusión es que contar solo "comparaciones" me engañó. Lo importante es cuánto trabajo hace
cada versión para encontrar el mínimo: $O(V)$ por vuelta sin heap contra $O(\log V)$ con heap.

### Experimento 2: tamaño de la tabla hash (m fijo, sin crecer)

**Predicción:** con la fórmula $\frac{1}{2}(1 + \frac{1}{1-\alpha})$ esperaba ~1.2 sondeos con $\alpha = 0.29$, ~1.5 con
$\alpha = 0.5$ y ~6 con $\alpha = 0.91$. Como la suma ASCII es una función hash mala, esperaba algo un poco
peor. Con m = 31, "tabla llena".

| m | $\alpha$ | Colisiones | Bloque más largo | Sondeos promedio | Fórmula |

| 31 | – | – | – | **tabla llena con 31 ciudades** | – |
| 89 | 0.91 | 33 | 44 | 3.025 | 6.06 |
| 163 | 0.50 | 23 | 17 | 1.901 | 1.50 |
| 277 | 0.29 | 14 | 6 | 1.272 | 1.21 |
| 557 | 0.15 | 16 | 6 | 1.296 | 1.09 |

**Contraste:**
- m = 31 truena, como esperaba: confirma que con este CSV no se podía usar m = 31 fijo.
- Con $\alpha = 0.5$ salió peor que la fórmula (1.90 contra 1.50), por los bloques (clustering): el
  bloque más largo mide 17.
- Con $\alpha = 0.91$ salió *mejor* que la fórmula (3.0 contra 6.1). No me lo esperaba. La fórmula es
  un promedio para datos al azar, y con solo 81 datos depende mucho de cuáles caen juntos.
- Lo más raro: con **m = 557 hay más colisiones que con m = 277**. La suma ASCII de los nombres
  queda entre 382 y 2,134, entonces con m grande los valores dan pocas "vueltas" al hacer mod y
  se amontonan en las mismas zonas de la tabla. Agrandar la tabla no ayuda si la función hash
  reparte mal. Una función polinomial como la `hashPolinomial` de mi `Hash.h` de clase repartiría
  mejor.
- La tabla que crece sola tiene 16 colisiones y la de m = 277 fija tiene 14, con el mismo
  promedio de sondeos. La diferencia es el orden: al hacer rehash, las ciudades se reinsertan en
  el orden de la tabla vieja, no en el del CSV.

## Pruebas (`tests.cpp`)

57 pruebas, todas pasan:
- **Filas inválidas:** ciudad vacía, sin datos de tren, fila corta, `1:75`, distancia negativa o 0,
  origen = destino, distancia no numérica, tiempo 0, línea en blanco, `\r\n` de Windows, archivo
  con solo encabezado y archivo inexistente.
- **Duplicado:** se queda el primer A→B, y B→A no cuenta como duplicado.
- **Tabla hash:** anagramas que chocan ("ab"/"ba", 2 sondeos), insertar repetido, tabla fija
  llena, crecimiento 31→277, m = 0.
- **Ciudad no encontrada:** `search` regresa false, `getId` regresa -1, y BFS y Dijkstra lanzan
  `invalid_argument`.
- **Nodo aislado:** BFS no lo visita, su distancia es -1 y el camino queda vacío; BFS desde él solo
  lo visita a él; grafo de 1 vértice.
- **Dirigido:** desde D no se regresa a A.
- **Dijkstra:** con y sin heap dan lo mismo; el criterio cambia la ruta.
- **CSV real:** 237/224/13, 81 ciudades, 928 min de Madrid a Berlin.

## Uso de IA

Usé IA como apoyo en algunas cosas puntuales de C++ mientras armaba el código: dudas de sintaxis
para leer y separar el CSV (sobre todo lo de limpiar los `\r\n` de Windows), cómo usar
`std::chrono` para medir los microsegundos en el experimento B.3 y quitar un par de warnings al
compilar con `-Wall -Wextra -Wpedantic`. También la usé para ver qué otros casos raros podía
meter en `tests.cpp`. Las estructuras (`TablaHash.h`, `Grafo.h`, `MinHeap.h`), las predicciones
y el análisis de los resultados los hice yo.

## Notas
- `BST.h` no se incluye: no compila por errores de dedo en `remove` (`fatherRenove`, `auxRemnove`)
  y no hace falta para esta evidencia.
- El orden alfabético se hace byte por byte, así que "Málaga" queda después de "Munich" y
  "Östersund" al final (las letras con acento valen más de 127 en UTF-8).
# Evidencia 3 - Estructuras de Datos Jerárquicas - Juan Ángel Narváez Torres A00843809

El programa lee un archivo de logs en formato JSON (`log607-3.json`), valida cada registro y usa un **Heap binario** (MaxHeap y MinHeap), **Heap Sort** y un **Árbol Binario de Búsqueda (BST)** para ordenar los registros, sacar el Top 10 de IPs y hacer búsquedas por IP.

## Estructura del proyecto

```text
.
├── README.md
├── data/
│   └── log607-3.json       # Archivo de logs de entrada
├── include/
│   ├── BST.h               # BST con contador por nodo, size, height e inorden
│   ├── NodeT.h             # Nodo del BST (guarda dato y contador)
│   ├── Heap.h              # Heap genérico (MaxHeap / MinHeap) con comparador y conteo de comparaciones
│   ├── HeapSort.h          # Ordenamiento usando el Heap propio
│   ├── Registro.h          # Estructura Registro, validación de fecha/hora/IP y conversión de IP a entero
│   └── LectorJSON.h        # Lector y validador línea por línea del JSON
├── src/
│   └── main.cpp            # Menú interactivo y pruebas de crecimiento
├── tests/
│   └── BST-test.cpp        # Pruebas unitarias y casos de borde para el BST
└── outputs/
    ├── output607-1.out     # Registros ordenados de mayor a menor (MaxHeap)
    └── output607-2.out     # Registros ordenados de menor a mayor (MinHeap)
```

## Cómo compilar y ejecutar

Desde la carpeta raíz del proyecto:

```bash
g++ -std=c++17 -Wall -O2 -Iinclude src/main.cpp -o evidencia3
./evidencia3
```

También se le puede pasar otro archivo de entrada como argumento:

```bash
./evidencia3 data/log607-3.json
```

Para compilar y correr las pruebas del BST:

```bash
g++ -std=c++17 -Wall -Iinclude tests/BST-test.cpp -o bst_test
./bst_test
```

## Qué hace el programa

Al iniciar, lee y valida el archivo `data/log607-3.json`. Si algún registro tiene campos faltantes, fecha imposible (como un 30 de febrero), hora fuera de rango, IP mal formada o mensaje vacío, lo descarta y muestra en consola en qué línea y por qué falló. Al mismo tiempo va metiendo las IPs válidas al BST.

Después muestra un menú con 5 opciones:
1. **Ordenar de mayor a menor (MaxHeap):** pide una predicción de cómo crecerán las comparaciones al duplicar los datos, ordena con Heap Sort, guarda el resultado en `outputs/output607-1.out` y hace la prueba con el doble de registros para verificar la predicción.
2. **Ordenar de menor a mayor (MinHeap):** hace lo mismo pero en orden ascendente y guarda en `outputs/output607-2.out`.
3. **Top 10 de IPs con más registros:** recorre el BST en inorden, mete los pares `(IP, conteo)` a un MaxHeap y saca los 10 primeros (si hay empate en el lugar 10, desempata por IP menor y avisa cuántas quedaron fuera).
4. **Buscar una IP (BST):** valida el formato de la IP, la busca en el árbol y muestra cuántas veces aparece, cuántas comparaciones tomó y la altura real del BST comparada con la mínima teórica ($\lceil \log_2 n \rceil$).
5. **Salir.**

### Criterio de ordenamiento
Para ordenar los registros se compara en este orden:
1. **IP numérica** (convertida a un `unsigned int` de 32 bits, no como texto).
2. **Fecha** (`aaaammdd`).
3. **Hora** (convertida a segundos del día).
4. **Mensaje** (orden alfabético).

## Resultados con `log607-3.json`

- **Registros leídos:** 7,308 (7,301 válidos y 7 inválidos).
- **IPs distintas en el BST:** 1,881 (altura real de 24 niveles vs. 11 como mínimo teórico).
- **IP con más registros:** `192.168.4.17` con 57 apariciones.

## Uso de IA

Durante el desarrollo usé IA como apoyo para revisar que no me faltara ningún requisito de la rúbrica, proponer ideas para estructurar el validador del JSON en `LectorJSON.h` y pensar en casos de borde para las pruebas (como el árbol degenerado al insertar llaves ordenadas). La base del Heap y del BST partió de los códigos vistos en clase y los fui adaptando para agregar el contador por nodo, la altura y el conteo de comparaciones.

Hubo varias cosas donde la IA se equivocó o propuso soluciones que no servían para la tarea y las tuve que cambiar:
- **Comparación de IPs como texto:** al inicio sugirió comparar las IPs directamente como `string`, lo cual ordena mal (por ejemplo, pone `10.14.100.3` antes que `10.14.9.200`). Lo corregí en `Registro.h` convirtiendo cada IP a un entero de 32 bits con `ipAEntero()`.
- **Uso de estructuras prohibidas:** para contar las repeticiones de cada IP propuso usar `std::unordered_map` y para ordenar sugirió `std::sort`, pero ambas cosas están prohibidas por las instrucciones. En su lugar agregué un campo `count` directamente en `NodeT.h` para llevar el conteo en el BST y usé mi propio `HeapSort.h`.
- **Librerías externas para el JSON:** también sugirió instalar una librería externa para leer el JSON, lo cual complicaba la compilación sin necesidad. Como el archivo trae un objeto por línea, mejor hice un lector sencillo a mano en `LectorJSON.h` que además me dejó validar cada campo y reportar el motivo exacto del error.

## Video

[Pegar aquí el enlace al video]
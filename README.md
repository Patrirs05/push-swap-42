*Este proyecto ha sido creado como parte del currículo de 42 por fraalons, patrirod*

# Push_swap

## Descripción del proyecto

**Push_swap** es un proyecto de 42 cuyo objetivo es ordenar una lista de números enteros utilizando dos stacks, `A` y `B`, y un conjunto limitado de instrucciones.

El programa debe generar la secuencia de movimientos necesaria para ordenar los números en el stack `A` en orden ascendente, utilizando el menor número posible de operaciones.

El proyecto explora diferentes algoritmos de ordenación y compara su eficiencia según el tamaño y la distribución inicial de los datos.

---

## Algoritmos implementados

El proyecto utiliza cuatro enfoques diferentes para ordenar los números.

### 1. Simple — Selection Sort

Este algoritmo adapta el funcionamiento de **Selection Sort** al sistema de dos stacks.

Su funcionamiento consiste en:

1. Buscar el valor mínimo del stack `A`.
2. Calcular su posición.
3. Llevarlo a la parte superior de `A`, utilizando `ra` o `rra`, según cuál requiera menos movimientos.
4. Enviar el mínimo al stack `B` mediante `pb`.
5. Repetir el proceso hasta vaciar `A`.
6. Devolver todos los elementos a `A` mediante `pa`.

**Funciones principales:**
- `stack_size`: calcula el tamaño del stack.
- `find_min_pos`: encuentra la posición del valor mínimo.
- `bring_to_top`: lleva un elemento a la parte superior.
- `selection_sort`: coordina el proceso de ordenación.

**Complejidad orientativa:** O(n²).

### 2. Intermedio — Chunk Sort

Este algoritmo divide los números en bloques o *chunks* para reducir los movimientos necesarios.

Antes de comenzar, los valores se convierten en índices consecutivos entre `0` y `n - 1`. Para ello, se utiliza una ordenación auxiliar de los valores y posteriormente se asignan sus índices.

El tamaño del chunk se calcula mediante:

`sqrt(n) * 2`

El funcionamiento es el siguiente:

1. Ordenar una copia de los valores mediante `bubble_sort_array`.
2. Asignar índices a los elementos de `A` mediante `index_stack_a`.
3. Calcular el tamaño de cada chunk.
4. Enviar a `B` los elementos pertenecientes al chunk actual.
5. Utilizar `rb` para colocar determinados elementos en una posición más conveniente dentro de `B`.
6. Utilizar `ra` para continuar buscando elementos de los siguientes rangos.
7. Una vez enviados todos los elementos, localizar el índice máximo de `B`.
8. Llevarlo a la parte superior utilizando `rb` o `rrb`.
9. Devolverlo a `A` mediante `pa`.

La organización de los elementos en `B` busca facilitar la recuperación posterior de los valores en orden descendente.

**Funciones principales:**
- `bubble_sort_array`
- `index_stack_a`
- `get_chunk_size`
- `push_all_chunks`
- `find_max_index_position`
- `bring_max_to_top`
- `return_to_a`
- `sort_with_chunks`

**Complejidad orientativa:** O(n√n) en el enfoque planteado.

### 3. Complejo — Radix Sort

Este algoritmo utiliza **Radix Sort LSD (Least Significant Digit)**, trabajando con la representación binaria de los índices.

Primero se asigna a cada número un índice entre `0` y `n - 1`. Después se ordenan esos índices examinando sus bits desde el menos significativo hasta el más significativo.

Para cada bit:

1. Se recorre `A` tantas veces como elementos contiene.
2. Si el bit actual del índice es `0`, se envía el elemento a `B` mediante `pb`.
3. Si el bit es `1`, se rota `A` mediante `ra`.
4. Al terminar el recorrido, se devuelven todos los elementos de `B` a `A` mediante `pa`.
5. Se repite el proceso con el siguiente bit.

El número de pasadas depende de la cantidad de bits necesarios para representar el índice máximo.

**Funciones principales:**
- `index_stack_a`
- `get_max_bits`
- `radix_sort_pass`
- `sort_radix`

**Complejidad orientativa:** O(n log n), considerando el número de bits y los elementos procesados en cada pasada.

### 4. Adaptativo — Adaptive Sort

El algoritmo adaptativo selecciona una estrategia de ordenación según el nivel de desorden inicial de los datos.

Para ello, utiliza `compute_disorder()`, que calcula la proporción de pares de elementos que están invertidos respecto al orden ascendente.

La fórmula utilizada es:

`disorder = inversiones / (n * (n - 1) / 2)`

El resultado es un valor entre `0` y `1`:

- `0`: lista completamente ordenada.
- `1`: lista completamente invertida.
- Valores intermedios: distintos niveles de desorden.

La estrategia se selecciona utilizando los siguientes umbrales:

| Nivel de desorden | Estrategia |
|---|---|
| Menor que 0.2 | Bajo desorden |
| Entre 0.2 y 0.5 | Chunk Sort |
| Igual o superior a 0.5 | Radix Sort |

**Funciones principales:**
- `compute_disorder`: calcula el nivel de desorden.
- `sort_low_disorder`: gestiona los casos de bajo desorden.
- `sort_medium_disorder`: utiliza la estrategia de chunks.
- `sort_radix`: utiliza Radix Sort.
- `adaptive_sort`: selecciona y ejecuta la estrategia correspondiente.

El objetivo es evitar utilizar siempre el mismo algoritmo, aprovechando las características de los datos de entrada.

**Nota sobre complejidad:** el cálculo de desorden mediante comparación de pares tiene un coste O(n²). Por tanto, aunque las estrategias seleccionadas tengan costes diferentes, el cálculo previo también debe tenerse en cuenta al analizar el coste total del algoritmo adaptativo.

---

## Instrucciones

Para compilar el proyecto:

```bash
make
```

Para eliminar los archivos objeto:

```bash
make clean
```

Para eliminar los archivos objeto y el ejecutable:

```bash
make fclean
```

Para recompilar desde cero:

```bash
make re
```

---

## Uso

Ejecutar el programa pasando una lista de números como argumentos:

```bash
./push_swap 4 67 3 87 23
```

El programa mostrará por pantalla las instrucciones necesarias para ordenar los números.

---

## Comprobación de resultados

Para comprobar que el programa ordena correctamente, se utiliza `checker_linux`, disponible en la intranet de 42, en la página del proyecto Push_swap.

1. Descargar `checker_linux`.
2. Colocarlo en la raíz de la carpeta del proyecto.
3. Darle permisos de ejecución:

```bash
chmod +x checker_linux
```

**Importante:** eliminar el binario antes de realizar la entrega o añadirlo a `.gitignore`.

### Pruebas con 100 números aleatorios

Comprobar que el resultado es correcto:

```bash
ARG=$(shuf -i 0-999 -n 100 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG
```

Contar el número de movimientos:

```bash
ARG=$(shuf -i 0-999 -n 100 | tr '\n' ' ')
./push_swap $ARG | wc -l
```

### Pruebas con 500 números aleatorios

Comprobar que el resultado es correcto:

```bash
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG
```

Contar el número de movimientos:

```bash
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | wc -l
```

---

## Pruebas masivas

Las pruebas masivas permiten comprobar la fiabilidad del algoritmo y medir el número de instrucciones generado en múltiples ejecuciones.

Se registran tres datos:

- **Fallos (KO):** número de ejecuciones en las que el checker no devuelve `OK`.
- **Media de operaciones:** promedio de instrucciones generadas.
- **Máximo de operaciones:** mayor cantidad de instrucciones generada en una ejecución.

### 100 números — 100 ejecuciones

```bash
MAX=0; TOTAL=0; KO=0

for i in $(seq 1 100); do
    ARG=$(shuf -i 0-999 -n 100 | tr '\n' ' ')
    OUT=$(./push_swap $ARG)
    RES=$(printf '%s\n' "$OUT" | ./checker_linux $ARG)

    if [ -z "$OUT" ]; then
        OPS=0
    else
        OPS=$(printf '%s\n' "$OUT" | wc -l)
    fi

    if [ "$RES" != "OK" ]; then
        KO=$((KO+1))
        echo "KO en: $ARG"
    fi

    if [ "$OPS" -gt "$MAX" ]; then
        MAX=$OPS
    fi

    TOTAL=$((TOTAL+OPS))
done

echo "Fallos (KO): $KO | Media ops: $((TOTAL/100)) | Máximo ops: $MAX"
```

### 500 números — 50 ejecuciones

```bash
MAX=0; TOTAL=0; KO=0

for i in $(seq 1 50); do
    ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
    OUT=$(./push_swap $ARG)
    RES=$(printf '%s\n' "$OUT" | ./checker_linux $ARG)

    if [ -z "$OUT" ]; then
        OPS=0
    else
        OPS=$(printf '%s\n' "$OUT" | wc -l)
    fi

    if [ "$RES" != "OK" ]; then
        KO=$((KO+1))
        echo "KO en test $i"
    fi

    if [ "$OPS" -gt "$MAX" ]; then
        MAX=$OPS
    fi

    TOTAL=$((TOTAL+OPS))
done

echo "Fallos (KO): $KO | Media ops: $((TOTAL/50)) | Máximo ops: $MAX"
```

---

## Recursos
### Uso de inteligencia artificial

Se ha utilizado una herramienta de inteligencia artificial como apoyo durante el desarrollo del proyecto. Su uso se ha limitado principalmente a:

- Explicar y comparar los algoritmos `Selection Sort`, `Chunk Sort`, `Radix Sort` y el algoritmo adaptativo.
- Ayudar a interpretar errores de compilación, revisar la lógica de las funciones y proponer posibles estrategias de depuración.
- Revisar la organización de archivos, el `Makefile`, el tratamiento de errores y la documentación técnica.
- Redactar y estructurar apartados del `README.md`, incluyendo las instrucciones de compilación y las pruebas masivas.

---

## Objetivo del proyecto

El objetivo principal es estudiar y comparar distintas estrategias de ordenación adaptadas a las restricciones de Push_swap.

La comparación se realiza teniendo en cuenta:

- La corrección del resultado.
- El número total de instrucciones.
- La media de movimientos en múltiples pruebas.
- El peor caso observado.
- La capacidad de adaptación al desorden inicial de los datos.


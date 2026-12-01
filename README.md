# Junimo Crop Assistant

Asistente de optimización agrícola diseñado para jugadores de *Stardew Valley*. Permite cargar un catálogo de cultivos desde un archivo de texto, consultar sus estadísticas, filtrarlos por temporada o capacidad de re-cosecha, y ordenarlos por rentabilidad diaria neta a lo largo de una temporada estándar de 28 días.

---

## Descripción y Utilidad

En *Stardew Valley*, maximizar las ganancias requiere calcular el retorno neto diario de cada semilla considerando su costo inicial, el tiempo de maduración y si el cultivo produce múltiples cosechas dentro de una temporada de 28 días. Este programa automatiza dichos cálculos y organiza la información para facilitar la toma de decisiones estratégicas.

### Fórmulas de Rentabilidad Implementadas

* **Cultivos de cosecha única:**
  $$\text{Ganancia Diaria} = \frac{\text{Precio de Venta} - \text{Costo de Semilla}}{\text{Días de Crecimiento}}$$

* **Cultivos de multi-cosecha (regrow):**
  $$\text{Cosechas Totales} = 1 + \left\lfloor \frac{28 - \text{Días de Crecimiento}}{\text{Días de Re-cosecha}} \right\rfloor$$
  $$\text{Ganancia Diaria} = \frac{(\text{Cosechas Totales} \times \text{Precio de Venta}) - \text{Costo de Semilla}}{28}$$

---

## Decisiones Técnicas y Estructuras de Datos

* **Merge Sort (`mergeSort.h`):** Elegido para ordenar los cultivos por rentabilidad diaria porque garantiza una complejidad de $O(n \log n)$ en todos los casos y es un algoritmo estable (mantiene el orden relativo en empates).
* **Árbol Binario de Búsqueda (`BST.h`):** Elegido para indexar los nombres de los cultivos, permitiendo búsquedas rápidas sin recorrer todo el arreglo y obteniendo la lista ordenada alfabéticamente mediante un recorrido *Inorder*.

---

## Análisis de Complejidad

### 1. Algoritmo de Ordenamiento (`mergeSort.h`)

| Método | Complejidad Temporal y Espacial |
| :--- | :--- |
| `mergeSort` | **Mejor / Promedio / Peor:** $O(n \log n)$ — Espacio auxiliar $O(n)$. |
| `mergeSplit` | **Mejor / Promedio / Peor:** $O(\log n)$ — División recursiva en mitades. |
| `mergeArray` | **Mejor / Promedio / Peor:** $O(n)$ — Mezcla ordenada de subarreglos. |
| `copyArray` | **Mejor / Promedio / Peor:** $O(n)$ — Copia del arreglo temporal al original. |

### 2. Estructura de Datos: BST (`BST.h`)

| Método | Complejidad (Mejor / Promedio / Peor) |
| :--- | :--- |
| `add` / `addRecursive` | $O(1)$ / $O(\log n)$ / $O(n)$ — Inserción de nodo ($O(n)$ si está desbalanceado). |
| `find` / `findRecursive` | $O(1)$ / $O(\log n)$ / $O(n)$ — Búsqueda descartando medio subárbol por nivel. |
| `printInorder` / `inorderRecursive` | $O(n)$ / $O(n)$ / $O(n)$ — Recorrido completo en orden alfabético. |
| `removeAll` / `clearRecursive` | $O(n)$ / $O(n)$ / $O(n)$ — Liberación de memoria en postorden. |
| `empty` | $O(1)$ / $O(1)$ / $O(1)$ — Verificación de raíz nula. |

### 3. Clase `Crop` (`crop.h`)

| Método | Complejidad (Mejor / Promedio / Peor) |
| :--- | :--- |
| Constructores y Getters | $O(1)$ — Lectura y asignación directa de atributos. |
| `canRegrow()` | $O(1)$ — Comparación booleana (`regrowDays > 0`). |
| `dailyCropsProfit()` | $O(1)$ — Operaciones aritméticas constantes sin ciclos. |
| `operator<` | $O(1)$ — Comparación directa entre dos ganancias diarias. |

### 4. Programa Principal y Menú (`JunimosCropAssistant.cpp`)

| Componente / Opción | Complejidad (Mejor / Promedio / Peor) |
| :--- | :--- |
| Carga de `crops.txt` | $O(n)$ / $O(n \log n)$ / $O(n^2)$ — Lee $n$ líneas e inserta en el BST. |
| `printCrops()` | $O(n)$ / $O(n)$ / $O(n)$ — Recorre el vector para imprimir la tabla. |
| `leerOpcion()` | $O(1)$ / $O(1)$ / $O(k)$ — Valida los $k$ caracteres ingresados. |
| **Opción 1:** Lista sin ordenar | $O(n)$ / $O(n)$ / $O(n)$ — Llama a `printCrops(crops)`. |
| **Opción 2:** Ordenar por rentabilidad | $O(n \log n)$ / $O(n \log n)$ / $O(n \log n)$ — Ejecuta `mergeSort`. |
| **Opción 3:** Filtrar por temporada | $O(n)$ / $O(n \log n)$ / $O(n \log n)$ — Filtra y ordena subconjunto. |
| **Opción 4:** Buscar por nombre | $O(1)$ / $O(n)$ / $O(n)$ — Busca en BST ($O(\log n)$) y consulta vector ($O(n)$). |
| **Opción 5:** Orden alfabético | $O(n)$ / $O(n)$ / $O(n)$ — Recorrido `printInorder()` del BST. |
| **Opción 6:** Cultivos multi-cosecha | $O(n)$ / $O(n \log n)$ / $O(n \log n)$ — Filtra con `canRegrow()` y ordena. |
| **Opción 7:** Salir | $O(n)$ / $O(n)$ / $O(n)$ — Ejecuta `~BST()` liberando los $n$ nodos. |

### Complejidad Final del Programa
Considerando la carga inicial de datos y la ejecución de las operaciones principales del menú interactivo, la complejidad temporal dominante del sistema es **$O(n \log n)$** en el caso promedio (y **$O(n^2)$** en el peor caso si el árbol queda completamente desbalanceado al cargar los datos), con una complejidad espacial de **$O(n)$**.

---

## Estructura del Proyecto

* `JunimosCropAssistant.cpp`: Programa principal, lectura de archivo y menú interactivo.
* `crop.h`: Definición de la clase `Crop`, cálculo de rentabilidad y sobrecarga del operador `<`.
* `mergeSort.h`: Implementación genérica de *Merge Sort* mediante plantillas (`template`).
* `BST.h`: Implementación genérica de un Árbol Binario de Búsqueda.
* `crops.txt`: Archivo de entrada con los datos de los cultivos en formato CSV.

---

## Compilación y Ejecución

Asegúrate de que `crops.txt` se encuentre en el mismo directorio que el ejecutable.

```bash
g++ JunimosCropAssistant.cpp -o JunimosCropAssistant
./JunimosCropAssistant

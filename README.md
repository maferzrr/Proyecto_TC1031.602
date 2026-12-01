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

| Método | Mejor | Promedio | Peor |
| :--- | :---: | :---: | :---: |
| `mergeSort` | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ |
| `mergeSplit` | $O(\log n)$ | $O(\log n)$ | $O(\log n)$ |
| `mergeArray` | $O(n)$ | $O(n)$ | $O(n)$ |
| `copyArray` | $O(n)$ | $O(n)$ | $O(n)$ |

* **Complejidad espacial:** $O(n)$ debido al arreglo auxiliar temporal `tmp` utilizado para mezclar los subarreglos.

### 2. Estructura de Datos: BST (`BST.h`)

| Método | Mejor | Promedio | Peor |
| :--- | :---: | :---: | :---: |
| `add` / `addRecursive` | $O(1)$ | $O(\log n)$ | $O(n)$ |
| `find` / `findRecursive` | $O(1)$ | $O(\log n)$ | $O(n)$ |
| `printInorder` / `inorderRecursive` | $O(n)$ | $O(n)$ | $O(n)$ |
| `removeAll` / `clearRecursive` | $O(n)$ | $O(n)$ | $O(n)$ |
| `empty` | $O(1)$ | $O(1)$ | $O(1)$ |

* **Nota sobre el peor caso:** Ocurre cuando los datos se insertan en orden estrictamente ascendente o descendente, degenerando el árbol en una lista lineal de altura $n$.

### 3. Clase `Crop` (`crop.h`)

| Método | Complejidad | Descripción |
| :--- | :---: | :--- |
| Constructores y Getters | $O(1)$ | Acceso y asignación directa de atributos. |
| `canRegrow()` | $O(1)$ | Comparación booleana (`regrowDays > 0`). |
| `dailyCropsProfit()` | $O(1)$ | Operaciones aritméticas constantes sin ciclos. |
| `operator<` | $O(1)$ | Comparación directa entre dos ganancias diarias. |

### 4. Programa Principal y Menú (`JunimosCropAssistant.cpp`)

| Componente / Opción | Mejor | Promedio | Peor |
| :--- | :---: | :---: | :---: |
| Carga de `crops.txt` | $O(n)$ | $O(n \log n)$ | $O(n^2)$ |
| `printCrops()` | $O(n)$ | $O(n)$ | $O(n)$ |
| `leerOpcion()` (Validación) | $O(1)$ | $O(1)$ | $O(k)$ |
| **1.** Lista sin ordenar | $O(n)$ | $O(n)$ | $O(n)$ |
| **2.** Ordenar por rentabilidad | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ |
| **3.** Filtrar por temporada | $O(n)$ | $O(n \log n)$ | $O(n \log n)$ |
| **4.** Buscar por nombre | $O(1)$ | $O(n)$ | $O(n)$

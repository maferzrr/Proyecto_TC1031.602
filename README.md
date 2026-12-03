# Junimo Crop Assistant

Asistente de optimización agrícola diseñado para jugadores de *Stardew Valley*. Permite cargar un catálogo de cultivos desde un archivo de texto, consultar sus estadísticas, filtrarlos por temporada o capacidad de re-cosecha, y ordenarlos por rentabilidad diaria neta a lo largo de una temporada estándar de 28 días.

---

## Descripción y Utilidad

En *Stardew Valley*, maximizar las ganancias requiere calcular el retorno neto diario de cada semilla considerando su costo inicial, el tiempo de maduración y si el cultivo produce múltiples cosechas dentro de una temporada de 28 días. Este programa automatiza dichos cálculos y organiza la información para facilitar la toma de decisiones estratégicas.

### Fórmulas de Rentabilidad Implementadas

- **Cultivos de cosecha única:**
  $$\text{Ganancia Diaria} = \frac{\text{Precio de Venta} - \text{Costo de Semilla}}{\text{Días de Crecimiento}}$$

- **Cultivos de multi-cosecha (regrow):**
  $$\text{Cosechas Totales} = 1 + \left\lfloor \frac{28 - \text{Días de Crecimiento}}{\text{Días de Re-cosecha}} \right\rfloor$$
  $$\text{Ganancia Diaria} = \frac{(\text{Cosechas Totales} \times \text{Precio de Venta}) - \text{Costo de Semilla}}{28}$$

---

## Decisiones Técnicas y Estructuras de Datos

- **Merge Sort (`mergeSort.h`):** Elegido para ordenar los cultivos por rentabilidad diaria porque garantiza una complejidad de $O(n \log n)$ en todos los casos y es un algoritmo estable (mantiene el orden relativo en empates).
- **Árbol Binario de Búsqueda (`BST.h`):** Elegido para indexar los nombres de los cultivos, permitiendo búsquedas rápidas sin recorrer todo el arreglo y obteniendo la lista ordenada alfabéticamente mediante un recorrido *Inorder*.

---

## Análisis de Complejidad

### 1. Algoritmo de Ordenamiento (`mergeSort.h`)

| Método | Complejidad Temporal y Espacial |
| :--- | :--- |
| `mergeSort` |  $O(n \log n)$ — Espacio auxiliar $O(n)$. |
| `mergeSplit` | $O(\log n)$ — División recursiva en mitades. |
| `mergeArray` |  $O(n)$ — Mezcla ordenada de subarreglos. |
| `copyArray` | $O(n)$ — Copia del arreglo temporal al original. |

### 2. Estructura de Datos: BST (`BST.h`)

| Método | Complejidad |
| :--- | :--- |
| `add` / `addRecursive` | $O(n)$ — Inserción de nodo ($O(n)$ si está desbalanceado). |
| `find` / `findRecursive` | $O(n)$ — Búsqueda descartando medio subárbol por nivel. |
| `printInorder` / `inorderRecursive` | $O(n)$ — Recorrido completo en orden alfabético. |
| `removeAll` / `clearRecursive` | $O(n)$ — Liberación de memoria en postorden. |
| `empty` | $O(1)$ — Verificación de raíz nula.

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
* **`mergeSort`:** Mejor $O(n \log n)$ | Promedio $O(n \log n)$ | Peor $O(n \log n)$ — Crea el arreglo auxiliar e inicia la recursión.
* **`mergeSplit`:** Mejor $O(\log n)$ | Promedio $O(\log n)$ | Peor $O(\log n)$ — Divide el arreglo en mitades recursivamente.
* **`mergeArray`:** Mejor $O(n)$ | Promedio $O(n)$ | Peor $O(n)$ — Mezcla dos subarreglos ordenados.
* **`copyArray`:** Mejor $O(n)$ | Promedio $O(n)$ | Peor $O(n)$ — Copia los elementos del arreglo auxiliar al original.
* **Complejidad espacial:** $O(n)$ debido al vector auxiliar `tmp`.

### 2. Estructura de Datos: BST (`BST.h`)
* **`add` / `addRecursive`:** Mejor $O(1)$ | Promedio $O(\log n)$ | Peor $O(n)$ — Inserta un nodo nuevo ($O(n)$ si el árbol queda desbalanceado).
* **`find` / `findRecursive`:** Mejor $O(1)$ | Promedio $O(\log n)$ | Peor $O(n)$ — Busca una clave descartando la mitad del subárbol en cada nivel.
* **`printInorder` / `inorderRecursive`:** Mejor $O(n)$ | Promedio $O(n)$ | Peor $O(n)$ — Recorre todos los nodos en orden alfabético.
* **`removeAll` / `clearRecursive`:** Mejor $O(n)$ | Promedio $O(n)$ | Peor $O(n)$ — Libera la memoria dinámica de cada nodo en postorden.
* **`empty`:** Mejor $O(1)$ | Promedio $O(1)$ | Peor $O(1)$ — Verifica si la raíz es nula.

### 3. Clase `Crop` (`crop.h`)
* **Constructores y Getters:** $O(1)$ en todos los casos — Acceso y asignación directa de atributos.
* **`canRegrow()`:** $O(1)$ en todos los casos — Comparación booleana simple (`regrowDays > 0`).
* **`dailyCropsProfit()`:** $O(1)$ en todos los casos — Operaciones aritméticas constantes sin ciclos.
* **`operator<`:** $O(1)$ en todos los casos — Comparación directa entre dos ganancias diarias.

### 4. Programa Principal y Opciones del Menú (`JunimosCropAssistant.cpp`)
* **Carga de `crops.txt`:** Mejor $O(n)$ | Promedio $O(n \log n)$ | Peor $O(n^2)$ — Lee $n$ líneas en $O(n)$ e inserta cada cultivo en el BST.
* **`printCrops()`:** Mejor $O(n)$ | Promedio $O(n)$ | Peor $O(n)$ — Recorre el vector para imprimir los cultivos en tabla.
* **`leerOpcion()` (Validación):** Mejor $O(1)$ | Promedio $O(1)$ | Peor $O(k)$ — Valida los $k$ caracteres ingresados por el usuario.
* **Opción 1 (Lista sin ordenar):** Mejor $O(n)$ | Promedio $O(n)$ | Peor $O(n)$ — Llama directamente a `printCrops(crops)`.
* **Opción 2 (Ordenar por rentabilidad):** Mejor $O(n \log n)$ | Promedio $O(n \log n)$ | Peor $O(n \log n)$ — Ejecuta `mergeSort` sobre los $n$ cultivos.
* **Opción 3 (Filtrar por temporada):** Mejor $O(n)$ | Promedio $O(n \log n)$ | Peor $O(n \log n)$ — Filtra en $O(n)$ y ordena los $m$ resultados con `mergeSort` en $O(m \log m)$.
* **Opción 4 (Buscar por nombre):** Mejor $O(1)$ | Promedio $O(n)$ | Peor $O(n)$ — Busca en el BST ($O(\log n)$ promedio) y recupera los detalles en el vector ($O(n)$).
* **Opción 5 (Orden alfabético):** Mejor $O(n)$ | Promedio $O(n)$ | Peor $O(n)$ — Ejecuta `printInorder()` sobre el BST.
* **Opción 6 (Cultivos multi-cosecha):** Mejor $O(n)$ | Promedio $O(n \log n)$ | Peor $O(n \log n)$ —

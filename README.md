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

| Método | Mejor Caso | Caso Promedio | Peor Caso | Complejidad Espacial | Descripción |
| :--- | :---: | :---: | :---: | :---: | :--- |
| `mergeSort` | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ | Crea el vector auxiliar e inicia la división recursiva. |
| `mergeSplit` | $O(\log n)$ | $O(\log n)$ | $O(\log n)$ | $O(\log n)$ | Divide el arreglo en mitades recursivamente (profundidad del árbol de recursión). |
| `mergeArray` | $O(n)$ | $O(n)$ | $O(n)$ | $O(n)$ | Combina dos subarreglos ordenados comparando elemento por elemento. |
| `copyArray` | $O(n)$ | $O(n)$ | $O(n)$ | $O(1)$ | Copia los elementos mezclados del arreglo temporal al original. |

### 2. Estructura de Datos: BST (`BST.h`)

| Método | Mejor Caso | Caso Promedio | Peor Caso | Descripción |
| :--- | :---: | :---: | :---: | :--- |
| `add` / `addRecursive` | $O(1)$ | $O(\log n)$ | $O(n)$ | Inserta un nodo nuevo comparando claves; es $O(n)$ si el árbol queda sesgado. |
| `find` / `findRecursive` | $O(1)$ | $O(\log n)$ | $O(n)$ | Busca una clave descartando la mitad del subárbol en cada nivel. |
| `printInorder` / `inorderRecursive` | $O(n)$ | $O(n)$ | $O(n)$ | Recorre todos los nodos en orden ascendente (izquierda, raíz, derecha). |
| `removeAll` / `clearRecursive` | $O(n)$ | $O(n)$ | $O(n)$ | Libera la memoria dinámica de cada nodo en postorden. |
| `empty` | $O(1)$ | $O(1)$ | $O(1)$ | Verifica si el puntero raíz es nulo. |

### 3. Clase `Crop` (`crop.h`)

| Método | Complejidad Temporal | Descripción |
| :--- | :---: | :--- |
| Constructores y Getters | $O(1)$ | Asignación y lectura directa de atributos en memoria. |
| `canRegrow()` | $O(1)$ | Evalúa una comparación booleana simple (`regrowDays > 0`). |
| `dailyCropsProfit()` | $O(1)$ | Realiza operaciones aritméticas constantes sin ciclos. |
| `operator<` | $O(1)$ | Compara el retorno de `dailyCropsProfit()` entre dos objetos. |

### 4. Programa Principal y Opciones del Menú (`JunimosCropAssistant.cpp`)

| Componente / Opción | Mejor Caso | Caso Promedio | Peor Caso | Descripción |
| :--- | :---: | :---: | :---: | :--- |
| **Lectura de `crops.txt`** | $O(n)$ | $O(n \log n)$ | $O(n^2)$ | Lee $n$ líneas en $O(n)$, agrega al vector en $O(1)$ amortizado e inserta en el BST. |
| **`printCrops()`** | $O(n)$ | $O(n)$ | $O(n)$ | Recorre el vector recibido para imprimir cada cultivo en tabla. |
| **`leerOpcion()` (Validación)** | $O(1)$ | $O(1)$ | $O(k)$ | Valida los $k$ caracteres ingresados por el usuario ($k$ es constante y pequeño). |
| **Opción 1:** Lista sin ordenar | $O(n)$ | $O(n)$ | $O(n)$ | Llama directamente a `printCrops(crops)`. |
| **Opción 2:** Ordenar por rentabilidad | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | Ejecuta `mergeSort` sobre los $n$ cultivos e imprime en $O(n)$. |
| **Opción 3:** Filtrar por temporada | $O(n)$ | $O(n \log n)$ | $O(n \log n)$ | Filtra $n$ elementos en $O(n)$ y ordena los $m$ coincidentes con `mergeSort` en $O(m \log m)$. |
| **Opción 4:** Buscar por nombre | $O(1)$ | $O(n)$ | $O(n)$ | Busca en el BST ($O(\log n)$ promedio) y recupera los detalles del vector ($O(n)$). |
| **Opción 5:** Orden alfabético | $O(n)$ | $O(n)$ | $O(n)$ | Ejecuta el recorrido `printInorder()` del BST. |
| **Opción 6:** Multi-cosecha | $O(n)$ | $O(n \log n)$ | $O(n \log n)$ | Filtra con `canRegrow()` en $O(n)$ y ordena con `mergeSort` en $O(m \log m)$. |
| **Opción 7:** Salir | $O(n)$ | $O(n)$ | $O(n)$ | Termina el ciclo y ejecuta el destructor `~BST()` liberando los $n$ nodos. |

### Complejidad Final del Programa
Considerando la carga inicial de datos y la ejecución de las operaciones principales del menú interactivo, la complejidad temporal dominante del sistema es **$O(n \log n)$** en el caso promedio (y **$O(n^2)$** en el peor caso si las inserciones en el BST ocurren en orden estrictamente ascendente o descendente), con una complejidad espacial de **$O(n)$**.

---

## Estructura del Proyecto

* `JunimosCropAssistant.cpp`: Programa principal, lectura de archivo, validación de entradas y menú interactivo.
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

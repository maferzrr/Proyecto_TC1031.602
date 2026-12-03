
/*
 * Proyecto Junimo Crop Assistant — Algoritmo de Ordenamiento Merge Sort

 * María Fernanda Zetina Reyes 
 * 
 * Materia: TC1031 Programación de Estructuras de Datos y Algoritmos
 *          Fundamentales
 * 
 * En este archivo se define la clase Sorts, la cual implementa
 * el algoritmo de ordenamiento por mezcla (Merge Sort).
 */

#ifndef MERGESORT_H
#define MERGESORT_H

#include <vector>
#include <list>

/**
 * Sorts permite ordenar vectores de cualquier tipo de dato T que tenga sobrecargado
 * el operador menor que (<), devolviendo una copia ordenada sin modificar el
 * vector original.
 */

template <class T>
class Sorts {
private:
	void copyArray(std::vector<T>&, std::vector<T>&, int, int);
	void mergeArray(std::vector<T>&, std::vector<T>&, int, int, int);
	void mergeSplit(std::vector<T>&, std::vector<T>&, int, int);

public:
	std::vector<T> mergeSort(const std::vector<T>&);
};

/**
 * copyArray copia un rango de elementos desde el vector auxiliar
 * de vuelta al vector principal.
 *
 * Transfiere los elementos ya ordenados entre los índices low y high desde
 * el arreglo temporal B hacia el arreglo A.
 *
 * @param std::vector<T>& A vector destino, std::vector<T>& B vector fuente,
 *        int low índice inicial, int high índice final
 * @return
 */

template <class T>
void Sorts<T>::copyArray(std::vector<T> &A, std::vector<T> &B, int low, int high) {
	for (int i = low; i <= high; i++) {
		A[i] = B[i];
	}
}

/**
 * mergeArray fusiona dos subarreglos ordenados adyacentes en uno solo ordenado.
 *
 * Toma dos mitades ordenadas dentro de A: [low..mid] y [mid+1..high], las
 * compara elemento por elemento usando el operador < y las guarda en orden
 * ascendente dentro del vector auxiliar B.
 *
 * @param std::vector<T>& A vector con las dos mitades ordenadas,
 *        std::vector<T>& B vector auxiliar destino,
 *        int low índice inicial, int mid índice medio, int high índice final
 * @return
 */

template <class T>
void Sorts<T>::mergeArray(std::vector<T> &A, std::vector<T> &B, int low, int mid, int high) {
	int i, j, k;

	i = low;
	j = mid + 1;
	k = low;

	while (i <= mid &&j <= high) {
		if (A[i] < A[j]) {
			B[k] = A[i];
			i++;
		} else {
			B[k] = A[j];
			j++;
		}
		k++;
	}
	if (i > mid) {
		for (; j <= high; j++) {
			B[k++] = A[j];
		}
	} else {
		for (; i <= mid; i++) {
			B[k++] = A[i];
		}
	}
}

/**
 * mergeSplit divide recursivamente el vector en dos mitades hasta llegar a
 * subarreglos de un solo elemento y luego los mezcla en orden.
 *
 * Calcula el punto medio, llama recursivamente sobre la mitad izquierda y
 * derecha, combina ambas mitades ordenadas con mergeArray() y actualiza A
 * mediante copyArray().
 *
 * @param std::vector<T>& A vector a ordenar, std::vector<T>& B vector auxiliar,
 *        int low índice inicial, int high índice final
 * @return
 */

template <class T>
void Sorts<T>::mergeSplit(std::vector<T> &A, std::vector<T> &B, int low, int high) {

	int mid;

	if ((high - low) < 1){
		return;
	}

	mid = (high + low) / 2;
	mergeSplit(A, B, low, mid);
	mergeSplit(A, B, mid + 1, high);
	mergeArray(A, B, low, mid, high);
	copyArray(A, B, low, high);

}

/**
 * mergeSort ordena un vector de tipo T en orden ascendente sin alterar el original.
 *
 * Crea una copia de trabajo del vector recibido y un vector auxiliar del mismo
 * tamaño, ejecuta mergeSplit() sobre todo el rango y retorna la copia ordenada.
 *
 * @param const std::vector<T>& source vector original a ordenar
 * @return std::vector<T> nuevo vector con los elementos ordenados de menor a mayor
 */

template <class T>
std::vector<T> Sorts<T>::mergeSort(const std::vector<T> &source) {
	std::vector<T> v(source);
	std::vector<T> tmp(v.size());

	mergeSplit(v, tmp, 0, v.size() - 1);

	return v;
}

#endif 

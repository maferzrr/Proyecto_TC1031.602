/*
 * Proyecto Junimo Crop Assistant — Árbol Binario de Búsqueda (BST)
 * 
 * María Fernanda Zetina Reyes 
 * 
 * Materia: TC1031 Programación de Estructuras de Datos y Algoritmos
 *          Fundamentales
 * 
 * En este archivo se definen las clases Node y BST para almacenar,
 * buscar y recorrer en orden alfabético los nombres de los cultivos.
 */

#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>

template <class T>
class BST;

/**
 * Node representa un nodo individual dentro del Árbol Binario de Búsqueda.
 * Almacena un dato genérico de tipo T y los apuntadores hacia sus subárboles
 * izquierdo (valores menores) y derecho (valores mayores).
 */

template <class T>
class Node {
private:
    T value;
    Node<T>* left;
    Node<T>* right;

public:

/**
     * Node inicializa un nuevo nodo hoja con el valor recibido.
     *
     * Asigna el dato al atributo value 
     *  inicializa ambos apuntadores hijos en nullptr.
     *
     * @param T val dato a almacenar en el nodo
     * @return
     */

    Node(T val) : value(val), left(nullptr), right(nullptr) {}

    friend class BST<T>;
};

/**
 * BST implementa un Árbol Binario de Búsqueda genérico.
 * Mantiene los elementos ordenados según su operador de comparación (< y >),
 * permitiendo inserciones y búsquedas, así como recorridos en orden
 * ascendente.
 */

template <class T>
class BST {
private:
    Node<T>* root;

    /**
     * addRecursive inserta recursivamente un nuevo valor en el subárbol indicado.
     *
     * Desciende comparando val contra node->value: va hacia la izquierda si es
     * menor o hacia la derecha si es mayor, hasta encontrar un apuntador nulo
     * donde crea el nuevo nodo hoja. Ignora valores duplicados.
     *
     * @param Node<T>* node apuntador al nodo actual del subárbol, T val dato a insertar
     * @return Node<T>* apuntador a la raíz del subárbol actualizado
     */

    Node<T>* addRecursive(Node<T>* node, T val) {
        if (node == nullptr) {
            return new Node<T>(val);
        }
        if (val < node->value) {
            node->left = addRecursive(node->left, val);
        } else if (val > node->value) {
            node->right = addRecursive(node->right, val);
        }
        return node;
    }

    /**
     * findRecursive busca recursivamente un valor dentro del subárbol indicado.
     *
     * Compara val contra el valor del nodo actual. Si coincide devuelve true,
     * de lo contrario desciende por el subárbol izquierdo o derecho hasta
     * encontrarlo o llegar a nullptr.
     *
     * @param Node<T>* node apuntador al nodo actual, T val dato a buscar
     * @return bool true si el dato existe en el árbol, false en caso contrario
     */

    bool findRecursive(Node<T>* node, T val) const {
        if (node == nullptr) {
            return false;
        }
        if (node->value == val) {
            return true;
        }
        if (val < node->value) {
            return findRecursive(node->left, val);
        }
        return findRecursive(node->right, val);
    }

    /**
     * clearRecursive libera recursivamente la memoria de todos los nodos del subárbol.
     *
     * Realiza un recorrido en postorden (izquierda, derecha, raíz) aplicando
     * delete a cada nodo para evitar fugas de memoria.
     *
     * @param Node<T>* node apuntador al nodo actual a liberar
     * @return
     */

    void clearRecursive(Node<T>* node) {
        if (node != nullptr) {
            clearRecursive(node->left);
            clearRecursive(node->right);
            delete node;
        }
    }

    /**
     * inorderRecursive imprime los elementos del subárbol en orden ascendente.
     *
     * Recorre el árbol en inorder (subárbol izquierdo, nodo actual, subárbol
     * derecho) desplegando cada valor separado por un espacio en consola.
     *
     * @param Node<T>* node apuntador al nodo actual del recorrido
     * @return
     */

    void inorderRecursive(Node<T>* node) const {
        if (node != nullptr) {
            inorderRecursive(node->left);
            std::cout << node->value << " ";
            inorderRecursive(node->right);
        }
    }

/**
     * BST construye un árbol binario de búsqueda vacío.
     *
     * Inicializa el apuntador raíz (root) en nullptr.
     *
     * @param
     * @return
     */

public:
    BST() : root(nullptr) {}

    /**
     * ~BST destructor que libera toda la memoria dinámica del árbol.
     *
     * Invoca a removeAll() para eliminar cada nodo creado y evitar fugas
     * de memoria al salir de ámbito.
     *
     * @param
     * @return
     */

    ~BST() {
        removeAll();
    }

    /**
     * empty verifica si el árbol no contiene elementos.
     *
     * Comprueba si el apuntador root apunta a nullptr.
     *
     * @param
     * @return bool true si el árbol está vacío, false si tiene al menos un nodo
     */

    bool empty() const {
        return root == nullptr;
    }

    /**
     * add inserta un nuevo valor en el árbol binario de búsqueda.
     *
     * Delega la inserción al método privado addRecursive() comenzando desde
     * la raíz y actualiza el apuntador root.
     *
     * @param T val dato a insertar en el árbol
     * @return
     */

    void add(T val) {
        root = addRecursive(root, val);
    }

    /**
     * find busca si un valor específico existe dentro del árbol.
     *
     * Delega la búsqueda al método privado findRecursive() partiendo desde
     * la raíz del árbol.
     *
     * @param T val dato a buscar
     * @return bool true si el elemento se encuentra en el árbol, false si no
     */

    bool find(T val) const {
        return findRecursive(root, val);
    }

    /**
     * removeAll elimina todos los nodos del árbol y lo reinicia a vacío.
     *
     * Llama a clearRecursive() sobre la raíz y restablece root en nullptr
     * para evitar apuntadores colgantes (dangling pointers).
     *
     * @param
     * @return
     */

    void removeAll() {
        clearRecursive(root);
        root = nullptr;
    }

    /**
     * printInorder despliega en consola todos los elementos ordenados de menor a mayor.
     *
     * Ejecuta el recorrido inorderRecursive() desde la raíz e imprime un salto
     * de línea al finalizar.
     *
     * @param
     * @return
     */

    void printInorder() const {
        inorderRecursive(root);
        std::cout << "\n";
    }
};

#endif
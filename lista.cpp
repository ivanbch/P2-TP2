#include "lista.h"
#include <iostream>

// --- Implementación de nodo ---
nodo::nodo(int v) {
    val = v;
    siguiente = nullptr;
}

int nodo::getVal() const {
    return val;
}

nodo* nodo::getSiguiente() const {
    return siguiente;
}

void nodo::setSiguiente(nodo* s) {
    siguiente = s;
}

std::ostream& operator<<(std::ostream& out, const nodo& n) {
    out << "Valor: " << n.getVal() << std::endl;
    return out;
}

// --- Implementación de lista ---
lista::lista() : frente(nullptr) {}

lista::lista(int val) {
    frente = new nodo(val);
}

lista::~lista() {
    while (!estaVacia()) {
        pop();
    }
}

nodo* lista::getFrente() const {
    return frente;
}

bool lista::estaVacia() const {
    return frente == nullptr;
}

void lista::insertarAlComienzo(int v) {
    nodo *nuevo = new nodo(v);
    nuevo->setSiguiente(frente);
    frente = nuevo;
}

void lista::insertarAlFinal(int v) {
    nodo *nuevo = new nodo(v);
    if (estaVacia()) {
        frente = nuevo;
    } else {
        nodo* actual = frente;
        while (actual->getSiguiente() != nullptr) {
            actual = actual->getSiguiente();
        }
        actual->setSiguiente(nuevo);
    }
}

void lista::borrarElemento(int v) {
    if (estaVacia()) {
        return;
    }

    if (frente->getVal() == v) {
        pop();
        return;
    }

    nodo *anterior = frente;
    while (anterior->getSiguiente() != nullptr && anterior->getSiguiente()->getVal() != v) {
        anterior = anterior->getSiguiente();
    }

    if (anterior->getSiguiente() != nullptr) {
        nodo* a_borrar = anterior->getSiguiente();
        anterior->setSiguiente(a_borrar->getSiguiente());
        delete a_borrar;
    }
}

void lista::mostrarLista() const {
    std::cout << "---------------------" << std::endl;
    nodo *aux = frente;
    while (aux != nullptr) {
        std::cout << *aux;
        aux = aux->getSiguiente();
    }
    std::cout << "---------------------" << std::endl;
}

void lista::insertarOrdenado(int v) {
    nodo *nuevo = new nodo(v);
    if (estaVacia() || frente->getVal() >= v) {
        nuevo->setSiguiente(frente);
        frente = nuevo;
    } else {
        nodo *actual = frente;
        while (actual->getSiguiente() != nullptr && actual->getSiguiente()->getVal() < v) {
            actual = actual->getSiguiente();
        }
        nuevo->setSiguiente(actual->getSiguiente());
        actual->setSiguiente(nuevo);
    }
}

void lista::push(int v) {
    insertarAlComienzo(v);
}

int lista::pop() {
    if (estaVacia()) {
        std::cerr << "Error: pop en lista vacia." << std::endl;
        return -999;
    }
    int v = frente->getVal();
    nodo *temp = frente;
    frente = frente->getSiguiente();
    delete temp;
    return v;
}

int lista::top() const {
    if (estaVacia()) {
        std::cerr << "Error: top en lista vacia." << std::endl;
        return -999;
    }
    return frente->getVal();
}

void lista::enqueue(int v) {
    insertarAlFinal(v);
}

int lista::dequeue() {
    return pop();
}
#ifndef LISTA_H
#define LISTA_H

#include <iostream>

class nodo {
private:
    int val;
    nodo *siguiente;
public:
    nodo(int v);
    int getVal() const;
    nodo *getSiguiente() const;
    void setSiguiente(nodo* s);
    friend std::ostream& operator<<(std::ostream& out, const nodo& n);
};

class lista {
private:
    nodo *frente;
public:
    lista();
    lista(int val);
    ~lista();

    nodo *getFrente() const;
    bool estaVacia() const;

    void insertarAlComienzo(int v);
    void insertarAlFinal(int v);
    void borrarElemento(int v);
    void mostrarLista() const;
    void insertarOrdenado(int v);

    void push(int v);
    int pop();
    int top() const;

    void enqueue(int v);
    int dequeue();
};

#endif // LISTA_H
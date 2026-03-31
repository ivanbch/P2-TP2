#include <iostream>
#include "lista.h"
using namespace std;

    
int main () { //pruebas varias
    lista l(2); 
    l.insertarAlComienzo(5); // 5 2
    l.insertarAlFinal(7); // 5 2 7
    l.insertarAlComienzo(8); // 8 5 2 7
    l.insertarAlComienzo(10); // 10 8 5 2 7
    l.insertarAlFinal(100); // 10 8 5 2 7 100
    l.mostrarLista();
    l.borrarElemento(2);
    l.mostrarLista();
    l.insertarOrdenado(1);
    l.insertarOrdenado(3);
    l.insertarOrdenado(7);
    l.insertarOrdenado(5);
    l.insertarOrdenado(4);
    l.insertarOrdenado(16);
    l.insertarOrdenado(6);
    l.push(5);
    l.push(6);
    l.push(7);
    l.push(21);
    l.mostrarLista();
    l.pop();
    l.top();
    l.enqueue(4);
    l.enqueue(6);
    l.enqueue(27);
    l.enqueue(98);
    l.mostrarLista();
    l.mostrarLista();
    
    return 0;
}
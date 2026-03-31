/*
Crear una clase que represente un intervalo de números reales. Un
intervalo tiene un extremo inferior y un extremo superior, y cada extremo
puede ser abierto o cerrado.El constructor de la clase debe recibir como parámetros los valores de los
extremos y sin son abiertos y cerrados.Además implementar las siguientes operaciones:Consultar los límites del intervalo y si son abiertos o cerradosConsultar si un número está contenido o no en el intervaloComparación de igualdad entre intervalosDeterminar si dos intervalos se superponen (hay uno o más números
que pertenecen a ambos intervalos)Determinar si un intervalo está contenido dentro de otro
*/

#include <iostream>
#include <iomanip>
using namespace std;

class Intervalo {
private:
    double numInferior;
    double numSuperior;
    bool infAbierto;   
    bool supAbierto;    //booleanos si son ab o cer

public:
    // constructor
    Intervalo(double inf, double sup, bool infAb = false, bool supAb = false) 
        : numInferior(inf), numSuperior(sup), infAbierto(infAb), supAbierto(supAb) {
    }

    // los getters
    double getnumInferior() const {
        return numInferior;
    }

    double getnumSuperior() const {
        return numSuperior;
    }

    bool getInfAbierto() const {
        return infAbierto;
    }

    bool getSupAbierto() const {
        return supAbierto;
    }

    void consultarLimite () const {
        cout << "Lim inf: " << numInferior << ", " << (infAbierto ? "abierto" : "cerrado") << endl;
        cout << "Lim sup: " << numSuperior << ", " << (supAbierto ? "abierto" : "cerrado") << endl;
    }

    // Consultar si un nro está en el intervalo
    bool contieneNro(double x) const {
        return (infAbierto ?  x > numInferior : x >= numInferior) && (supAbierto ? x < numSuperior : x <= numSuperior);
    }

    // Comparación de igualdad entre intervalos
    bool operator==(const Intervalo& otro) const {
        return numInferior == otro.getnumInferior() && numSuperior == otro.getnumSuperior() && infAbierto == otro.getInfAbierto() && supAbierto == otro.getSupAbierto();
    }

    bool operator!=(const Intervalo& otro) const {
      return !(*this == otro);
    }

    // Determinar si dos intervalos se superponen
   bool seSuperponen(const Intervalo& otro) const {
    bool resultado = true;
    // completamente separados
    if (numSuperior < otro.getnumInferior() || otro.getnumSuperior() < numInferior) {
        resultado = false;
    }
    
    //se tocan en un punto (por derecha)
    else if (numSuperior == otro.getnumInferior()) {
        resultado = !supAbierto && !otro.getInfAbierto();
    }
    // lo mismo por izq
    else if (numInferior == otro.getnumSuperior()) {
    resultado = !infAbierto && !otro.getSupAbierto();
    }
    return resultado;
}
    // si este intervalo está contenido dentro de otro (o sea del parámetro)
    bool estaContenidoEn(const Intervalo& otro) const {
        return (numInferior == otro.getnumInferior() ? !infAbierto && !otro.getInfAbierto() :
                numInferior > otro.getnumInferior()) && (numSuperior == otro.getnumSuperior() ? !supAbierto && !otro.getSupAbierto() :
                numSuperior < otro.getnumSuperior());
    }

    // imprimir el intervalo
    void mostrar() const {
        cout << (infAbierto ? "(" : "[") << numInferior << ", " << numSuperior 
             << (supAbierto ? ")" : "]");
    }
};

// Programa de prueba
int main() {
    float lInf, lSup, num;
    bool r1, r2;
    cout << "Ingrese limite inferior: " << endl;
    cin >> lInf;
    cout << "Abierto? " << endl; // marcar 0 es no
    cin >> r1;
    cout << "Ingrese limite superior: " << endl;
    cin >> lSup;
    cout << "Abierto? " << endl;
    cin >> r2;
    Intervalo i1 = Intervalo (lInf, lSup, r1, r2);
    cout << "Nro a consultar: " << endl;
    cin >> num;
    cout << (i1.contieneNro (num) ? "lo contiene" : "no lo contiene");
    return 0;
}
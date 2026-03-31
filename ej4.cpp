#include <iostream>
#include <string>

// pila para strings basado en el ej anterior
struct StringNode {
    std::string data;
    StringNode* next;

    StringNode(std::string val) : data(val), next(nullptr) {}
};

class StringStack {
private:
    StringNode* topNode;

public:
    StringStack() : topNode(nullptr) {}

    ~StringStack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(const std::string& val) {
        StringNode* newNode = new StringNode(val);
        newNode->next = topNode;
        topNode = newNode;
    }

    std::string pop() {
        if (isEmpty()) {
            return ""; // chequeo de seguridad, no deberia pasar
        }
        StringNode* temp = topNode;
        std::string val = temp->data;
        topNode = topNode->next;
        delete temp;
        return val;
    }

    std::string top() const {
        if (isEmpty()) {
            return "";
        }
        return topNode->data;
    }

    bool isEmpty() const {
        return topNode == nullptr;
    }

    void clear() {
        while (!isEmpty()) {
            pop();
        }
    }

    void print() const {
        if (isEmpty()) {
            std::cout << "(vacia)";
            return;
        }
        StringNode* current = topNode;
        while (current != nullptr) {
            std::cout << "  - " << current->data << std::endl;
            current = current->next;
        }
    }
};

// estado del navegador
StringStack pila_atras;
StringStack pila_adelante;
std::string barra_direcciones = "";

// funciones del navegador

void mostrar_estado() {
    std::cout << "\n----------------------------------------\n";
    std::cout << "Historial 'Atras':\n";
    pila_atras.print();
    std::cout << "\nURL Actual: " << (barra_direcciones.empty() ? "(vacia)" : barra_direcciones) << std::endl;
    std::cout << "\nHistorial 'Adelante':\n";
    pila_adelante.print();
    std::cout << "----------------------------------------\n\n";
}

void click_link(const std::string& url) {
    std::cout << ">> Navegando a: " << url << std::endl;
    if (!barra_direcciones.empty()) {
        pila_atras.push(barra_direcciones);
    }
    barra_direcciones = url;
    if (!pila_adelante.isEmpty()) {
        pila_adelante.clear();
    }
}

void click_atras() {
    std::cout << ">> Click en 'Atras'" << std::endl;
    if (pila_atras.isEmpty()) {
        std::cout << "!! No hay historial 'Atras' para mostrar." << std::endl;
        return;
    }
    pila_adelante.push(barra_direcciones);
    barra_direcciones = pila_atras.pop();
}

void click_adelante() {
    std::cout << ">> Click en 'Adelante'" << std::endl;
    if (pila_adelante.isEmpty()) {
        std::cout << "!! No hay historial 'Adelante' para mostrar." << std::endl;
        return;
    }
    pila_atras.push(barra_direcciones);
    barra_direcciones = pila_adelante.pop();
}


// main con pruebas
int main() {
    std::cout << "Iniciando simulador de navegador web..." << std::endl;
    mostrar_estado();

    // 1. navegamos a un par de paginas
    click_link("google.com");
    mostrar_estado();

    click_link("wikipedia.org");
    mostrar_estado();

    click_link("github.com");
    mostrar_estado();

    // 2. probamos ir para atras
    click_atras();
    mostrar_estado();

    click_atras();
    mostrar_estado();

    // 3. probamos ir para adelante
    click_adelante();
    mostrar_estado();

    // 4. nuevo link, se borra el historial "adelante"
    click_link("youtube.com");
    mostrar_estado();

    // 5. probamos ir adelante (no se puede)
    click_adelante();
    mostrar_estado();

    // 6. para atras hasta el principio
    click_atras();
    mostrar_estado();

    click_atras();
    mostrar_estado();

    click_atras();
    mostrar_estado();

    // 7. intentamos ir para atras otra vez (no se puede)
    click_atras();
    mostrar_estado();

    // 8. para adelante hasta el final
    click_adelante();
    mostrar_estado();
    
    click_adelante();
    mostrar_estado();

    click_adelante();
    mostrar_estado();

    std::cout << "Simulacion finalizada." << std::endl;

    return 0;
}

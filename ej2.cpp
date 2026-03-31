/*
Clases con Arreglos Estáticos - Agenda de Contactos
Agenda de contactos
Se desea crear agenda de contactos que implemente las siguientes
operaciones:Agregar un contacto nuevoEditar datos de un contacto existenteBorrar un contactoAcceder a los datos de un contacto (acceso de sólo lectura)Consultar la cantidad de contactosCada contacto tiene los siguientes datos:NombreApellidoNúmero de teléfonoDirección de mail
1. Crear una clase Contacto que contenga los datos de un contacto y
permita editarlos.Tener en cuenta que todos los datos son opcionales (pueden faltar o estar
vacíos), pero el nombre y apellido no pueden estar vacíos a la misma vez.Los métodos de la clase deben garantizar que los números de teléfono
sean válidos (pueden contener solamente dígitos y espacios, y pueden o no
empezar con el caracter '+').2. Definir operadores << y >> que permitan escribir un contacto a una
salida de texto y leer un contacto de una entrada de texto.Nota: El formato para escribir los datos lo pueden definir arbitrariamente,
pero los datos que se escriben con el operador << se tienen que poder leer
con el operador >>.3. Crear una clase AgendaDeContactos que implemente las operaciones del
principio del enunciado.4. Definir el operador << que escriba todos los contactos de la agenda a
una salida de texto, en orden alfabético.5. Definir el operador >> que lea contactos de una entrada de texto y los
agregue a una agenda. En caso de que se lea un contacto con
nombre y apellido existente, se debe actualizar el contacto existente;
en caso contrario se debe agregar un contacto nuevo.
*/

#include <iostream>
#include <string>
using namespace std;

class Contacto {
private:
    string nombre;
    string apellido;
    string telefono;
    string email;
    
public:
    Contacto() {
        nombre = "";
        apellido = "";
        telefono = "";
        email = "";

    }
    Contacto(string n, string a, string t = "", string e = "");
    bool setNombre(const string& n) {
        this->nombre = n;
        return true;

    }
    bool setApellido(const string& a) {
        if (this->nombre == "" && a == "") {
            return false;
        } else {
            this->apellido = a;
            return true;
        }
        
    };
    bool setTelefono(const string& t) {
        bool val = true;
        for (int i = 0; i < t.length() && val == true; i++) {
            if (i == 0) {
                if (t[i] != '+' && !isdigit(t[i]) && t[i] != ' ') {
                    val = false;
                }
            } else {
                if (!isdigit(t[i]) && t[i] != ' ') {
                    val = false;
                }
            } 
        }
        if (val == true) {
            this->telefono = t;
        } else {
            this->telefono = "";
        }
        return val;
    }
    bool setEmail(const string& e){
        this->email = e;
        return true;
    }
    string getNombre() const {
        return this->nombre;
    }
    string getApellido() const {
        return this->apellido;
    }
    string getTelefono() const {
        return this->telefono;
    }
    string getEmail() const {
        return this->email;
    };
    bool operadorMenor(const Contacto& otro) const;
    bool esMismo(const Contacto& otro) const;
};

ostream& operator<<(ostream& out, const Contacto& c) {
    out << c.getNombre() << endl;
    out << c.getApellido() << endl;
    out << c.getTelefono() << endl;
    out << c.getEmail() << endl;
    return out;
}
istream& operator>>(istream& in, Contacto& c) {
    string nom, ap, tel, em;
    cout << "Ingrese Nombre: ";
    getline (in,nom);
    cout << "Ingrese Apellido: ";
    getline (in,ap);
    cout << "Ingrese Telefono: ";
    getline (in,tel);
    cout << "Ingrese Email: ";
    getline (in,em);
    c.setNombre(nom);
    c.setApellido(ap);
    c.setTelefono(tel);
    c.setEmail(em);
    return in;
}

class AgendaDeContactos {
private:
    static const int MAX_CONTACTOS = 100;
    Contacto contactos[MAX_CONTACTOS];
    int cantidad;
    
public:
    AgendaDeContactos() {
        cantidad = 0; 
    }
    bool agregarContacto(const Contacto& c) {
        if (cantidad < MAX_CONTACTOS) {
            contactos[cantidad] = c;
            cantidad++;
            return true;
        } else {
            return false;
        }
        
    }
    bool editarContacto(const string& nombre, const string& apellido, const Contacto& nuevo);
    bool borrarContacto(const string& nombre, const string& apellido);
    Contacto* obtenerContacto(const string& nombre, const string& apellido) {
        Contacto* resul = nullptr;
        for (int i = 0; i < cantidad; i++) {
            if (contactos[i].getNombre() == nombre && contactos[i].getApellido() == apellido) {
                resul = &contactos[i];
            }
        }
        return resul;
    }
    int getCantidad() const;
    friend ostream& operator<<(ostream& out, AgendaDeContactos& agenda);
    friend istream& operator>>(istream& in, AgendaDeContactos& agenda);
};

ostream& operator<<(ostream& out, AgendaDeContactos& agenda) {
    for (int i = 0; i < agenda.cantidad-1; i++) {
        for (int j = 0; j < agenda.cantidad-1-i; j++) {
            if (agenda.contactos[j].getApellido() > agenda.contactos[j+1].getApellido()) {
                Contacto aux = agenda.contactos[j];
                agenda.contactos[j] = agenda.contactos[j+1];
                agenda.contactos[j+1] = aux;
            }
        }
    }
    cout << endl << "----AGENDA-----" << endl;
    for (int i = 0; i < agenda.cantidad; i++) {
        out << "Apellido: " << agenda.contactos[i].getApellido() << endl;
        out << "Nombre: " << agenda.contactos[i].getNombre() << endl;
        out << "Tel. " << agenda.contactos[i].getTelefono() << endl;
        out << "Correo: " << agenda.contactos[i].getEmail() << endl;
    }
    return out;
}

istream& operator>>(istream& in, AgendaDeContactos& agenda) {
    Contacto tempContacto;
    cout << "--- Ingrese contactos para la agenda ---" << endl;
    cout << "Cada contacto debe tener 4 lineas: Nombre, Apellido, Telefono, Email" << endl;
    cout << "---------------------------------------" << endl;
    while (in >> tempContacto) { 
        Contacto* contactoExistente = agenda.obtenerContacto(tempContacto.getApellido(), tempContacto.getNombre());
        if (contactoExistente != nullptr) { //actualiza
            *contactoExistente = tempContacto; 
        } else {
            agenda.agregarContacto(tempContacto); //agrega
        }
    }
    return in;
}

int main() {
    AgendaDeContactos a = AgendaDeContactos();
    cin >> a;
    cout << a;
    return 0;
}

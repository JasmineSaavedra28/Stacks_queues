#include <iostream>
#include <string>

using namespace std;

// ============================================
// ESTRUCTURA DEL CLIENTE
// ============================================
struct Cliente {
    string nombre;
    string telefono;
    int numero_turno;
};

// ============================================
// NODO DE LA COLA
// ============================================
struct Nodo {
    Cliente cliente;
    Nodo* next;
    
    Nodo(Cliente c) : cliente(c), next(nullptr) {}
};

// ============================================
// CLASE COLA (FIFO - Implementación Manual)
// ============================================
class ColaTurnos {
private:
    Nodo* front;   // Punta (primero en entrar)
    Nodo* rear;    // Cola (último en entrar)
    int contador;

public:
    ColaTurnos() : front(nullptr), rear(nullptr), contador(0) {}

    ~ColaTurnos() {
        while (!isEmpty()) {
            dequeue();
        }
    }

    // Verificar si está vacía - O(1)
    bool isEmpty() {
        return front == nullptr;
    }

    // Cantidad de clientes - O(1)
    int size() {
        return contador;
    }

    // ENQUEUE: Registrar cliente al final - O(1)
    void enqueue(Cliente c) {
        c.numero_turno = ++contador;
        Nodo* nuevo = new Nodo(c);
        
        if (isEmpty()) {
            front = rear = nuevo;
        } else {
            rear->next = nuevo;
            rear = nuevo;
        }
        
        cout << "Cliente '" << c.nombre << "' registrado. Turno #" << c.numero_turno << endl;
    }

    // DEQUEUE: Atender al próximo cliente (sacar del frente) - O(1)
    void dequeue() {
        if (isEmpty()) {
            cout << "No hay clientes en espera." << endl;
            return;
        }
        
        Nodo* atendido = front;
        cout << "Próximo cliente: " << atendido->cliente.nombre 
             << " (Turno #" << atendido->cliente.numero_turno 
             << ") -> Pase al Box Nro " << (atendido->cliente.numero_turno % 3) + 1 << endl;
        
        front = front->next;
        if (front == nullptr) {
            rear = nullptr; // La cola quedó vacía
        }
        
        delete atendido;
    }

    // FIRST EL: Ver quién es el siguiente sin sacarlo - O(1)
    void verProximo() {
        if (isEmpty()) {
            cout << "No hay clientes en espera." << endl;
            return;
        }
        
        cout << "Siguiente en atender: " << front->cliente.nombre 
             << " (Turno #" << front->cliente.numero_turno << ")" << endl;
    }

    // LISTAR: Mostrar todos los clientes en orden de llegada - O(N)
    void listar() {
        if (isEmpty()) {
            cout << "No hay clientes en espera." << endl;
            return;
        }
        
        cout << "\n--- Cola de Espera ---" << endl;
        Nodo* tmp = front;
        int pos = 1;
        while (tmp != nullptr) {
            cout << pos << ". " << tmp->cliente.nombre 
                 << " | Tel: " << tmp->cliente.telefono 
                 << " | Turno #" << tmp->cliente.numero_turno << endl;
            tmp = tmp->next;
            pos++;
        }
        cout << "Total en espera: " << size() << endl;
    }
};

// ============================================
// MENÚ PRINCIPAL
// ============================================

int main() {
    ColaTurnos cola;
    int opcion = 0;

    while (true) {
        cout << "\n=== SISTEMA DE TURNOS (COLA MANUAL) ===" << endl;
        cout << "1 - Registrar cliente (Enqueue)" << endl;
        cout << "2 - Llamar próximo cliente (Dequeue)" << endl;
        cout << "3 - Ver siguiente en espera (FirstEl)" << endl;
        cout << "4 - Listar todos los clientes" << endl;
        cout << "0 - Salir" << endl;
        cout << "Elegí una opción: ";

        if (!(cin >> opcion)) {
            cout << "Ingresá un número válido." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (opcion == 0) {
            cout << "Saliendo..." << endl;
            break;
        }

        switch (opcion) {
            case 1: {
                Cliente c;
                cout << "Nombre del cliente: ";
                cin.ignore();
                getline(cin, c.nombre);
                cout << "Teléfono: ";
                getline(cin, c.telefono);
                cola.enqueue(c);
                break;
            }
            case 2:
                cola.dequeue();
                break;
            case 3:
                cola.verProximo();
                break;
            case 4:
                cola.listar();
                break;
            default:
                cout << "Opción inválida." << endl;
                break;
        }
    }

    return 0;
}
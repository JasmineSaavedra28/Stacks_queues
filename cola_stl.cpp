#include <iostream>
#include <string>
#include <queue>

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
// CLASE SISTEMA DE TURNOS (Usando STL queue)
// ============================================
class SistemaTurnosSTL {
private:
    queue<Cliente> colaTurnos;    // std::queue ya implementa FIFO internamente
    int contador;

public:
    SistemaTurnosSTL() : contador(0) {}

    // Verificar si está vacía - O(1)
    bool isEmpty() {
        return colaTurnos.empty();
    }

    // Cantidad de clientes - O(1)
    int size() {
        return colaTurnos.size();
    }

    // ENQUEUE: push() agrega al final - O(1)
    void registrar(Cliente c) {
        c.numero_turno = ++contador;
        colaTurnos.push(c);
        cout << "Cliente '" << c.nombre << "' registrado. Turno #" << c.numero_turno << endl;
    }

    // DEQUEUE: front() + pop() atiende al primero - O(1)
    void llamarProximo() {
        if (isEmpty()) {
            cout << "No hay clientes en espera." << endl;
            return;
        }
        
        Cliente atendido = colaTurnos.front();  // Leer el primero
        colaTurnos.pop();                        // Eliminar el primero
        
        cout << "Próximo cliente: " << atendido.nombre 
             << " (Turno #" << atendido.numero_turno 
             << ") -> Pase al Box Nro " << (atendido.numero_turno % 3) + 1 << endl;
    }

    // FIRST EL: front() solo lee, no elimina - O(1)
    void verProximo() {
        if (isEmpty()) {
            cout << "No hay clientes en espera." << endl;
            return;
        }
        
        cout << "⏳ Siguiente en atender: " << colaTurnos.front().nombre 
             << " (Turno #" << colaTurnos.front().numero_turno << ")" << endl;
    }

    // LISTAR: std::queue NO permite iterar directamente.
    // Truco: Sacar todos, mostrar y volver a meter. O(N)
    void listar() {
        if (isEmpty()) {
            cout << "No hay clientes en espera." << endl;
            return;
        }
        
        cout << "\n--- Cola de Espera (STL) ---" << endl;
        int pos = 1;
        int total = colaTurnos.size();
        
        // Sacamos y volvemos a meter para poder recorrerla
        for (int i = 0; i < total; i++) {
            Cliente c = colaTurnos.front();
            colaTurnos.pop();
            
            cout << pos << ". " << c.nombre 
                 << " | Tel: " << c.telefono 
                 << " | Turno #" << c.numero_turno << endl;
            
            colaTurnos.push(c); // Reinsertar al final
            pos++;
        }
        cout << "Total en espera: " << total << endl;
    }
};

// ============================================
// MENÚ PRINCIPAL
// ============================================

int main() {
    SistemaTurnosSTL sistema;
    int opcion = 0;

    while (true) {
        cout << "\n=== SISTEMA DE TURNOS (STL queue) ===" << endl;
        cout << "1 - Registrar cliente (push)" << endl;
        cout << "2 - Llamar próximo cliente (front + pop)" << endl;
        cout << "3 - Ver siguiente en espera (front)" << endl;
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
                sistema.registrar(c);
                break;
            }
            case 2:
                sistema.llamarProximo();
                break;
            case 3:
                sistema.verProximo();
                break;
            case 4:
                sistema.listar();
                break;
            default:
                cout << "Opción inválida." << endl;
                break;
        }
    }

    return 0;
}
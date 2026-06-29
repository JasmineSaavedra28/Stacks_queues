#include <iostream>
#include <string>
#include <stack>

using namespace std;

// ============================================
// ESTRUCTURA DE UNA LLAMADA
// ============================================
struct Llamada {
    string numero;
    string nombre_contacto;
    string fecha_hora;
};

// ============================================
// CLASE HISTORIAL DE LLAMADAS (Usando STL stack)
// ============================================
class HistorialLlamadas {
private:
    stack<Llamada> historial;

public:
    // PUSH: Agregar llamada al historial - O(1)
    void agregarLlamada() {
        Llamada llamada;
        cout << "Número telefónico: ";
        cin.ignore();
        getline(cin, llamada.numero);
        cout << "Nombre del contacto (o 'Desconocido'): ";
        getline(cin, llamada.nombre_contacto);
        cout << "Fecha y hora (ej: 29/06/2026 14:30): ";
        getline(cin, llamada.fecha_hora);
        
        historial.push(llamada);
        cout << "📞 Llamada a " << llamada.nombre_contacto 
             << " (" << llamada.numero << ") guardada en el historial." << endl;
    }

    // GET TOP: Ver la última llamada sin eliminarla - O(1)
    void verUltima() {
        if (historial.empty()) {
            cout << "El historial está vacío." << endl;
            return;
        }
        
        Llamada top = historial.top();
        cout << "Última llamada: " << top.nombre_contacto 
             << " | Tel: " << top.numero 
             << " | " << top.fecha_hora << endl;
    }

    // POP: Botón "Back" - Retroceder eliminando la más reciente - O(1)
    void botonBack() {
        if (historial.empty()) {
            cout << "No hay más llamadas en el historial." << endl;
            return;
        }
        
        Llamada eliminada = historial.top();
        historial.pop();
        
        cout << "⬅Eliminado del historial: " << eliminada.nombre_contacto 
             << " (" << eliminada.numero << ")" << endl;
        
        // Mostrar la nueva "top" después de retroceder
        if (!historial.empty()) {
            Llamada actual = historial.top();
            cout << "Ahora estás viendo: " << actual.nombre_contacto 
                 << " | Tel: " << actual.numero 
                 << " | " << actual.fecha_hora << endl;
        } else {
            cout << "El historial quedó vacío." << endl;
        }
    }

    // LISTAR TODO: Mostrar historial completo
    // Truco: Sacar todo a una pila auxiliar y volver a meter. O(N)
    void listarHistorial() {
        if (historial.empty()) {
            cout << "El historial está vacío." << endl;
            return;
        }
        
        cout << "\n--- Historial de Llamadas (más reciente arriba) ---" << endl;
        stack<Llamada> auxiliar;
        int pos = 1;
        
        // Sacar todo de la pila original
        while (!historial.empty()) {
            Llamada llamada = historial.top();
            historial.pop();
            
            cout << pos << ". " << llamada.nombre_contacto 
                 << " | Tel: " << llamada.numero 
                 << " | " << llamada.fecha_hora << endl;
            
            auxiliar.push(llamada); // Guardar en auxiliar
            pos++;
        }
        
        // Devolver todo a la pila original (en el orden correcto)
        while (!auxiliar.empty()) {
            historial.push(auxiliar.top());
            auxiliar.pop();
        }
        
        cout << "Total de llamadas: " << pos - 1 << endl;
    }
};

// ============================================
// MENÚ PRINCIPAL
// ============================================

int main() {
    HistorialLlamadas historial;
    int opcion = 0;

    while (true) {
        cout << "\n=== HISTORIAL DE LLAMADAS (PILA - LIFO) ===" << endl;
        cout << "1 - Registrar nueva llamada (Push)" << endl;
        cout << "2 - Ver última llamada (Top)" << endl;
        cout << "3 - Botón Atrás (Pop)" << endl;
        cout << "4 - Listar todo el historial" << endl;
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
            case 1:
                historial.agregarLlamada();
                break;
            case 2:
                historial.verUltima();
                break;
            case 3:
                historial.botonBack();
                break;
            case 4:
                historial.listarHistorial();
                break;
            default:
                cout << "Opción inválida." << endl;
                break;
        }
    }

    return 0;
}
# Trabajos Prácticos: Colas y Pilas en C++

## Descripción del TP
Este repositorio contiene tres aplicaciones de consola en C++ que ilustran el uso de colas y pilas para resolver casos prácticos de estructuras de datos:

1. `cola_manual.cpp`
   - Implementa una cola manual usando nodos enlazados.
   - Simula un sistema de turnos para atención de clientes, donde los clientes se registran, se listan en orden de llegada y se llama al próximo cliente.

2. `cola_stl.cpp`
   - Implementa la misma lógica de turnos, pero usando `std::queue` de la STL.
   - Demuestra cómo usar la estructura de cola incluida en C++ para manejar un flujo FIFO.

3. `pila_historial.cpp`
   - Implementa un historial de llamadas usando `std::stack` de la STL.
   - Simula un botón "Atrás" que recorre las llamadas desde la más reciente a la más antigua (LIFO).

## Marco Práctico

### 1. Sistema de Turnos con Cola Manual
Un negocio necesita gestionar la atención a sus clientes. Los clientes llegan a un box de atención y se atienden según su orden de llegada. La aplicación registra los clientes, muestra la lista en orden de llegada y llama al próximo cliente indicando el número de box.

### 2. Sistema de Turnos con STL `std::queue`
La misma necesidad del punto 1, pero implementada usando la lista de cola de la STL.

### 3. Historial de Llamadas con Pila
Una empresa necesita un historial de llamadas. La aplicación guarda los números telefónicos y permite recorrer el historial como si fuera un botón "Atrás" de un navegador, mostrando primero las llamadas más recientes.

## Conceptos clave

### ¿Por qué Cola (FIFO) para Turnos?
- Los clientes llegan y se atienden en el mismo orden.
- El primero que llega es el primero que se atiende.
- Esto es exactamente el comportamiento de una cola (FIFO: First In, First Out).

### ¿Por qué Pila (LIFO) para Historial?
- El botón "Atrás" del navegador o historial muestra lo más reciente primero.
- El último número que se ingresó es el primero que se retira al retroceder.
- Esto es exactamente el comportamiento de una pila (LIFO: Last In, First Out).

### Limitación de `std::queue` y `std::stack`
- `std::queue` y `std::stack` no permiten iterar directamente porque no exponen `begin()` ni `end()`.
- Para listar todos los elementos se debe usar un truco: vaciar la estructura en una auxiliar, mostrar los elementos y volver a insertarlos.
- Esta operación es O(N) y conserva el orden correcto.

## Compilación

Ejecuta los siguientes comandos en PowerShell o en una terminal compatible con g++:

```powershell
g++ -std=c++17 -O2 cola_manual.cpp -o cola_manual.exe
g++ -std=c++17 -O2 cola_stl.cpp -o cola_stl.exe
g++ -std=c++17 -O2 pila_historial.cpp -o pila_historial.exe
```

## Ejecución

```powershell
.\cola_manual.exe
.\cola_stl.exe
.\pila_historial.exe
```

## Uso general

Cada programa muestra un menú de opciones en la consola:
- Registrar un cliente o llamada.
- Llamar/mostrar el próximo elemento.
- Listar todos los elementos.
- Salir.

---


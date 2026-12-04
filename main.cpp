#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// ==========================================
// Entidad principal: Contacto
// ==========================================
struct Contacto {
    string nombre;
    string telefono;
    string correo;
};

// ==========================================
// 1. Arreglo Dinamico desde cero (ArrayList)
// Almacenamiento principal de contactos
// ==========================================
class ArregloDinamicoContactos {
private:
    Contacto* datos;
    int tamano;
    int capacidad;

    void redimensionar(int nuevaCapacidad) {
        Contacto* nuevoArreglo = new Contacto[nuevaCapacidad];
        for (int i = 0; i < tamano; ++i) {
            nuevoArreglo[i] = datos[i];
        }
        delete[] datos;
        datos = nuevoArreglo;
        capacidad = nuevaCapacidad;
    }

public:
    ArregloDinamicoContactos(int capInicial = 4) {
        capacidad = (capInicial > 0) ? capInicial : 4;
        tamano = 0;
        datos = new Contacto[capacidad];
    }

    ~ArregloDinamicoContactos() {
        delete[] datos;
    }

    int getTamano() const { return tamano; }
    int getCapacidad() const { return capacidad; }

    Contacto obtener(int indice) const {
        return datos[indice];
    }

    void establecer(int indice, const Contacto& c) {
        if (indice >= 0 && indice < tamano) {
            datos[indice] = c;
        }
    }

    void agregar(const Contacto& c) {
        if (tamano == capacidad) {
            redimensionar(capacidad * 2);
        }
        datos[tamano++] = c;
    }

    bool eliminarPorIndice(int indice, Contacto& eliminado) {
        if (indice < 0 || indice >= tamano) return false;
        eliminado = datos[indice];
        for (int i = indice; i < tamano - 1; ++i) {
            datos[i] = datos[i + 1];
        }
        tamano--;
        return true;
    }

    // Ordenamiento propio: Bubble Sort por nombre o telefono
    void ordenar(bool porNombre = true) {
        for (int i = 0; i < tamano - 1; ++i) {
            for (int j = 0; j < tamano - i - 1; ++j) {
                bool intercambiar = false;
                if (porNombre) {
                    if (datos[j].nombre > datos[j + 1].nombre) intercambiar = true;
                } else {
                    if (datos[j].telefono > datos[j + 1].telefono) intercambiar = true;
                }
                if (intercambiar) {
                    Contacto temp = datos[j];
                    datos[j] = datos[j + 1];
                    datos[j + 1] = temp;
                }
            }
        }
    }

    // Algoritmo de busqueda 1: Busqueda secuencial
    int buscarSecuencial(const string& clave, bool porNombre = true) const {
        for (int i = 0; i < tamano; ++i) {
            if (porNombre && datos[i].nombre == clave) return i;
            if (!porNombre && datos[i].telefono == clave) return i;
        }
        return -1;
    }

    // Algoritmo de busqueda 2: Busqueda binaria (requiere arreglo ordenado previamente)
    int buscarBinaria(const string& clave, bool porNombre = true) const {
        int izquierda = 0;
        int derecha = tamano - 1;
        while (izquierda <= derecha) {
            int medio = izquierda + (derecha - izquierda) / 2;
            string actual = porNombre ? datos[medio].nombre : datos[medio].telefono;
            if (actual == clave) return medio;
            if (actual < clave) izquierda = medio + 1;
            else derecha = medio - 1;
        }
        return -1;
    }
};

// ==========================================
// 2. Lista Enlazada Simple desde cero
// Utilizada para simular/gestionar eliminacion de contactos
// ==========================================
struct NodoLista {
    Contacto dato;
    NodoLista* siguiente;
    NodoLista(const Contacto& c) : dato(c), siguiente(nullptr) {}
};

class ListaEnlazadaEliminacion {
private:
    NodoLista* cabeza;

public:
    ListaEnlazadaEliminacion() : cabeza(nullptr) {}

    ~ListaEnlazadaEliminacion() {
        limpiar();
    }

    void insertar(const Contacto& c) {
        NodoLista* nuevo = new NodoLista(c);
        nuevo->siguiente = cabeza;
        cabeza = nuevo;
    }

    bool eliminarPorNombre(const string& nombre, Contacto& extraido) {
        NodoLista* actual = cabeza;
        NodoLista* anterior = nullptr;
        while (actual != nullptr) {
            if (actual->dato.nombre == nombre) {
                extraido = actual->dato;
                if (anterior == nullptr) {
                    cabeza = actual->siguiente;
                } else {
                    anterior->siguiente = actual->siguiente;
                }
                delete actual;
                return true;
            }
            anterior = actual;
            actual = actual->siguiente;
        }
        return false;
    }

    bool estaVacia() const { return cabeza == nullptr; }

    void mostrar() const {
        if (cabeza == nullptr) {
            cout << "  (Lista enlazada de eliminacion vacia)\n";
            return;
        }
        NodoLista* actual = cabeza;
        int idx = 1;
        while (actual != nullptr) {
            cout << "  [" << idx++ << "] " << actual->dato.nombre
                 << " | Tel: " << actual->dato.telefono
                 << " | Correo: " << actual->dato.correo << "\n";
            actual = actual->siguiente;
        }
    }

    void limpiar() {
        while (cabeza != nullptr) {
            NodoLista* temp = cabeza;
            cabeza = cabeza->siguiente;
            delete temp;
        }
    }
};

// ==========================================
// 3. Pila desde cero (LIFO)
// Historial de operaciones (agregar / eliminar)
// ==========================================
struct NodoPila {
    string operacion;
    NodoPila* siguiente;
    NodoPila(const string& op) : operacion(op), siguiente(nullptr) {}
};

class PilaHistorial {
private:
    NodoPila* tope;

public:
    PilaHistorial() : tope(nullptr) {}

    ~PilaHistorial() {
        while (!estaVacia()) {
            pop();
        }
    }

    void push(const string& op) {
        NodoPila* nuevo = new NodoPila(op);
        nuevo->siguiente = tope;
        tope = nuevo;
    }

    bool pop() {
        if (estaVacia()) return false;
        NodoPila* temp = tope;
        tope = tope->siguiente;
        delete temp;
        return true;
    }

    bool estaVacia() const { return tope == nullptr; }

    void mostrarOrdenInverso() const {
        if (estaVacia()) {
            cout << "  (No hay operaciones registradas en el historial)\n";
            return;
        }
        NodoPila* actual = tope;
        int n = 1;
        while (actual != nullptr) {
            cout << "  " << n++ << ". " << actual->operacion << "\n";
            actual = actual->siguiente;
        }
    }
};

// ==========================================
// 4. Cola desde cero (FIFO)
// Contactos pendientes de agregar al arreglo principal
// ==========================================
struct NodoCola {
    Contacto dato;
    NodoCola* siguiente;
    NodoCola(const Contacto& c) : dato(c), siguiente(nullptr) {}
};

class ColaPendientes {
private:
    NodoCola* frente;
    NodoCola* fondo;

public:
    ColaPendientes() : frente(nullptr), fondo(nullptr) {}

    ~ColaPendientes() {
        Contacto dummy;
        while (!estaVacia()) {
            desencolar(dummy);
        }
    }

    void encolar(const Contacto& c) {
        NodoCola* nuevo = new NodoCola(c);
        if (estaVacia()) {
            frente = fondo = nuevo;
        } else {
            fondo->siguiente = nuevo;
            fondo = nuevo;
        }
    }

    bool desencolar(Contacto& sacado) {
        if (estaVacia()) return false;
        NodoCola* temp = frente;
        sacado = temp->dato;
        frente = frente->siguiente;
        if (frente == nullptr) {
            fondo = nullptr;
        }
        delete temp;
        return true;
    }

    bool estaVacia() const { return frente == nullptr; }

    void mostrar() const {
        if (estaVacia()) {
            cout << "  (No hay contactos pendientes en la cola)\n";
            return;
        }
        NodoCola* actual = frente;
        int idx = 1;
        while (actual != nullptr) {
            cout << "  [" << idx++ << "] " << actual->dato.nombre
                 << " | Tel: " << actual->dato.telefono
                 << " | Correo: " << actual->dato.correo << "\n";
            actual = actual->siguiente;
        }
    }
};

// ==========================================
// 5. Arbol Binario de Busqueda (BST) desde cero
// Organizado por nombre con recorridos inorden y preorden
// ==========================================
struct NodoBST {
    Contacto dato;
    NodoBST* izq;
    NodoBST* der;
    NodoBST(const Contacto& c) : dato(c), izq(nullptr), der(nullptr) {}
};

class ArbolContactosBST {
private:
    NodoBST* raiz;

    NodoBST* insertarRec(NodoBST* nodo, const Contacto& c) {
        if (nodo == nullptr) {
            return new NodoBST(c);
        }
        if (c.nombre < nodo->dato.nombre) {
            nodo->izq = insertarRec(nodo->izq, c);
        } else {
            nodo->der = insertarRec(nodo->der, c);
        }
        return nodo;
    }

    void inordenRec(NodoBST* nodo) const {
        if (nodo == nullptr) return;
        inordenRec(nodo->izq);
        cout << "  - " << nodo->dato.nombre << " (" << nodo->dato.telefono << " | " << nodo->dato.correo << ")\n";
        inordenRec(nodo->der);
    }

    void preordenRec(NodoBST* nodo) const {
        if (nodo == nullptr) return;
        cout << "  - " << nodo->dato.nombre << " (" << nodo->dato.telefono << " | " << nodo->dato.correo << ")\n";
        preordenRec(nodo->izq);
        preordenRec(nodo->der);
    }

    void destruirRec(NodoBST* nodo) {
        if (nodo == nullptr) return;
        destruirRec(nodo->izq);
        destruirRec(nodo->der);
        delete nodo;
    }

public:
    ArbolContactosBST() : raiz(nullptr) {}

    ~ArbolContactosBST() {
        destruirRec(raiz);
    }

    void insertar(const Contacto& c) {
        raiz = insertarRec(raiz, c);
    }

    void reconstruirDesdeArreglo(const ArregloDinamicoContactos& arr) {
        destruirRec(raiz);
        raiz = nullptr;
        for (int i = 0; i < arr.getTamano(); ++i) {
            insertar(arr.obtener(i));
        }
    }

    bool estaVacio() const { return raiz == nullptr; }

    void mostrarInorden() const {
        if (raiz == nullptr) {
            cout << "  (Arbol vacio)\n";
            return;
        }
        inordenRec(raiz);
    }

    void mostrarPreorden() const {
        if (raiz == nullptr) {
            cout << "  (Arbol vacio)\n";
            return;
        }
        preordenRec(raiz);
    }
};

// ==========================================
// Funciones auxiliares de interfaz y validacion
// ==========================================
bool correoValido(const string& correo) {
    size_t arroba = correo.find('@');
    if (arroba == string::npos || arroba == 0) return false;
    size_t punto = correo.find('.', arroba);
    return (punto != string::npos && punto < correo.size() - 1);
}

Contacto solicitarContactoPorConsola() {
    Contacto c;
    cin.ignore();
    while (true) {
        cout << "Nombre completo: ";
        getline(cin, c.nombre);
        if (!c.nombre.empty()) break;
        cout << "Error: el nombre no puede estar vacio.\n";
    }
    while (true) {
        cout << "Telefono: ";
        getline(cin, c.telefono);
        if (!c.telefono.empty()) break;
        cout << "Error: el telefono no puede estar vacio.\n";
    }
    while (true) {
        cout << "Correo electronico: ";
        getline(cin, c.correo);
        if (correoValido(c.correo)) break;
        cout << "Error: ingrese un correo valido (ej. usuario@dominio.com).\n";
    }
    return c;
}

void imprimirContacto(int idx, const Contacto& c) {
    cout << "  [" << idx << "] Nombre: " << c.nombre
         << " | Tel: " << c.telefono
         << " | Correo: " << c.correo << "\n";
}

void mostrarMenu() {
    cout << "\n======================================================\n";
    cout << "   GESTOR DE AGENDA DE CONTACTOS (ISB-08 - UISIL)      \n";
    cout << "======================================================\n";
    cout << "1. Agregar contacto directo al arreglo principal\n";
    cout << "2. Listar contactos (con ordenamiento)\n";
    cout << "3. Buscar contacto (Secuencial / Binaria)\n";
    cout << "4. Eliminar contacto (via Lista Enlazada)\n";
    cout << "5. Ver historial de operaciones (Pila LIFO)\n";
    cout << "6. Encolar contacto pendiente (Cola FIFO)\n";
    cout << "7. Transferir contactos pendientes al arreglo principal\n";
    cout << "8. Ver arbol binario de busqueda (Inorden / Preorden)\n";
    cout << "0. Salir\n";
    cout << "Seleccione una opcion: ";
}

int main() {
    ArregloDinamicoContactos agendaPrincipal(4);
    ListaEnlazadaEliminacion listaEliminacion;
    PilaHistorial historial;
    ColaPendientes colaPendientes;
    ArbolContactosBST arbolContactos;

    int opcion = -1;
    do {
        mostrarMenu();
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida. Ingrese un numero.\n";
            continue;
        }

        switch (opcion) {
            case 1: {
                Contacto nuevo = solicitarContactoPorConsola();
                agendaPrincipal.agregar(nuevo);
                arbolContactos.insertar(nuevo);
                historial.push("AGREGAR contacto directo: " + nuevo.nombre);
                cout << "Contacto agregado correctamente.\n";
                break;
            }
            case 2: {
                if (agendaPrincipal.getTamano() == 0) {
                    cout << "No hay contactos registrados en el arreglo principal.\n";
                    break;
                }
                int criterio = 1;
                cout << "Ordenar por: 1) Nombre  2) Telefono: ";
                cin >> criterio;
                bool porNombre = (criterio != 2);
                agendaPrincipal.ordenar(porNombre);
                arbolContactos.reconstruirDesdeArreglo(agendaPrincipal);
                cout << "\n--- Contactos ordenados por " << (porNombre ? "Nombre" : "Telefono") << " ---\n";
                for (int i = 0; i < agendaPrincipal.getTamano(); ++i) {
                    imprimirContacto(i + 1, agendaPrincipal.obtener(i));
                }
                break;
            }
            case 3: {
                if (agendaPrincipal.getTamano() == 0) {
                    cout << "No hay contactos para buscar.\n";
                    break;
                }
                int metodo = 1, campo = 1;
                cout << "Metodo de busqueda: 1) Secuencial  2) Binaria: ";
                cin >> metodo;
                cout << "Buscar por: 1) Nombre  2) Telefono: ";
                cin >> campo;
                bool porNombre = (campo != 2);
                cin.ignore();
                string clave;
                cout << "Ingrese el " << (porNombre ? "nombre" : "telefono") << " a buscar: ";
                getline(cin, clave);

                int pos = -1;
                if (metodo == 2) {
                    agendaPrincipal.ordenar(porNombre);
                    pos = agendaPrincipal.buscarBinaria(clave, porNombre);
                } else {
                    pos = agendaPrincipal.buscarSecuencial(clave, porNombre);
                }

                if (pos != -1) {
                    cout << "Contacto encontrado:\n";
                    imprimirContacto(pos + 1, agendaPrincipal.obtener(pos));
                } else {
                    cout << "No se encontro ningun contacto con ese criterio.\n";
                }
                break;
            }
            case 4: {
                if (agendaPrincipal.getTamano() == 0) {
                    cout << "No hay contactos registrados para eliminar.\n";
                    break;
                }
                cout << "\n--- Contactos disponibles ---\n";
                for (int i = 0; i < agendaPrincipal.getTamano(); ++i) {
                    imprimirContacto(i + 1, agendaPrincipal.obtener(i));
                    listaEliminacion.insertar(agendaPrincipal.obtener(i));
                }
                cin.ignore();
                string nombreEliminar;
                cout << "Ingrese el nombre exacto del contacto a eliminar: ";
                getline(cin, nombreEliminar);

                Contacto extraidoLista;
                if (listaEliminacion.eliminarPorNombre(nombreEliminar, extraidoLista)) {
                    int idxArreglo = agendaPrincipal.buscarSecuencial(nombreEliminar, true);
                    Contacto eliminadoArreglo;
                    if (idxArreglo != -1 && agendaPrincipal.eliminarPorIndice(idxArreglo, eliminadoArreglo)) {
                        arbolContactos.reconstruirDesdeArreglo(agendaPrincipal);
                        historial.push("ELIMINAR contacto: " + eliminadoArreglo.nombre);
                        cout << "Contacto eliminado exitosamente mediante lista enlazada y arreglo.\n";
                    }
                } else {
                    cout << "Contacto no encontrado en la lista enlazada.\n";
                }
                listaEliminacion.limpiar();
                break;
            }
            case 5: {
                cout << "\n--- Historial de Operaciones (Ultimo primero / LIFO) ---\n";
                historial.mostrarOrdenInverso();
                break;
            }
            case 6: {
                Contacto pendiente = solicitarContactoPorConsola();
                colaPendientes.encolar(pendiente);
                historial.push("ENCOLAR contacto pendiente: " + pendiente.nombre);
                cout << "Contacto agregado a la cola de pendientes.\n";
                break;
            }
            case 7: {
                if (colaPendientes.estaVacia()) {
                    cout << "No hay contactos pendientes en la cola para transferir.\n";
                    break;
                }
                int transferidos = 0;
                Contacto c;
                while (colaPendientes.desencolar(c)) {
                    agendaPrincipal.agregar(c);
                    arbolContactos.insertar(c);
                    historial.push("TRANSFERIR pendiente al arreglo: " + c.nombre);
                    transferidos++;
                }
                cout << "Se transfirieron " << transferidos << " contacto(s) al arreglo principal.\n";
                break;
            }
            case 8: {
                int tipoRecorrido = 1;
                cout << "Recorrido BST: 1) Inorden (orden alfabetico)  2) Preorden: ";
                cin >> tipoRecorrido;
                cout << "\n--- Arbol Binario de Busqueda (" << (tipoRecorrido == 2 ? "Preorden" : "Inorden") << ") ---\n";
                if (tipoRecorrido == 2) arbolContactos.mostrarPreorden();
                else arbolContactos.mostrarInorden();
                break;
            }
            case 0:
                cout << "Saliendo del sistema. ¡Hasta pronto!\n";
                break;
            default:
                cout << "Opcion no valida.\n";
                break;
        }
    } while (opcion != 0);

    return 0;
}

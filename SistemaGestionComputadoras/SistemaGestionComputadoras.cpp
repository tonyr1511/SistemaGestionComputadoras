// Actividad: Lista de objetos en C++
// Asignatura: Lógica de Programación
// Caso: Control de computadoras del laboratorio de informática
//       del Centro Educativo Los Sabios

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// ============================================================
// Clase Computadora
// ============================================================
class Computadora {
private:
    string codigo;
    string marca;
    int memoriaRAM;   // en GB
    bool disponible; // Indica si el equipo no esta asignado.
    bool danada;      // Indica si el equipo tiene un dano.

public:
    // Constructor: toda computadora nueva inicia disponible y sin danos
    Computadora(string codigo, string marca, int memoriaRAM) {
        this->codigo = codigo;
        this->marca = marca;
        this->memoriaRAM = 0;
        setMemoriaRAM(memoriaRAM);   // reutiliza la validacion del setter
        disponible = true;
        danada = false;
    }

    // ---------- Getters ----------
    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    // ---------- Setters ----------
    void setCodigo(string nuevoCodigo) { codigo = nuevoCodigo; }
    void setMarca(string nuevaMarca) { marca = nuevaMarca; }

    // La RAM debe ser mayor que cero
    void setMemoriaRAM(int nuevaRAM) {
        if (nuevaRAM > 0) {
            memoriaRAM = nuevaRAM;
        }
        else {
            cout << "Error: la memoria RAM debe ser mayor que cero. No se establecio el valor.\n";
        }
    }

    // ---------- Operaciones ----------

    // Solo se asigna si esta disponible y no esta danada
    void asignar() {
        if (danada) {
            cout << "No se puede asignar: la computadora esta danada.\n";
        }
        else if (!disponible) {
            cout << "No se puede asignar: la computadora ya esta ocupada.\n";
        }
        else {
            disponible = false;
            cout << "Computadora " << codigo << " asignada correctamente.\n";
        }
    }

    // Solo se libera si esta ocupada (es decir, si no esta disponible)
    void liberar() {
        if (disponible) {
            cout << "La computadora ya esta disponible, no es necesario liberarla.\n";
        }
        else {
            disponible = true;
            cout << "Computadora " << codigo << " liberada correctamente.\n";
        }
    }

    // Registra un dano sin cambiar si el equipo estaba ocupado o libre.
    // La asignacion se bloquea mientras la computadora tenga danos.
    void reportarDano() {
        if (danada) {
            cout << "El dano ya estaba registrado para esta computadora.\n";
        }
        else {
            danada = true;
            cout << "Dano registrado en la computadora " << codigo
                << ". No podra asignarse hasta que sea reparada.\n";
        }
    }

    // Solo se repara si esta danada; al repararla queda sin danos y disponible
    void reparar() {
        if (!danada) {
            cout << "No se puede reparar: la computadora no tiene danos.\n";
        }
        else {
            danada = false;
            disponible = true;
            cout << "Computadora " << codigo << " reparada y disponible.\n";
        }
    }

    // Muestra los datos de forma organizada
    void mostrarInformacion() const {
        cout << "----------------------------------------\n";
        cout << left << setw(16) << "Codigo:" << codigo << "\n";
        cout << left << setw(16) << "Marca:" << marca << "\n";
        cout << left << setw(16) << "Memoria RAM:" << memoriaRAM << " GB\n";
        cout << left << setw(16) << "Disponible:" << (disponible ? "Si" : "No") << "\n";
        cout << left << setw(16) << "Danada:" << (danada ? "Si" : "No") << "\n";
        cout << "----------------------------------------\n";
    }
};

// ============================================================
// Funciones auxiliares
// ============================================================

// Lee un numero entero validando que el usuario realmente escriba un numero
int leerEntero(const string& mensaje) {
    int numero;
    cout << mensaje;
    while (!(cin >> numero)) {
        cin.clear();               // limpia el estado de error
        cin.ignore(1000, '\n');    // descarta lo que se escribio mal
        cout << "Entrada invalida. Escriba un numero entero: ";
    }
    cin.ignore(1000, '\n');        // descarta el resto de la linea
    return numero;
}

// Lee un texto que no puede quedar vacio
string leerTexto(const string& mensaje) {
    string texto;
    cout << mensaje;
    getline(cin, texto);
    while (texto.empty()) {
        cout << "El campo no puede estar vacio. Intente de nuevo: ";
        getline(cin, texto);
    }
    return texto;
}

// Busca una computadora por codigo; devuelve su posicion o -1 si no existe
int buscarPorCodigo(const vector<Computadora>& lista, const string& codigo) {
    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == codigo) {
            return (int)i;
        }
    }
    return -1;
}

// Pide los datos de una computadora y la agrega al vector
void registrarComputadora(vector<Computadora>& lista) {
    // Codigo: no se permite repetido
    string codigo = leerTexto("Codigo: ");
    while (buscarPorCodigo(lista, codigo) != -1) {
        cout << "Ese codigo ya existe. Escriba un codigo diferente.\n";
        codigo = leerTexto("Codigo: ");
    }

    string marca = leerTexto("Marca: ");

    // RAM: debe ser mayor que cero
    int ram = leerEntero("Memoria RAM (GB): ");
    while (ram <= 0) {
        cout << "La memoria RAM debe ser mayor que cero.\n";
        ram = leerEntero("Memoria RAM (GB): ");
    }

    lista.push_back(Computadora(codigo, marca, ram));
    cout << "Computadora registrada correctamente.\n";
}

// Muestra todas las computadoras del vector
void mostrarTodas(const vector<Computadora>& lista) {
    if (lista.empty()) {
        cout << "No hay computadoras registradas.\n";
        return;
    }
    cout << "\n=== LISTA DE COMPUTADORAS (" << lista.size() << ") ===\n";
    for (size_t i = 0; i < lista.size(); i++) {
        lista[i].mostrarInformacion();
    }
}

// Pide un codigo y devuelve la posicion en el vector (-1 si no existe)
int seleccionarComputadora(const vector<Computadora>& lista) {
    string codigo = leerTexto("Escriba el codigo de la computadora: ");
    int posicion = buscarPorCodigo(lista, codigo);
    if (posicion == -1) {
        cout << "No existe una computadora con el codigo \"" << codigo << "\".\n";
    }
    else {
        cout << "Computadora seleccionada: " << lista[posicion].getCodigo() << "\n";
    }
    return posicion;
}

void mostrarMenu(const vector<Computadora>& lista, int seleccionada) {
    cout << "\n========== MENU PRINCIPAL ==========\n";
    if (seleccionada != -1) {
        cout << "Computadora seleccionada: " << lista[seleccionada].getCodigo() << "\n";
    }
    else {
        cout << "Computadora seleccionada: ninguna\n";
    }
    cout << "1. Registrar computadora\n";
    cout << "2. Mostrar todas las computadoras\n";
    cout << "3. Seleccionar una computadora\n";
    cout << "4. Asignar computadora\n";
    cout << "5. Liberar computadora\n";
    cout << "6. Reportar dano\n";
    cout << "7. Reparar computadora\n";
    cout << "8. Salir\n";
}

// ============================================================
// Programa principal
// ============================================================
int main() {
    vector<Computadora> computadoras;
    int seleccionada = -1;   // posicion de la computadora de trabajo (-1 = ninguna)
    int opcion;

    cout << "=== Control de computadoras - Centro Educativo Los Sabios ===\n";
    cout << "Primero debe registrar al menos 3 computadoras.\n";

    // Registro inicial de 3 computadoras
    for (int i = 1; i <= 3; i++) {
        cout << "\n--- Computadora " << i << " de 3 ---\n";
        registrarComputadora(computadoras);
    }

    do {
        mostrarMenu(computadoras, seleccionada);
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
        case 1:
            registrarComputadora(computadoras);
            break;

        case 2:
            mostrarTodas(computadoras);
            break;

        case 3:
            if (computadoras.empty()) {
                cout << "No hay computadoras registradas.\n";
            }
            else {
                int pos = seleccionarComputadora(computadoras);
                if (pos != -1) {
                    seleccionada = pos;
                }
            }
            break;

        case 4:
        case 5:
        case 6:
        case 7:
            if (computadoras.empty()) {
                cout << "No hay computadoras registradas.\n";
                break;
            }
            // Si no hay una seleccionada, se pide una ahora
            if (seleccionada == -1) {
                cout << "No hay ninguna computadora seleccionada.\n";
                seleccionada = seleccionarComputadora(computadoras);
                if (seleccionada == -1) {
                    break;   // codigo inexistente: vuelve al menu
                }
            }
            // Se trabaja directamente sobre el objeto dentro del vector
            if (opcion == 4) {
                computadoras[seleccionada].asignar();
            }
            else if (opcion == 5) {
                computadoras[seleccionada].liberar();
            }
            else if (opcion == 6) {
                computadoras[seleccionada].reportarDano();
            }
            else {
                computadoras[seleccionada].reparar();
            }
            break;

        case 8:
            cout << "Saliendo del programa. Hasta luego.\n";
            break;

        default:
            cout << "Opcion inexistente. Intente de nuevo.\n";
        }
    } while (opcion != 8);

    return 0;
}
// Actividad: Lista de objetos en C++
// Caso: laboratorio de informatica del Centro Educativo Los Sabios
// Estudiante: Wilmen Baez - Matricula 2025-2381
// Los mensajes van sin tildes para que se vean bien en la consola de Windows.

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

class Computadora {
private:
    string codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:
    // Todo equipo inicia disponible y sin danos
    Computadora(string codigoInicial, string marcaInicial, int ramInicial) {
        codigo = codigoInicial;
        marca = marcaInicial;
        memoriaRAM = 1;  // valor minimo valido si llegara un dato incorrecto
        setMemoriaRAM(ramInicial);
        disponible = true;
        danada = false;
    }

    // Metodos get
    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    // Metodos set
    void setCodigo(string nuevoCodigo) { codigo = nuevoCodigo; }
    void setMarca(string nuevaMarca) { marca = nuevaMarca; }

    bool setMemoriaRAM(int nuevaRAM) {
        if (nuevaRAM <= 0) {
            return false;
        }
        memoriaRAM = nuevaRAM;
        return true;
    }

    // disponible y danada no tienen set: solo cambian con asignar(), liberar(),
    // reportarDano() y reparar(), para que no se puedan saltar las reglas.

    void asignar() {
        if (danada) {
            cout << "No se puede asignar: el equipo " << codigo << " esta danado.\n";
        } else if (!disponible) {
            cout << "No se puede asignar: el equipo " << codigo << " ya esta ocupado.\n";
        } else {
            disponible = false;
            cout << "Equipo " << codigo << " asignado correctamente.\n";
        }
    }

    void liberar() {
        if (disponible) {
            cout << "No se puede liberar: el equipo " << codigo << " no esta ocupado.\n";
        } else {
            disponible = true;
            cout << "Equipo " << codigo << " liberado correctamente.\n";
        }
    }

    void reportarDano() {
        if (danada) {
            cout << "El equipo " << codigo << " ya tiene un dano reportado.\n";
        } else {
            danada = true;
            cout << "Dano reportado en el equipo " << codigo << ".\n";
        }
    }

    void reparar() {
        if (!danada) {
            cout << "No se puede reparar: el equipo " << codigo << " no esta danado.\n";
        } else {
            danada = false;
            cout << "Equipo " << codigo << " reparado correctamente.\n";
        }
    }

    void mostrarInformacion() const {
        cout << "Codigo: " << codigo
             << " | Marca: " << marca
             << " | RAM: " << memoriaRAM << " GB"
             << " | Uso: " << (disponible ? "Libre" : "Ocupado")
             << " | Danada: " << (danada ? "Si" : "No") << "\n";
    }
};

// Lee una linea que no este vacia
string leerTexto(const string& mensaje) {
    string texto;
    while (true) {
        cout << mensaje;
        if (!getline(cin, texto)) {
            exit(0);  // se cerro la entrada
        }
        if (texto.find_first_not_of(" \t\r") != string::npos) {
            return texto;
        }
        cout << "El dato no puede quedar vacio.\n";
    }
}

// Lee un numero entero y rechaza letras o datos mezclados
int leerEntero(const string& mensaje) {
    while (true) {
        stringstream entrada(leerTexto(mensaje));
        int numero;
        char sobrante;
        if (entrada >> numero && !(entrada >> sobrante)) {
            return numero;
        }
        cout << "Debe escribir un numero entero.\n";
    }
}

bool codigoRepetido(const vector<Computadora>& laboratorio, const string& codigo) {
    for (size_t i = 0; i < laboratorio.size(); i++) {
        if (laboratorio[i].getCodigo() == codigo) {
            return true;
        }
    }
    return false;
}

void registrarEquipos(vector<Computadora>& laboratorio) {
    int cantidad = leerEntero("Cuantos equipos desea registrar (minimo 3)? ");
    while (cantidad < 3) {
        cout << "Debe registrar al menos 3 equipos.\n";
        cantidad = leerEntero("Cuantos equipos desea registrar (minimo 3)? ");
    }

    for (int i = 0; i < cantidad; i++) {
        cout << "\nEquipo " << i + 1 << "\n";

        string codigo = leerTexto("  Codigo: ");
        while (codigoRepetido(laboratorio, codigo)) {
            cout << "  Ya existe un equipo con ese codigo.\n";
            codigo = leerTexto("  Codigo: ");
        }

        string marca = leerTexto("  Marca: ");

        int ram = leerEntero("  Memoria RAM (GB): ");
        while (ram <= 0) {
            cout << "  La memoria RAM debe ser mayor que cero.\n";
            ram = leerEntero("  Memoria RAM (GB): ");
        }

        laboratorio.push_back(Computadora(codigo, marca, ram));
    }
}

void mostrarTodos(const vector<Computadora>& laboratorio) {
    cout << "\n--- Equipos del laboratorio ---\n";
    for (size_t i = 0; i < laboratorio.size(); i++) {
        cout << i + 1 << ". ";
        laboratorio[i].mostrarInformacion();
    }
}

void menuEquipo(Computadora& equipo) {
    int opcion;
    do {
        cout << "\n--- Equipo " << equipo.getCodigo() << " ---\n"
             << "1. Asignar\n"
             << "2. Liberar\n"
             << "3. Reportar dano\n"
             << "4. Reparar\n"
             << "5. Mostrar informacion\n"
             << "6. Cambiar memoria RAM\n"
             << "0. Volver\n";
        opcion = leerEntero("Opcion: ");

        switch (opcion) {
            case 1:
                equipo.asignar();
                break;
            case 2:
                equipo.liberar();
                break;
            case 3:
                equipo.reportarDano();
                break;
            case 4:
                equipo.reparar();
                break;
            case 5:
                equipo.mostrarInformacion();
                break;
            case 6:
                if (equipo.setMemoriaRAM(leerEntero("Nueva RAM (GB): "))) {
                    cout << "Memoria RAM actualizada.\n";
                } else {
                    cout << "No se puede cambiar: la RAM debe ser mayor que cero.\n";
                }
                break;
            case 0:
                break;
            default:
                cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);
}

int main() {
    vector<Computadora> laboratorio;

    cout << "=== Laboratorio de informatica - C. E. Los Sabios ===\n";
    registrarEquipos(laboratorio);

    int opcion;
    do {
        cout << "\n=== Menu principal ===\n"
             << "1. Elegir un equipo\n"
             << "2. Mostrar todos los equipos\n"
             << "0. Salir\n";
        opcion = leerEntero("Opcion: ");

        if (opcion == 1) {
            mostrarTodos(laboratorio);
            int numero = leerEntero("Numero del equipo: ");
            if (numero >= 1 && numero <= static_cast<int>(laboratorio.size())) {
                menuEquipo(laboratorio[numero - 1]);
            } else {
                cout << "No existe un equipo con ese numero.\n";
            }
        } else if (opcion == 2) {
            mostrarTodos(laboratorio);
        } else if (opcion != 0) {
            cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);

    cout << "Programa finalizado.\n";
    return 0;
}

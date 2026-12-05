#include <iostream>
#include <string>
#include <fstream>

using namespace std;

struct Fecha {
    int dia;
    int mes;
    int anio;
};

struct Tienda {
    string codigo;
    string nombre;
    string direccion;
    string distrito;
    string encargado;
    bool estado; 
};

struct Producto {
    string codigo;
    string nombre;
    double precio;
    int stock;
};

struct Empleado {
    string codigo;
    string nombre;
    string puesto;
    double sueldo;
    string tiendaCodigo;
};

void menuTiendas(Tienda*& tiendas, int& numTiendas, double**& matrizVentas, int numDias);
void menuVentas(Tienda* tiendas, int numTiendas, double**& matrizVentas, int& numDias, Fecha*& fechas);
void menuReportes(Tienda* tiendas, int numTiendas, double** matrizVentas, int numDias, Fecha* fechas);
void menuProductos(Producto*& productos, int& numProductos);
void menuEmpleados(Empleado*& empleados, int& numEmpleados, Tienda* tiendas, int numTiendas);
bool soloEspacios(string texto);
bool textoValido(string texto);
bool leerTexto(string mensaje, string& valor);
bool leerEntero(string mensaje, int& valor, int minimo, int maximo);
bool leerMonto(string mensaje, double& valor);
bool existeTienda(Tienda* tiendas, int tam, string codigo);
void registrarTienda(Tienda*& tiendas, int& tam);
void mostrarTiendas(Tienda* tiendas, int tam);
void modificarTienda(Tienda* tiendas, int tam);
void crearMatrizVentas(double**& matriz, int filasAnt, int colsAnt, int nuevasFilas, int nuevasCols);
void registrarVentas(double**& matriz, Tienda* tiendas, int numTiendas, int& numDias, Fecha*& fechas);
void mostrarMatrizVentas(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas);
bool existeProducto(Producto* productos, int tam, string codigo);
void registrarProducto(Producto*& productos, int& tam);
void mostrarProductos(Producto* productos, int tam);
void registrarEmpleado(Empleado*& empleados, int& tam, Tienda* tiendas, int numTiendas);
void mostrarEmpleados(Empleado* empleados, int tam);
void calcularVentasPorTienda(double** matriz, Tienda* tiendas, int numTiendas, int numDias);
void calcularPromedios(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas);
void ventaMaximaMinima(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas);
void totalGeneralYParticipacion(double** matriz, Tienda* tiendas, int numTiendas, int numDias);
void reportesSistema(double** matriz, Tienda* tiendas, int numTiendas, int numDias);
void guardarDatos(Tienda* tiendas, int numTiendas, double** matriz, int numDias, Producto* productos, int numProductos, Empleado* empleados, int numEmpleados, Fecha* fechas);
bool terminarLinea(ifstream& archivo);
int contarRegistros(ifstream& archivo, int maximo);
bool cargarTienda(ifstream& archivo, Tienda& tienda, char separadorCampos);
bool cargarProducto(ifstream& archivo, Producto& producto, char separadorCampos);
bool cargarEmpleado(ifstream& archivo, Empleado& empleado, char separadorCampos);
void cargarDatos(Tienda*& tiendas, int& numTiendas, double**& matriz, int& numDias, Producto*& productos, int& numProductos, Empleado*& empleados, int& numEmpleados, Fecha*& fechas);
void cargarDatosAnterior(Tienda*& tiendas, int& numTiendas, double**& matriz, int& numDias, Producto*& productos, int& numProductos, Empleado*& empleados, int& numEmpleados, Fecha*& fechas);
bool cargarVenta(ifstream& archivo, string& codigo, Fecha& fecha, double& monto);
void ventasPorDia(double** matriz, int numTiendas, int numDias, Fecha* fechas);
void mostrarPresentacion();
bool fechaValida(Fecha f);
bool leerFecha(Fecha& fecha);
void mostrarFecha(Fecha fecha);
bool mismaFecha(Fecha a, Fecha b);
void avanzarFecha(Fecha& fecha);
int buscarFecha(Fecha fechas[], int cantidad, Fecha fecha);
bool fechaMenor(Fecha a, Fecha b);
void crearMatrizDinamica(double**& matriz, Tienda* tiendas, int numTiendas, int& numDias, Fecha*& fechas);
void historialVentas(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas);
bool guardarReportes(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas);
int agregarFecha(double**& matriz, int numTiendas, int& numDias, Fecha*& fechas, Fecha fecha);
void pausarYLimpiar();
void registrarVentaProducto(Producto* productos, int numProductos, Tienda* tiendas, int numTiendas, double**& matriz, int& numDias, Fecha*& fechas);
bool exportarVentas(Tienda* tiendas, int numTiendas, double** matriz, int numDias, Fecha* fechas);
void escribirCampoCSV(ofstream& archivo, string texto);

int main() {
    cout.setf(ios::fixed);
    cout.precision(2);
    mostrarPresentacion();
    Tienda* tiendas = nullptr;
    int numTiendas = 0;

    Producto* productos = nullptr;
    int numProductos = 0;

    Empleado* empleados = nullptr;
    int numEmpleados = 0;

    double** matrizVentas = nullptr;
    int numDias = 0;
    Fecha* fechas = nullptr;

    int opcion;

    do {
        cout << "\n============================================\n";
		cout << "---------------Sistema multitienda---------------\n";
        cout << "============================================\n";
        cout << "1. Registrar tienda\n";
        cout << "2. Mostrar tiendas\n";
        cout << "3. Modificar tienda\n";
        cout << "4. Registrar o corregir total diario\n";
        cout << "5. Mostrar matriz de ventas\n";
        cout << "6. Consultar reportes\n";
        cout << "7. Gestionar productos\n";
        cout << "8. Gestionar empleados\n";
        cout << "9. Guardar datos\n";
        cout << "10. Cargar datos\n";
        cout << "11. Vender producto y descontar stock\n";
        cout << "12. Exportar ventas para Excel\n";
        cout << "13. Crear matriz de ventas (tiendas x dias)\n";
        cout << "0. Salir\n";
        if (leerEntero("Seleccione una opcion: ", opcion, 0, 13) == false) break;
        switch (opcion) {
        case 1: {
            int tiendasAntes = numTiendas;
            registrarTienda(tiendas, numTiendas);
            if (numTiendas > tiendasAntes && matrizVentas != nullptr) {
                crearMatrizVentas(matrizVentas, tiendasAntes, numDias, numTiendas, numDias);
            }
            break;
        }
        case 2:
            mostrarTiendas(tiendas, numTiendas);
            break;
        case 3:
            modificarTienda(tiendas, numTiendas);
            break;
        case 4: {
            if (numTiendas == 0) {
                cout << "Primero debe registrar al menos una tienda.\n";
                break;
            }
            registrarVentas(matrizVentas, tiendas, numTiendas, numDias, fechas);
            break;
        }
        case 5:
            mostrarMatrizVentas(matrizVentas, tiendas, numTiendas, numDias, fechas);
            break;
        case 6:
            menuReportes(tiendas, numTiendas, matrizVentas, numDias, fechas);
            break;
        case 7:
            menuProductos(productos, numProductos);
            break;
        case 8:
            menuEmpleados(empleados, numEmpleados, tiendas, numTiendas);
            break;
        case 9:
            guardarDatos(tiendas, numTiendas, matrizVentas, numDias, productos, numProductos, empleados, numEmpleados, fechas);
            break;
        case 10:
            cargarDatos(tiendas, numTiendas, matrizVentas, numDias, productos, numProductos, empleados, numEmpleados, fechas);
            break;
        case 11:
            registrarVentaProducto(productos, numProductos, tiendas, numTiendas, matrizVentas, numDias, fechas);
            break;
        case 12:
            exportarVentas(tiendas, numTiendas, matrizVentas, numDias, fechas);
            break;
        case 13:
            crearMatrizDinamica(matrizVentas, tiendas, numTiendas, numDias, fechas);
            break;
        case 0:
            cout << "Saliendo del sistema...\n";
            break;
        }
        if (opcion != 0 && cin.eof() == false) pausarYLimpiar();
    } while (opcion != 0 && cin.eof() == false);


    delete[] fechas;

    
    delete[] tiendas;
    delete[] productos;
    delete[] empleados;
    if (matrizVentas != nullptr) {
        for (int i = 0; i < numTiendas; i++) delete[] matrizVentas[i];
        delete[] matrizVentas;
    }

    return 0;
}


void menuTiendas(Tienda*& tiendas, int& numTiendas, double**& matrizVentas, int numDias) {
    int opcion;
    do {
        cout << "\n--- GESTION DE TIENDAS ---\n";
        cout << "1. Registrar tienda\n2. Mostrar tiendas\n3. Modificar tienda\n0. Volver\n";
        if (leerEntero("Seleccione una opcion: ", opcion, 0, 3) == false) return;
        switch (opcion) {
        case 1: {
            int tiendasAntes = numTiendas;
            registrarTienda(tiendas, numTiendas);
            if (numTiendas > tiendasAntes && matrizVentas != nullptr) {
                crearMatrizVentas(matrizVentas, tiendasAntes, numDias, numTiendas, numDias);
            }
            break;
        }
        case 2:
            mostrarTiendas(tiendas, numTiendas);
            break;
        case 3:
            modificarTienda(tiendas, numTiendas);
            break;
        }
        if (opcion != 0 && cin.eof() == false) pausarYLimpiar();
    } while (opcion != 0 && cin.eof() == false);
}

void menuVentas(Tienda* tiendas, int numTiendas, double**& matrizVentas, int& numDias, Fecha*& fechas) {
    int opcion;
    do {
        cout << "1. Registrar total diario\n2. Consultar ventas por fecha\n0. Volver\n";
        if (leerEntero("Opcion: ", opcion, 0, 2) == false) return;
        if (opcion == 1) registrarVentas(matrizVentas, tiendas, numTiendas, numDias, fechas);
        if (opcion == 2) mostrarMatrizVentas(matrizVentas, tiendas, numTiendas, numDias, fechas);
        if (opcion != 0 && cin.eof() == false) pausarYLimpiar();
    } while (opcion != 0 && cin.eof() == false);
}

void menuReportes(Tienda* tiendas, int numTiendas, double** matrizVentas, int numDias, Fecha* fechas) {
    int opcion;
    do {
        cout << "\n--- Reporte ---\n";
        cout << "1. Ventas por tienda y promedios\n";
        cout << "2. Venta maxima y minima\n";
        cout << "3. Total general y participacion\n";
        cout << "4. Mayor y menor venta y ranking\n";
        cout << "5. Ventas por dia y dia de mayores ingresos\n";
        cout << "6. Historial de totales diarios\n0. Volver\n";
        if (leerEntero("Seleccione una opcion: ", opcion, 0, 6) == false) return;
        if (opcion != 0 && (matrizVentas == nullptr || numDias == 0)) {
            cout << "[Aviso] Primero debe registrar ventas.\n";
        }
        else {
            switch (opcion) {
            case 1:
                calcularVentasPorTienda(matrizVentas, tiendas, numTiendas, numDias);
                calcularPromedios(matrizVentas, tiendas, numTiendas, numDias, fechas);
                break;
            case 2:
                ventaMaximaMinima(matrizVentas, tiendas, numTiendas, numDias, fechas);
                break;
            case 3:
                totalGeneralYParticipacion(matrizVentas, tiendas, numTiendas, numDias);
                break;
            case 4:
                reportesSistema(matrizVentas, tiendas, numTiendas, numDias);
                break;
            case 6:
                historialVentas(matrizVentas, tiendas, numTiendas, numDias, fechas);
                break;
            case 5:
                ventasPorDia(matrizVentas, numTiendas, numDias, fechas);
                break;
            }
        }
        if (opcion != 0 && cin.eof() == false) pausarYLimpiar();
    } while (opcion != 0 && cin.eof() == false);
}

void menuProductos(Producto*& productos, int& numProductos) {
    int opcion;
    do {
        cout << "\n--- Gestion de productos ---\n";
        cout << "1. Registrar producto\n2. Mostrar productos\n0. Volver\n";
        if (leerEntero("Seleccione una opcion: ", opcion, 0, 2) == false) return;
        switch (opcion) {
        case 1:
            registrarProducto(productos, numProductos);
            break;
        case 2:
            mostrarProductos(productos, numProductos);
            break;
        }
        if (opcion != 0 && cin.eof() == false) pausarYLimpiar();
    } while (opcion != 0 && cin.eof() == false);
}

void menuEmpleados(Empleado*& empleados, int& numEmpleados, Tienda* tiendas, int numTiendas) {
    int opcion;
    do {
        cout << "\n--- Gestion de empleados  ---\n";
        cout << "1. Registrar empleado\n2. Mostrar empleados\n0. Volver\n";
        if (leerEntero("Seleccione una opcion: ", opcion, 0, 2) == false) return;
        switch (opcion) {
        case 1:
            registrarEmpleado(empleados, numEmpleados, tiendas, numTiendas);
            break;
        case 2:
            mostrarEmpleados(empleados, numEmpleados);
            break;
        }
        if (opcion != 0 && cin.eof() == false) pausarYLimpiar();
    } while (opcion != 0 && cin.eof() == false);
}


bool soloEspacios(string texto) {
    int cantidad = texto.length();
    for (int i = 0; i < cantidad; i++) {
        if (texto[i] != ' ' && texto[i] != '\t' && texto[i] != '\r') {
            return false;
        }
    }
    return true;
}

bool textoValido(string texto) {
    bool tieneContenido = false;
    int cantidad = texto.length();
    for (int i = 0; i < cantidad; i++) {
        if (texto[i] == ';' || texto[i] == '|' || texto[i] == '\n') {
            return false;
        }
        if (texto[i] != ' ' && texto[i] != '\t' && texto[i] != '\r') {
            tieneContenido = true;
        }
    }
    return tieneContenido;
}

bool leerTexto(string mensaje, string& valor) {
    bool valido = false;
    do {
        cout << mensaje;
        getline(cin, valor);
        if (cin.eof()) return false;
        valido = textoValido(valor);
        if (valido == false) {
            cout << "Error: Ingrese texto no vacio y sin el caracter ;.\n";
        }
    } while (valido == false);
    return true;
}

bool leerEntero(string mensaje, int& valor, int minimo, int maximo) {
    bool valido = false;
    string resto;
    do {
        cout << mensaje;
        cin >> valor;
        if (cin.eof()) return false;
        if (cin.fail()) {
            cin.clear();
            getline(cin, resto);
        }
        else {
            getline(cin, resto);
            if (soloEspacios(resto) && valor >= minimo && valor <= maximo) {
                valido = true;
            }
        }
        if (valido == false) {
            cout << "Error: Ingrese un entero entre " << minimo << " y " << maximo << ".\n";
        }
    } while (valido == false);
    return true;
}

bool leerMonto(string mensaje, double& valor) {
    bool valido = false;
    string resto;
    do {
        cout << mensaje;
        cin >> valor;
        if (cin.eof()) return false;
        if (cin.fail()) {
            cin.clear();
            getline(cin, resto);
        }
        else {
            getline(cin, resto);
            if (soloEspacios(resto) && valor >= 0 && valor <= 1000000000000.0) {
                valido = true;
            }
        }
        if (valido == false) {
            cout << "Error: Ingrese un monto entre 0 y 1000000000000.\n";
        }
    } while (valido == false);
    return true;
}


bool existeTienda(Tienda* tiendas, int tam, string codigo) {
    for (int i = 0; i < tam; i++) {
        if (tiendas[i].codigo == codigo) return true;
    }
    return false;
}

void registrarTienda(Tienda*& tiendas, int& tam) {
    if (tam >= 1000) { cout << "[Error] Limite de 1000 tiendas.\n"; return; }
    Tienda nueva;
    cout << "\n--- REGISTRAR TIENDA ---\n";
    if (leerTexto("Codigo: ", nueva.codigo) == false) return;
    if (existeTienda(tiendas, tam, nueva.codigo)) {
        cout << "[Error] El codigo ya existe.\n";
        return;
    }
    if (leerTexto("Tienda: ", nueva.nombre) == false) return;
    if (leerTexto("Direccion: ", nueva.direccion) == false) return;
    if (leerTexto("Distrito: ", nueva.distrito) == false) return;
    if (leerTexto("Encargado: ", nueva.encargado) == false) return;
    nueva.estado = true;
    Tienda* aux = new Tienda[tam + 1];
    for (int i = 0; i < tam; i++) aux[i] = tiendas[i];
    aux[tam] = nueva;
    delete[] tiendas;
    tiendas = aux;
    tam++;
    cout << "Exito: Tienda registrada.\n";
}

void mostrarTiendas(Tienda* tiendas, int tam) {
    if (tam == 0) { cout << "No hay tiendas registradas.\n"; return; }
    cout << "\n--- Lista de tiendas ---\n";
    for (int i = 0; i < tam; i++) {
        string estado = "Suspendida";
        if (tiendas[i].estado) {
            estado = "Activa";
        }
        cout << "Codigo: " << tiendas[i].codigo << " | Tienda: " << tiendas[i].nombre
            << " | Direccion: " << tiendas[i].direccion << " (" << tiendas[i].distrito
            << ") | Encargado: " << tiendas[i].encargado
            << " | Estado: " << estado << "\n";
    }
}

void modificarTienda(Tienda* tiendas, int tam) {
    if (tam == 0) { cout << "No hay tiendas.\n"; return; }
    string cod;
    if (leerTexto("Codigo de tienda a modificar: ", cod) == false) return;
    int idx = -1;
    for (int i = 0; i < tam; i++) {
        if (tiendas[i].codigo == cod) { idx = i; break; }
    }
    if (idx == -1) { cout << "[Error] Tienda no encontrada.\n"; return; }
    int opc;
    cout << "\n--- Modificar tiendas ---\n";
    cout << "Tienda: " << tiendas[idx].nombre << "\n";
    cout << "1. Cambiar nombre de la tienda\n";
    cout << "2. Cambiar encargado\n";
    cout << "3. Cambiar direccion\n";
    cout << "4. Cambiar distrito\n";
    if (tiendas[idx].estado) {
        cout << "5. Suspender tienda\n";
    }
    else {
        cout << "5. Reactivar tienda\n";
    }
    cout << "0. Volver\n";
    if (leerEntero("Opcion: ", opc, 0, 5) == false) return;
    Tienda modificada = tiendas[idx];
    switch (opc) {
    case 1:
        if (leerTexto("Nueva tienda: ", modificada.nombre) == false) return;
        break;
    case 2:
        if (leerTexto("Nuevo encargado: ", modificada.encargado) == false) return;
        break;
    case 3:
        if (leerTexto("Nueva direccion: ", modificada.direccion) == false) return;
        break;
    case 4:
        if (leerTexto("Nuevo distrito: ", modificada.distrito) == false) return;
        break;
    case 5:
        if (modificada.estado) {
            modificada.estado = false;
        }
        else {
            modificada.estado = true;
        }
        break;
    case 0:
        return;
    }
    tiendas[idx] = modificada;
    cout << "[Exito] Tienda actualizada.\n";
}

void crearMatrizVentas(double**& matriz, int filasAnt, int colsAnt, int nuevasFilas, int nuevasCols) {
    double** nuevaMatriz = new double* [nuevasFilas];
    for (int i = 0; i < nuevasFilas; i++) {
        nuevaMatriz[i] = new double[nuevasCols];
        for (int j = 0; j < nuevasCols; j++) {
            if (matriz != nullptr && i < filasAnt && j < colsAnt) {
                nuevaMatriz[i][j] = matriz[i][j];
            }
            else {
                nuevaMatriz[i][j] = 0.0;
            }
        }
    }
    if (matriz != nullptr) {
        for (int i = 0; i < filasAnt; i++) delete[] matriz[i];
        delete[] matriz;
    }
    matriz = nuevaMatriz;
}

void registrarVentas(double**& matriz, Tienda* tiendas, int numTiendas, int& numDias, Fecha*& fechas) {
    bool hayActiva = false;
    for (int i = 0; i < numTiendas; i++) if (tiendas[i].estado) hayActiva = true;
    if (hayActiva == false) { cout << "No hay tiendas activas.\n"; return; }
    int otra;
    do {
        cout << "\n--- REGISTRAR TOTAL DIARIO ---\n";
        mostrarTiendas(tiendas, numTiendas);
        string codigo;
        if (leerTexto("Codigo de tienda: ", codigo) == false) return;
        int tienda = -1;
        for (int i = 0; i < numTiendas; i++) if (tiendas[i].codigo == codigo) tienda = i;
        if (tienda == -1) { cout << "Tienda no encontrada.\n"; }
        else if (tiendas[tienda].estado == false) { cout << "La tienda esta suspendida.\n"; }
        else {
            Fecha fecha;
            cout << "Fecha de venta:\n";
            if (leerFecha(fecha) == false) return;
            int columna = buscarFecha(fechas, numDias, fecha);
            int confirmar = 1;
            if (columna != -1) {
                cout << "Total actual: S/ " << matriz[tienda][columna] << "\n";
                cout << "Reemplazar modifica el total, incluyendo las ventas de productos. No modifica el stock.\n";
                if (leerEntero("Reemplazar este total? (1: Si / 0: No): ", confirmar, 0, 1) == false) return;
            }
            if (confirmar == 1) {
                double monto;
                if (leerMonto("Monto total vendido: ", monto) == false) return;
                columna = agregarFecha(matriz, numTiendas, numDias, fechas, fecha);
                if (columna != -1) {
                    matriz[tienda][columna] = monto;
                    cout << "Venta registrada para "; mostrarFecha(fecha); cout << ".\n";
                }
            }
        }
        if (leerEntero("Registrar otro total? (1: Si / 0: No): ", otra, 0, 1) == false) return;
    } while (otra == 1);
}

void mostrarMatrizVentas(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas) {
    if (numDias == 0 || matriz == nullptr) { cout << "No hay fechas registradas en la matriz.\n"; return; }
    int anchoTienda = 20;
    for (int i = 0; i < numTiendas; i++) {
        string etiqueta = tiendas[i].codigo + " - " + tiendas[i].nombre;
        int largo = etiqueta.length();
        if (largo + 2 > anchoTienda) anchoTienda = largo + 2;
    }
    int fechasPorBloque = (118 - anchoTienda) / 19;
    if (fechasPorBloque < 1) fechasPorBloque = 1;
    cout << "\n--- VENTAS POR TIENDA Y FECHA ---\n";
    cout << "Las casillas sin venta se consideran cero.\n";
    for (int inicio = 0; inicio < numDias; inicio += fechasPorBloque) {
        int fin = inicio + fechasPorBloque;
        if (fin > numDias) fin = numDias;
        cout << "\nFechas " << inicio + 1 << " a " << fin << " de " << numDias << ":\n";
        cout << "Tienda";
        for (int espacio = 6; espacio < anchoTienda; espacio++) cout << " ";
        for (int j = inicio; j < fin; j++) {
            cout << " |    ";
            if (fechas[j].dia < 10) cout << "0";
            cout << fechas[j].dia << "/";
            if (fechas[j].mes < 10) cout << "0";
            cout << fechas[j].mes << "/" << fechas[j].anio << "   ";
        }
        cout << "\n";
        for (int espacio = 0; espacio < anchoTienda; espacio++) cout << "-";
        for (int j = inicio; j < fin; j++) cout << "-+-----------------";
        cout << "\n";
        for (int i = 0; i < numTiendas; i++) {
            string etiqueta = tiendas[i].codigo + " - " + tiendas[i].nombre;
            cout << etiqueta;
            int largo = etiqueta.length();
            for (int espacio = largo; espacio < anchoTienda; espacio++) cout << " ";
            for (int j = inicio; j < fin; j++) {
                cout << " | ";
                cout.width(16);
                cout << matriz[i][j];
            }
            cout << "\n";
        }
    }
}


bool existeProducto(Producto* productos, int tam, string codigo) {
    for (int i = 0; i < tam; i++) if (productos[i].codigo == codigo) return true;
    return false;
}

void registrarProducto(Producto*& productos, int& tam) {
    if (tam >= 100000) {
        cout << "Error: Limite de productos alcanzado.\n"; return; 
    }
    Producto p;
    cout << "\n---Registro del producto ---\n";
    if (leerTexto("Codigo: ", p.codigo) == false) return;
    if (existeProducto(productos, tam, p.codigo)) { cout << "[Error] Codigo duplicado.\n"; return; }
    if (leerTexto("Nombre: ", p.nombre) == false) return;
    if (leerMonto("Precio: ", p.precio) == false) return;
    if (leerEntero("Stock: ", p.stock, 0, 1000000000) == false) return;
    Producto* aux = new Producto[tam + 1];
    for (int i = 0; i < tam; i++) aux[i] = productos[i];
    aux[tam] = p;
    delete[] productos;
    productos = aux;
    tam++;
    cout << "Exito: Producto registrado.\n";
}

void mostrarProductos(Producto* productos, int tam) {
    if (tam == 0) {
        cout << "No hay productos.\n";
        return; }
    cout << "\n--- Lista de productos ---\n";
    for (int i = 0; i < tam; i++) {
        cout << "Cod: " << productos[i].codigo << " | Nombre: " << productos[i].nombre
            << " | Precio: S/ " << productos[i].precio << " | Stock: " << productos[i].stock << "\n";
    }
}

void registrarEmpleado(Empleado*& empleados, int& tam, Tienda* tiendas, int numTiendas) {
    if (numTiendas == 0) { cout << "Debe registrar tiendas primero.\n"; return; }
    if (tam >= 100000) { cout << "Error: Limite de empleados alcanzado.\n"; return; }
    Empleado e;
    cout << "\n--- Registrar empleado ---\n";
    if (leerTexto("Codigo: ", e.codigo) == false) return;
    for (int i = 0; i < tam; i++) {
        if (empleados[i].codigo == e.codigo) { cout << "[Error] Codigo duplicado.\n"; return; }
    }
    if (leerTexto("Nombre: ", e.nombre) == false) return;
    if (leerTexto("Puesto: ", e.puesto) == false) return;
    if (leerMonto("Sueldo: ", e.sueldo) == false) return;
    mostrarTiendas(tiendas, numTiendas);
    if (leerTexto("Codigo de tienda asignada: ", e.tiendaCodigo) == false) return;
    if (!existeTienda(tiendas, numTiendas, e.tiendaCodigo)) {
        cout << "[Error] La tienda asignada no existe.\n";
        return;
    }
    Empleado* aux = new Empleado[tam + 1];
    for (int i = 0; i < tam; i++) aux[i] = empleados[i];
    aux[tam] = e;
    delete[] empleados;
    empleados = aux;
    tam++;
    cout << "[Exito] Empleado registrado.\n";
}

void mostrarEmpleados(Empleado* empleados, int tam) {
    if (tam == 0) { cout << "No hay empleados.\n"; return; }
    cout << "\n--- LISTA DE EMPLEADOS ---\n";
    for (int i = 0; i < tam; i++) {
        cout << "Cod: " << empleados[i].codigo << " | Nombre: " << empleados[i].nombre
            << " | Puesto: " << empleados[i].puesto << " | Sueldo: S/ " << empleados[i].sueldo
            << " | Tienda: " << empleados[i].tiendaCodigo << "\n";
    }
}

void calcularVentasPorTienda(double** matriz, Tienda* tiendas, int numTiendas, int numDias) {
    cout << "\n--- Ventas totales por tienda---\n";
    for (int i = 0; i < numTiendas; i++) {
        double suma = 0;
        for (int j = 0; j < numDias; j++) suma += matriz[i][j];
        cout << tiendas[i].nombre << " (" << tiendas[i].codigo << "): S/ " << suma << "\n";
    }
}

void calcularPromedios(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas) {
    if (numDias == 0) { cout << "No hay ventas.\n"; return; }
    double general = 0;
    cout << "\n--- PROMEDIOS POR FECHAS Y MESES REGISTRADOS ---\n";
    cout << "Se consideran las fechas y los meses con columnas registradas, incluso meses parciales.\n";
    int meses = 0;
    for (int j = 0; j < numDias; j++) {
        bool anterior = false;
        for (int k = 0; k < j; k++) {
            if (fechas[k].mes == fechas[j].mes && fechas[k].anio == fechas[j].anio) anterior = true;
        }
        if (anterior == false) meses++;
    }
    for (int i = 0; i < numTiendas; i++) {
        double total = 0;
        for (int j = 0; j < numDias; j++) total += matriz[i][j];
        general += total;
        cout << "Tienda: " << tiendas[i].nombre << " | Promedio por fecha registrada: S/ " << total / numDias;
        cout << " | Promedio por mes registrado: S/ " << total / meses << "\n";
    }
    cout << "Promedio diario general (" << numDias << " fechas): S/ " << general / numDias << "\n";
    cout << "Promedio mensual general (" << meses << " meses, incluidos parciales): S/ " << general / meses << "\n";
    for (int j = 0; j < numDias; j++) {
        bool anterior = false;
        for (int k = 0; k < j; k++) {
            if (fechas[k].mes == fechas[j].mes && fechas[k].anio == fechas[j].anio) anterior = true;
        }
        if (anterior == false) {
            double totalMes = 0;
            for (int k = 0; k < numDias; k++) {
                if (fechas[k].mes == fechas[j].mes && fechas[k].anio == fechas[j].anio) {
                    for (int i = 0; i < numTiendas; i++) totalMes += matriz[i][k];
                }
            }
            cout << "Mes " << fechas[j].mes << "/" << fechas[j].anio << ": S/ " << totalMes << "\n";
        }
    }
}

void ventaMaximaMinima(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas) {
    if (matriz == nullptr || numTiendas == 0 || numDias == 0) { cout << "No hay ventas.\n"; return; }
    double mayor = 0, menor = 0;
    bool hayVentas = false;
    int tm = 0, dm = 0, tn = 0, dn = 0;
    for (int i = 0; i < numTiendas; i++) {
        for (int j = 0; j < numDias; j++) {
            if (matriz[i][j] <= 0) continue;
            if (hayVentas == false || matriz[i][j] > mayor) { mayor = matriz[i][j]; tm = i; dm = j; }
            if (hayVentas == false || matriz[i][j] < menor) { menor = matriz[i][j]; tn = i; dn = j; }
            hayVentas = true;
        }
    }
    if (hayVentas == false) { cout << "No hay ventas mayores a cero.\n"; return; }
    cout << "Se consideran solo montos mayores a cero.\n";
    cout << "Venta maxima: S/ " << mayor << " | Tienda: " << tiendas[tm].nombre << " | Fecha: "; mostrarFecha(fechas[dm]);
    cout << "\nVenta minima: S/ " << menor << " | Tienda: " << tiendas[tn].nombre << " | Fecha: "; mostrarFecha(fechas[dn]); cout << "\n";
}

void totalGeneralYParticipacion(double** matriz, Tienda* tiendas, int numTiendas, int numDias) {
    double totalGen = 0;
    double* totalesTienda = new double[numTiendas];

    for (int i = 0; i < numTiendas; i++) {
        totalesTienda[i] = 0;
        for (int j = 0; j < numDias; j++) {
            totalesTienda[i] += matriz[i][j];
        }
        totalGen += totalesTienda[i];
    }

    cout << "\n--- Total general y participacion---\n";
    cout << "Total General Vendido: S/ " << totalGen << "\n";
    for (int i = 0; i < numTiendas; i++) {
        double porcentaje = 0;
        if (totalGen > 0) {
            porcentaje = totalesTienda[i] * 100.0 / totalGen;
        }
        cout << tiendas[i].nombre << ": " << porcentaje << "% de participacion\n";
    }
    delete[] totalesTienda;
}

void reportesSistema(double** matriz, Tienda* tiendas, int numTiendas, int numDias) {
    cout << "\n--- REPORTES ESTADISTICOS ---\n";
    double* totales = new double[numTiendas];
    for (int i = 0; i < numTiendas; i++) {
        totales[i] = 0;
        for (int j = 0; j < numDias; j++) totales[i] += matriz[i][j];
    }

    int idxMax = 0, idxMin = 0;
    for (int i = 1; i < numTiendas; i++) {
        if (totales[i] > totales[idxMax]) idxMax = i;
        if (totales[i] < totales[idxMin]) idxMin = i;
    }

    cout << "Tienda con mayor venta: " << tiendas[idxMax].nombre << " con S/ " << totales[idxMax] << "\n";
    cout << "Tienda con menor venta: " << tiendas[idxMin].nombre << " con S/ " << totales[idxMin] << "\n";

    int* indices = new int[numTiendas];
    for (int i = 0; i < numTiendas; i++) indices[i] = i;
    for (int i = 0; i < numTiendas - 1; i++) {
        for (int j = 0; j < numTiendas - i - 1; j++) {
            if (totales[indices[j]] < totales[indices[j + 1]]) {
                int temp = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = temp;
            }
        }
    }

    cout << "\nRanking de Tiendas (Mayor a Menor Venta):\n";
    for (int i = 0; i < numTiendas; i++) {
        cout << i + 1 << ". " << tiendas[indices[i]].nombre << " - S/ " << totales[indices[i]] << "\n";
    }

    delete[] totales;
    delete[] indices;
}


void guardarDatos(Tienda* tiendas, int numTiendas, double** matriz, int numDias, Producto* productos, int numProductos, Empleado* empleados, int numEmpleados, Fecha* fechas) {
    
    
    bool hayArchivosGuardados = false;
    {
        ifstream consultaTiendas("tiendas.txt");
        ifstream consultaVentas("ventas.txt");
        ifstream consultaProductos("productos.txt");
        ifstream consultaEmpleados("empleados.txt");
        string linea;
        if (getline(consultaTiendas, linea)) hayArchivosGuardados = true;
        if (getline(consultaVentas, linea)) hayArchivosGuardados = true;
        if (getline(consultaProductos, linea)) hayArchivosGuardados = true;
        if (getline(consultaEmpleados, linea)) hayArchivosGuardados = true;
    }
    if (hayArchivosGuardados) {
        cout << "[Aviso] Ya existen datos guardados. Esta opcion reemplaza los cuatro archivos.\n";
        cout << "Si no cargo los datos anteriores, puede perder esos registros.\n";
        int confirmar;
        if (leerEntero("Desea reemplazarlos? (1: Si / 0: No): ", confirmar, 0, 1) == false) return;
        if (confirmar == 0) {
            cout << "Guardado cancelado. Los archivos anteriores se conservaron.\n";
            return;
        }
    }

    ofstream ft("tiendas.txt", ios::app), fv("ventas.txt", ios::app);
    ofstream fp("productos.txt", ios::app), fe("empleados.txt", ios::app);
    if (!ft || !fv || !fp || !fe) {
        cout << "[Error] No se pudieron abrir todos los archivos para guardar.\n";
        return;
    }
    ft.close(); fv.close(); fp.close(); fe.close();
    ft.open("tiendas.txt", ios::out); fv.open("ventas.txt", ios::out);
    fp.open("productos.txt", ios::out); fe.open("empleados.txt", ios::out);
    if (!ft || !fv || !fp || !fe) {
        cout << "[Error] No se pudieron preparar los archivos para guardar.\n";
        return;
    }
    
    fv.setf(ios::fixed);
    fv.precision(2);
    fp.setf(ios::fixed);
    fp.precision(2);
    fe.setf(ios::fixed);
    fe.precision(2);
    for (int i = 0; i < numTiendas; i++) {
        ft << tiendas[i].codigo << "|" << tiendas[i].nombre << "|"
            << tiendas[i].direccion << "|" << tiendas[i].distrito << "|"
            << tiendas[i].encargado << "|" << tiendas[i].estado << "\n";
    }
    for (int i = 0; i < numTiendas; i++) {
        for (int j = 0; j < numDias; j++) {
            fv << tiendas[i].codigo << "|" << fechas[j].dia << "/" << fechas[j].mes << "/";
            fv << fechas[j].anio << "|" << matriz[i][j] << "\n";
        }
    }
    for (int i = 0; i < numProductos; i++) {
        fp << productos[i].codigo << "|" << productos[i].nombre << "|"
            << productos[i].precio << "|" << productos[i].stock << "\n";
    }
    for (int i = 0; i < numEmpleados; i++) {
        fe << empleados[i].codigo << "|" << empleados[i].nombre << "|"
            << empleados[i].puesto << "|" << empleados[i].sueldo << "|"
            << empleados[i].tiendaCodigo << "\n";
    }
    ft.close(); fv.close(); fp.close(); fe.close();
    if (!ft || !fv || !fp || !fe) {
        cout << "[Error] Escritura incompleta. Revise los archivos antes de cerrar.\n";
        return;
    }
    cout << "[Exito] Tiendas, ventas, productos y empleados guardados.\n";
    if (guardarReportes(matriz, tiendas, numTiendas, numDias, fechas)) cout << "Reportes actualizados en reportes.txt.\n";
    exportarVentas(tiendas, numTiendas, matriz, numDias, fechas);
}

bool terminarLinea(ifstream& archivo) {
    string resto;
    getline(archivo, resto);
    if (archivo.bad()) return false;
    return soloEspacios(resto);
}

int contarRegistros(ifstream& archivo, int maximo) {
    int cantidad = 0;
    string linea;
    while (getline(archivo, linea)) {
        if (soloEspacios(linea)) return -1;
        cantidad++;
        if (cantidad > maximo) return -1;
    }
    if (archivo.bad()) return -1;
    archivo.clear();
    archivo.seekg(0);
    return cantidad;
}


bool cargarTienda(ifstream& archivo, Tienda& tienda, char separadorCampos) {
    int estado = 0;
    getline(archivo, tienda.codigo, separadorCampos);
    getline(archivo, tienda.nombre, separadorCampos);
    getline(archivo, tienda.direccion, separadorCampos);
    getline(archivo, tienda.distrito, separadorCampos);
    getline(archivo, tienda.encargado, separadorCampos);
    archivo >> estado;
    if (archivo.fail()) {
        return false;
    }
    if (terminarLinea(archivo) == false) {
        return false;
    }
    if (textoValido(tienda.codigo) == false) {
        return false;
    }
    if (textoValido(tienda.nombre) == false) {
        return false;
    }
    if (textoValido(tienda.direccion) == false) {
        return false;
    }
    if (textoValido(tienda.distrito) == false) {
        return false;
    }
    if (textoValido(tienda.encargado) == false) {
        return false;
    }
    if (estado != 0 && estado != 1) {
        return false;
    }
    if (estado == 1) {
        tienda.estado = true;
    }
    else {
        tienda.estado = false;
    }
    return true;
}

bool cargarProducto(ifstream& archivo, Producto& producto, char separadorCampos) {
    char separador = ' ';
    getline(archivo, producto.codigo, separadorCampos);
    getline(archivo, producto.nombre, separadorCampos);
    archivo >> producto.precio;
    archivo >> separador;
    archivo >> producto.stock;
    if (archivo.fail()) {
        return false;
    }
    if (separador != separadorCampos) {
        return false;
    }
    if (terminarLinea(archivo) == false) {
        return false;
    }
    if (textoValido(producto.codigo) == false) {
        return false;
    }
    if (textoValido(producto.nombre) == false) {
        return false;
    }
    if (producto.precio < 0 || producto.precio > 1000000000000.0) {
        return false;
    }
    if (producto.stock < 0 || producto.stock > 1000000000) {
        return false;
    }
    return true;
}

bool cargarEmpleado(ifstream& archivo, Empleado& empleado, char separadorCampos) {
    char separador = ' ';
    getline(archivo, empleado.codigo, separadorCampos);
    getline(archivo, empleado.nombre, separadorCampos);
    getline(archivo, empleado.puesto, separadorCampos);
    archivo >> empleado.sueldo;
    archivo >> separador;
    getline(archivo, empleado.tiendaCodigo);
    if (archivo.fail()) {
        return false;
    }
    if (separador != separadorCampos) {
        return false;
    }
    if (textoValido(empleado.codigo) == false) {
        return false;
    }
    if (textoValido(empleado.nombre) == false) {
        return false;
    }
    if (textoValido(empleado.puesto) == false) {
        return false;
    }
    string codigoLimpio = "";
    int cantidad = empleado.tiendaCodigo.length();
    for (int i = 0; i < cantidad; i++) {
        if (empleado.tiendaCodigo[i] != '\r') {
            codigoLimpio += empleado.tiendaCodigo[i];
        }
    }
    empleado.tiendaCodigo = codigoLimpio;
    if (textoValido(empleado.tiendaCodigo) == false) {
        return false;
    }
    if (empleado.sueldo < 0 || empleado.sueldo > 1000000000000.0) {
        return false;
    }
    return true;
}
void cargarDatosAnterior(Tienda*& tiendas, int& numTiendas, double**& matriz, int& numDias, Producto*& productos, int& numProductos, Empleado*& empleados, int& numEmpleados, Fecha*& fechas) {
    ifstream archivoTiendas("tiendas.txt");
    ifstream archivoVentas("ventas.txt");
    ifstream archivoProductos("productos.txt");
    ifstream archivoEmpleados("empleados.txt");
    if (archivoTiendas.is_open() == false || archivoVentas.is_open() == false
        || archivoProductos.is_open() == false || archivoEmpleados.is_open() == false) {
        cout << "[Error] Se necesitan tiendas.txt, ventas.txt, productos.txt y empleados.txt.\n";
        cout << "No se modificaron los datos actuales.\n";
        return;
    }

    int nuevasTiendas = 0;
    int nuevosDias = 0;
    string version;
    archivoVentas >> version;
    bool conFechas = version == "MULTITIENDA_FECHAS_V1";
    if (conFechas == false) {
        archivoVentas.clear();
        archivoVentas.seekg(0);
    }
    archivoVentas >> nuevasTiendas >> nuevosDias;
    bool valido = true;
    if (archivoVentas.fail()) {
        valido = false;
    }
    if (terminarLinea(archivoVentas) == false) {
        valido = false;
    }
    if (nuevasTiendas < 0 || nuevasTiendas > 1000) {
        valido = false;
    }
    if (nuevosDias < 0 || nuevosDias > 366) {
        valido = false;
    }
    if (nuevasTiendas == 0 && nuevosDias != 0) {
        valido = false;
    }
    int filasTiendas = contarRegistros(archivoTiendas, 1000);
    int nuevosProductos = contarRegistros(archivoProductos, 100000);
    int nuevosEmpleados = contarRegistros(archivoEmpleados, 100000);
    if (filasTiendas != nuevasTiendas || filasTiendas < 0) {
        valido = false;
    }
    if (nuevosProductos < 0 || nuevosEmpleados < 0) {
        valido = false;
    }
    if (valido == false) {
        cout << "[Error: Archivos invalidos o cantidades inconsistentes. No se modificaron los datos actuales.\n";
        return;
    }

    Fecha* fechasCargadas = new Fecha[nuevosDias]();
    if (conFechas) {
        for (int j = 0; j < nuevosDias && valido; j++) {
            archivoVentas >> fechasCargadas[j].dia >> fechasCargadas[j].mes >> fechasCargadas[j].anio;
            if (archivoVentas.fail()) valido = false;
            if (terminarLinea(archivoVentas) == false) valido = false;
            if (fechaValida(fechasCargadas[j]) == false) valido = false;
            for (int k = 0; k < j && valido; k++) {
                if (mismaFecha(fechasCargadas[k], fechasCargadas[j])) valido = false;
            }
        }
    } else if (nuevosDias > 0) {
        cout << "Archivo anterior sin fechas. Puede asignar fechas consecutivas desde el dia 1.\n";
        int confirmar;
        if (leerEntero("Asignar fechas y cargar? (1: Si / 0: Cancelar): ", confirmar, 0, 1) == false || confirmar == 0) {
            delete[] fechasCargadas;
            return;
        }
        cout << "Ingrese la fecha correspondiente al antiguo dia 1:\n";
        if (leerFecha(fechasCargadas[0]) == false) { delete[] fechasCargadas; return; }
        for (int j = 1; j < nuevosDias; j++) {
            fechasCargadas[j] = fechasCargadas[j - 1];
            avanzarFecha(fechasCargadas[j]);
            if (fechaValida(fechasCargadas[j]) == false) valido = false;
        }
    }
    if (valido == false) {
        delete[] fechasCargadas;
        cout << "Fechas invalidas. Se mantiene la sesion actual.\n";
        return;
    }

    Tienda* tiendasCargadas = new Tienda[nuevasTiendas];
    Producto* productosCargados = new Producto[nuevosProductos];
    Empleado* empleadosCargados = new Empleado[nuevosEmpleados];
    double** ventasCargadas = new double* [nuevasTiendas];
    for (int i = 0; i < nuevasTiendas; i++) {
        ventasCargadas[i] = new double[nuevosDias];
        for (int j = 0; j < nuevosDias; j++) {
            ventasCargadas[i][j] = 0;
        }
    }

    for (int i = 0; i < nuevasTiendas && valido; i++) {
        valido = cargarTienda(archivoTiendas, tiendasCargadas[i], ';');
        if (valido && existeTienda(tiendasCargadas, i, tiendasCargadas[i].codigo)) {
            valido = false;
        }
    }

    for (int i = 0; i < nuevasTiendas && valido; i++) {
        for (int j = 0; j < nuevosDias && valido; j++) {
            archivoVentas >> ventasCargadas[i][j];
            if (archivoVentas.fail()) {
                valido = false;
            }
            if (ventasCargadas[i][j] < 0 || ventasCargadas[i][j] > 1000000000000.0) {
                valido = false;
            }
        }
    }
    string sobrante;
    while (getline(archivoVentas, sobrante)) {
        if (soloEspacios(sobrante) == false) {
            valido = false;
        }
    }

    for (int i = 0; i < nuevosProductos && valido; i++) {
        valido = cargarProducto(archivoProductos, productosCargados[i], ';');
        if (valido && existeProducto(productosCargados, i, productosCargados[i].codigo)) {
            valido = false;
        }
    }
    for (int i = 0; i < nuevosEmpleados && valido; i++) {
        valido = cargarEmpleado(archivoEmpleados, empleadosCargados[i], ';');
        if (valido && existeTienda(tiendasCargadas, nuevasTiendas, empleadosCargados[i].tiendaCodigo) == false) {
            valido = false;
        }
        for (int j = 0; j < i; j++) {
            if (empleadosCargados[j].codigo == empleadosCargados[i].codigo) {
                valido = false;
            }
        }
    }

    if (valido == false) {
        for (int i = 0; i < nuevasTiendas; i++) {
            delete[] ventasCargadas[i];
        }
        delete[] fechasCargadas;
        delete[] ventasCargadas;
        delete[] tiendasCargadas;
        delete[] productosCargados;
        delete[] empleadosCargados;
        cout << "[Error] Archivo incompleto, duplicado o con datos invalidos. No se modificaron los datos actuales.\n";
        return;
    }

    for (int j = 1; j < nuevosDias; j++) {
        int k = j;
        while (k > 0 && fechaMenor(fechasCargadas[k], fechasCargadas[k - 1])) {
            Fecha auxiliar = fechasCargadas[k];
            fechasCargadas[k] = fechasCargadas[k - 1];
            fechasCargadas[k - 1] = auxiliar;
            for (int i = 0; i < nuevasTiendas; i++) {
                double monto = ventasCargadas[i][k];
                ventasCargadas[i][k] = ventasCargadas[i][k - 1];
                ventasCargadas[i][k - 1] = monto;
            }
            k--;
        }
    }

    if (matriz != nullptr) {
        for (int i = 0; i < numTiendas; i++) {
            delete[] matriz[i];
        }
        delete[] matriz;
    }
    delete[] tiendas;
    delete[] productos;
    delete[] empleados;

    delete[] fechas;
    fechas = fechasCargadas;
    tiendas = tiendasCargadas;
    matriz = ventasCargadas;
    productos = productosCargados;
    empleados = empleadosCargados;
    numTiendas = nuevasTiendas;
    numDias = nuevosDias;
    numProductos = nuevosProductos;
    numEmpleados = nuevosEmpleados;
    cout << "[Exito:Datos cargados. Se reemplazo la sesion actual.\n";
}

void ventasPorDia(double** matriz, int numTiendas, int numDias, Fecha* fechas) {
    double mayor = 0;
    for (int j = 0; j < numDias; j++) {
        double total = 0;
        for (int i = 0; i < numTiendas; i++) total += matriz[i][j];
        mostrarFecha(fechas[j]); cout << ": S/ " << total << "\n";
        if (j == 0 || total > mayor) mayor = total;
    }
    cout << "Fecha(s) con mayores ingresos:\n";
    for (int j = 0; j < numDias; j++) {
        double total = 0;
        for (int i = 0; i < numTiendas; i++) total += matriz[i][j];
        if (total == mayor) { mostrarFecha(fechas[j]); cout << " | S/ " << total << "\n"; }
    }
}

void mostrarPresentacion() {
    cout << "\n============================================\n";
    cout << "              [ SPEEDYBITE ]\n";
    cout << "                 DELIVERY\n";
    cout << "       CONTROL DE VENTAS MULTITIENDA\n";
    cout << "============================================\n";
    cout << "Lenguaje de Programacion - Grupo 4\n";
    cout << "Gabriel Mateo Murillo Rosas\n";
    cout << "Alex Cristopher Prado de la Vega\n";
    cout << "Cesar Fabrizio Vilca Matta\n";
    cout << "Nahim Jabel Ortiz Justiniano\n";
    cout << "============================================\n";
}



bool fechaValida(Fecha f) {
    if (f.anio < 1900 || f.anio > 2100 || f.mes < 1 || f.mes > 12) return false;
    int diasMes = 31;
    if (f.mes == 4 || f.mes == 6 || f.mes == 9 || f.mes == 11) diasMes = 30;
    if (f.mes == 2) {
        diasMes = 28;
        if (f.anio % 400 == 0 || (f.anio % 4 == 0 && f.anio % 100 != 0)) diasMes = 29;
    }
    return f.dia >= 1 && f.dia <= diasMes;
}


bool leerFecha(Fecha& fecha) {
    do {
        if (leerEntero("Dia: ", fecha.dia, 1, 31) == false) return false;
        if (leerEntero("Mes: ", fecha.mes, 1, 12) == false) return false;
        if (leerEntero("Anio: ", fecha.anio, 1900, 2100) == false) return false;
        if (fechaValida(fecha)) return true;
        cout << "Fecha inexistente. Ingrese nuevamente dia, mes y anio.\n";
    } while (true);
}


void mostrarFecha(Fecha fecha) {
    cout << fecha.dia << "/" << fecha.mes << "/" << fecha.anio;
}


bool mismaFecha(Fecha a, Fecha b) {
    return a.dia == b.dia && a.mes == b.mes && a.anio == b.anio;
}


void avanzarFecha(Fecha& fecha) {
    fecha.dia++;
    if (fechaValida(fecha) == false) {
        fecha.dia = 1;
        fecha.mes++;
        if (fecha.mes > 12) { fecha.mes = 1; fecha.anio++; }
    }
}


int buscarFecha(Fecha fechas[], int cantidad, Fecha fecha) {
    for (int i = 0; i < cantidad; i++) {
        if (mismaFecha(fechas[i], fecha)) return i;
    }
    return -1;
}


int agregarFecha(double**& matriz, int numTiendas, int& numDias, Fecha*& fechas, Fecha fecha) {
    if (fechaValida(fecha) == false || numTiendas == 0) return -1;
    int posicion = buscarFecha(fechas, numDias, fecha);
    if (posicion != -1) return posicion;
    if (numDias >= 366) { cout << "Limite de 366 fechas por archivo.\n"; return -1; }
    posicion = 0;
    while (posicion < numDias && fechaMenor(fechas[posicion], fecha)) posicion++;
    Fecha* nuevas = new Fecha[numDias + 1];
    for (int i = 0; i < posicion; i++) nuevas[i] = fechas[i];
    nuevas[posicion] = fecha;
    for (int i = posicion; i < numDias; i++) nuevas[i + 1] = fechas[i];
    crearMatrizVentas(matriz, numTiendas, numDias, numTiendas, numDias + 1);
    for (int i = 0; i < numTiendas; i++) {
        for (int j = numDias; j > posicion; j--) matriz[i][j] = matriz[i][j - 1];
        matriz[i][posicion] = 0.0;
    }
    delete[] fechas;
    fechas = nuevas;
    numDias++;
    return posicion;
}


void pausarYLimpiar() {
    if (cin.eof()) return;
    string pausa;
    cout << "\nPresione Enter para volver al menu...";
    getline(cin, pausa);
    if (cin.eof() == false) {
        
        
        cout << "\033[2J\033[H";
    }
}


void registrarVentaProducto(Producto* productos, int numProductos, Tienda* tiendas, int numTiendas, double**& matriz, int& numDias, Fecha*& fechas) {
    if (numProductos == 0 || numTiendas == 0) { cout << "Primero registre tiendas y productos.\n"; return; }
    string codigo;
    mostrarTiendas(tiendas, numTiendas);
    if (leerTexto("Codigo de tienda: ", codigo) == false) return;
    int tienda = -1;
    for (int i = 0; i < numTiendas; i++) if (tiendas[i].codigo == codigo) tienda = i;
    if (tienda == -1) { cout << "Tienda inexistente.\n"; return; }
    if (tiendas[tienda].estado == false) { cout << "La tienda esta suspendida.\n"; return; }
    mostrarProductos(productos, numProductos);
    if (leerTexto("Codigo de producto: ", codigo) == false) return;
    int producto = -1;
    for (int i = 0; i < numProductos; i++) if (productos[i].codigo == codigo) producto = i;
    if (producto == -1) { cout << "Producto inexistente.\n"; return; }
    if (productos[producto].stock == 0) { cout << "No hay stock.\n"; return; }
    int cantidad;
    if (leerEntero("Cantidad vendida: ", cantidad, 1, productos[producto].stock) == false) return;
    Fecha fecha;
    if (leerFecha(fecha) == false) return;
    double monto = productos[producto].precio * cantidad;
    int columna = buscarFecha(fechas, numDias, fecha);
    double anterior = 0;
    if (columna != -1) anterior = matriz[tienda][columna];
    if (monto > 1000000000000.0 - anterior) { cout << "Importe diario fuera de rango.\n"; return; }
    cout << "Se sumaran S/ " << monto << " al total diario y se descontaran " << cantidad << " unidades.\n";
    cout << "La opcion 4 reemplaza el total diario; si la usa, incluya estas ventas en el total correcto.\n";
    int confirmar;
    if (leerEntero("Confirmar venta? (1: Si / 0: No): ", confirmar, 0, 1) == false || confirmar == 0) return;
    columna = agregarFecha(matriz, numTiendas, numDias, fechas, fecha);
    if (columna == -1) return;
    matriz[tienda][columna] += monto;
    productos[producto].stock -= cantidad;
    cout << "Venta registrada. Stock restante: " << productos[producto].stock << "\n";
}


bool exportarVentas(Tienda* tiendas, int numTiendas, double** matriz, int numDias, Fecha* fechas) {
    ofstream archivo("ventas_excel.csv");
    if (archivo.is_open() == false) { cout << "No se pudo escribir ventas_excel.csv.\n"; return false; }
    archivo.setf(ios::fixed); archivo.precision(2);
    archivo << "sep=|\nCodigo|Tienda|Fecha|Monto\n";
    for (int i = 0; i < numTiendas; i++) {
        for (int j = 0; j < numDias; j++) {
            escribirCampoCSV(archivo, tiendas[i].codigo);
            archivo << "|";
            escribirCampoCSV(archivo, tiendas[i].nombre);
            archivo << "|";
            archivo << fechas[j].dia << "/" << fechas[j].mes << "/" << fechas[j].anio << "|" << matriz[i][j] << "\n";
        }
    }
    archivo.close();
    if (archivo.fail()) { cout << "Exportacion incompleta.\n"; return false; }
    cout << "Exportado: ventas_excel.csv (separador | y decimal punto).\n";
    return true;
}


void escribirCampoCSV(ofstream& archivo, string texto) {
    
    archivo << '\"';
    int cantidad = texto.length();
    for (int i = 0; i < cantidad; i++) {
        if (texto[i] == '\"') archivo << '\"';
        archivo << texto[i];
    }
    archivo << '\"';
}



bool fechaMenor(Fecha a, Fecha b) {
    if (a.anio != b.anio) return a.anio < b.anio;
    if (a.mes != b.mes) return a.mes < b.mes;
    return a.dia < b.dia;
}

void crearMatrizDinamica(double**& matriz, Tienda* tiendas, int numTiendas, int& numDias, Fecha*& fechas) {
    if (numTiendas == 0) { cout << "Primero registre una tienda.\n"; return; }
    bool hayActiva = false;
    for (int i = 0; i < numTiendas; i++) if (tiendas[i].estado) hayActiva = true;
    if (hayActiva == false) { cout << "No hay tiendas activas.\n"; return; }
    cout << "\n--- CREAR O AMPLIAR MATRIZ DE VENTAS ---\n";
    cout << "Tiendas (filas): " << numTiendas << " | Fechas actuales: " << numDias << "\n";
    cout << "Se agregan fechas de un periodo consecutivo. Los dias que ya existen se conservan.\n";
    int cantidad;
    if (leerEntero("Dias del periodo (0 para cancelar): ", cantidad, 0, 366) == false || cantidad == 0) return;
    Fecha fecha;
    cout << "Fecha inicial del periodo:\n";
    if (leerFecha(fecha) == false) return;
    Fecha* nuevas = new Fecha[cantidad];
    int cantidadNuevas = 0;
    bool valido = true;
    for (int k = 0; k < cantidad && valido; k++) {
        if (fechaValida(fecha) == false) valido = false;
        else {
            if (buscarFecha(fechas, numDias, fecha) == -1) nuevas[cantidadNuevas++] = fecha;
            avanzarFecha(fecha);
        }
    }
    if (valido == false || numDias + cantidadNuevas > 366) {
        cout << "El periodo supera el anio 2100 o el limite de 366 fechas. No se cambio la matriz.\n";
        delete[] nuevas;
        return;
    }
    if (cantidadNuevas == 0) {
        cout << "Todas esas fechas ya existen. Use la opcion 4 para corregir montos.\n";
        delete[] nuevas;
        return;
    }
    double** montos = new double*[numTiendas];
    for (int i = 0; i < numTiendas; i++) {
        montos[i] = new double[cantidadNuevas];
        for (int k = 0; k < cantidadNuevas; k++) montos[i][k] = 0.0;
    }
    cout << "Ingrese el total diario por tienda (0 si no vendio).\n";
    for (int k = 0; k < cantidadNuevas && valido; k++) {
        cout << "\nFecha: "; mostrarFecha(nuevas[k]); cout << "\n";
        for (int i = 0; i < numTiendas && valido; i++) {
            if (tiendas[i].estado) {
                valido = leerMonto(tiendas[i].codigo + " - " + tiendas[i].nombre + " (S/): ", montos[i][k]);
            }
        }
    }
    if (valido) {
        for (int k = 0; k < cantidadNuevas; k++) {
            int columna = agregarFecha(matriz, numTiendas, numDias, fechas, nuevas[k]);
            for (int i = 0; i < numTiendas; i++) matriz[i][columna] = montos[i][k];
        }
        cout << "Matriz actualizada: " << numTiendas << " tiendas x " << numDias << " dias.\n";
        cout << "Se agregaron " << cantidadNuevas << " fechas. Los montos anteriores se conservaron.\n";
    }
    else cout << "Registro interrumpido. No se cambio la matriz.\n";
    for (int i = 0; i < numTiendas; i++) delete[] montos[i];
    delete[] montos;
    delete[] nuevas;
}

void historialVentas(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas) {
    cout << "\n--- HISTORIAL DE TOTALES DIARIOS ---\n";
    cout << "Muestra los totales actuales; las correcciones reemplazan el monto anterior.\n";
    int registros = 0;
    for (int j = 0; j < numDias; j++) {
        for (int i = 0; i < numTiendas; i++) {
            if (matriz[i][j] > 0) {
                cout << "Tienda: " << tiendas[i].codigo << " - " << tiendas[i].nombre << " | Fecha: ";
                mostrarFecha(fechas[j]);
                cout << " | Monto: S/ " << matriz[i][j] << "\n";
                registros++;
            }
        }
    }
    if (registros == 0) cout << "No hay ventas mayores a cero.\n";
    else cout << "Total de registros: " << registros << "\n";
}


bool guardarReportes(double** matriz, Tienda* tiendas, int numTiendas, int numDias, Fecha* fechas) {
    ofstream archivo("reportes.txt");
    if (archivo.is_open() == false) { cout << "No se pudo escribir reportes.txt.\n"; return false; }
    archivo.setf(ios::fixed);
    archivo.precision(2);
    archivo << "REPORTES - SPEEDYBITE DELIVERY\n";
    if (matriz == nullptr || numTiendas == 0 || numDias == 0) {
        archivo << "No hay fechas registradas en la matriz.\n";
    }
    else {
        double* totales = new double[numTiendas];
        int* indices = new int[numTiendas];
        double general = 0;
        int meses = 0;
        for (int j = 0; j < numDias; j++) {
            bool repetido = false;
            for (int k = 0; k < j; k++) {
                if (fechas[k].mes == fechas[j].mes && fechas[k].anio == fechas[j].anio) repetido = true;
            }
            if (repetido == false) meses++;
        }
        archivo << "\nVENTAS Y PROMEDIOS POR TIENDA\n";
        archivo << "Los promedios incluyen todas las fechas registradas y los meses parciales.\n";
        for (int i = 0; i < numTiendas; i++) {
            indices[i] = i;
            totales[i] = 0;
            for (int j = 0; j < numDias; j++) totales[i] += matriz[i][j];
            general += totales[i];
            archivo << tiendas[i].codigo << " - " << tiendas[i].nombre << " | Total: S/ " << totales[i];
            archivo << " | Promedio diario: S/ " << totales[i] / numDias;
            archivo << " | Promedio mensual: S/ " << totales[i] / meses << "\n";
        }
        archivo << "\nTotal general: S/ " << general << "\n";
        archivo << "Promedio diario general: S/ " << general / numDias << "\n";
        archivo << "Promedio mensual general: S/ " << general / meses << "\n";
        archivo << "\nTOTALES POR MES\n";
        for (int j = 0; j < numDias; j++) {
            bool repetido = false;
            for (int k = 0; k < j; k++) {
                if (fechas[k].mes == fechas[j].mes && fechas[k].anio == fechas[j].anio) repetido = true;
            }
            if (repetido == false) {
                double totalMes = 0;
                for (int k = 0; k < numDias; k++) {
                    if (fechas[k].mes == fechas[j].mes && fechas[k].anio == fechas[j].anio) {
                        for (int i = 0; i < numTiendas; i++) totalMes += matriz[i][k];
                    }
                }
                archivo << fechas[j].mes << "/" << fechas[j].anio << ": S/ " << totalMes << "\n";
            }
        }
        archivo << "\nPARTICIPACION\n";
        for (int i = 0; i < numTiendas; i++) {
            double porcentaje = 0;
            if (general > 0) porcentaje = totales[i] * 100.0 / general;
            archivo << tiendas[i].nombre << ": " << porcentaje << "%\n";
        }
        for (int i = 0; i < numTiendas - 1; i++) {
            for (int j = 0; j < numTiendas - i - 1; j++) {
                if (totales[indices[j]] < totales[indices[j + 1]]) {
                    int auxiliar = indices[j];
                    indices[j] = indices[j + 1];
                    indices[j + 1] = auxiliar;
                }
            }
        }
        archivo << "\nRANKING POR VENTAS\n";
        for (int i = 0; i < numTiendas; i++) archivo << i + 1 << ". " << tiendas[indices[i]].nombre << " | S/ " << totales[indices[i]] << "\n";
        int tiendaMayor = 0, tiendaMenor = 0;
        for (int i = 1; i < numTiendas; i++) {
            if (totales[i] > totales[tiendaMayor]) tiendaMayor = i;
            if (totales[i] < totales[tiendaMenor]) tiendaMenor = i;
        }
        archivo << "Tienda con mayor venta: " << tiendas[tiendaMayor].nombre << " | S/ " << totales[tiendaMayor] << "\n";
        archivo << "Tienda con menor venta: " << tiendas[tiendaMenor].nombre << " | S/ " << totales[tiendaMenor] << "\n";
        double mayor = 0, menor = 0;
        bool hayVentas = false;
        int tm = 0, dm = 0, tn = 0, dn = 0;
        for (int i = 0; i < numTiendas; i++) {
            for (int j = 0; j < numDias; j++) {
                if (matriz[i][j] <= 0) continue;
                if (hayVentas == false || matriz[i][j] > mayor) { mayor = matriz[i][j]; tm = i; dm = j; }
                if (hayVentas == false || matriz[i][j] < menor) { menor = matriz[i][j]; tn = i; dn = j; }
                hayVentas = true;
            }
        }
        if (hayVentas) {
            archivo << "\nSolo montos mayores a cero.\n";
            archivo << "\nVenta maxima: S/ " << mayor << " | Tienda: " << tiendas[tm].nombre << " | Fecha: ";
            archivo << fechas[dm].dia << "/" << fechas[dm].mes << "/" << fechas[dm].anio << "\n";
            archivo << "Venta minima: S/ " << menor << " | Tienda: " << tiendas[tn].nombre << " | Fecha: ";
            archivo << fechas[dn].dia << "/" << fechas[dn].mes << "/" << fechas[dn].anio << "\n";
        }
        else archivo << "No hay ventas mayores a cero.\n";
        archivo << "\nVENTAS POR DIA\n";
        double mayorDia = 0;
        for (int j = 0; j < numDias; j++) {
            double totalDia = 0;
            for (int i = 0; i < numTiendas; i++) totalDia += matriz[i][j];
            if (totalDia > mayorDia) mayorDia = totalDia;
            archivo << fechas[j].dia << "/" << fechas[j].mes << "/" << fechas[j].anio << ": S/ " << totalDia << "\n";
        }
        archivo << "Fecha(s) con mayores ingresos:\n";
        for (int j = 0; j < numDias; j++) {
            double totalDia = 0;
            for (int i = 0; i < numTiendas; i++) totalDia += matriz[i][j];
            if (totalDia == mayorDia) archivo << fechas[j].dia << "/" << fechas[j].mes << "/" << fechas[j].anio << " | S/ " << totalDia << "\n";
        }
        archivo << "\nDETALLE POR TIENDA Y FECHA (tienda|fecha|monto, incluidos ceros)\n";
        for (int j = 0; j < numDias; j++) {
            for (int i = 0; i < numTiendas; i++) {
                archivo << tiendas[i].codigo << " - " << tiendas[i].nombre << "|";
                archivo << fechas[j].dia << "/" << fechas[j].mes << "/" << fechas[j].anio << "|" << matriz[i][j] << "\n";
            }
        }

        int anchoTienda = 20;
        for (int i = 0; i < numTiendas; i++) {
            string etiqueta = tiendas[i].codigo + " - " + tiendas[i].nombre;
            int largo = etiqueta.length();
            if (largo + 2 > anchoTienda) anchoTienda = largo + 2;
        }
        int fechasPorBloque = (118 - anchoTienda) / 19;
        if (fechasPorBloque < 1) fechasPorBloque = 1;
        archivo << "\n--- VENTAS POR TIENDA Y FECHA ---\n";
        archivo << "Las casillas sin venta se consideran cero.\n";
        for (int inicio = 0; inicio < numDias; inicio += fechasPorBloque) {
            int fin = inicio + fechasPorBloque;
            if (fin > numDias) fin = numDias;
            archivo << "\nFechas " << inicio + 1 << " a " << fin << " de " << numDias << ":\n";
            archivo << "Tienda";
            for (int espacio = 6; espacio < anchoTienda; espacio++) archivo << " ";
            for (int j = inicio; j < fin; j++) {
                archivo << " |    ";
                if (fechas[j].dia < 10) archivo << "0";
                archivo << fechas[j].dia << "/";
                if (fechas[j].mes < 10) archivo << "0";
                archivo << fechas[j].mes << "/" << fechas[j].anio << "   ";
            }
            archivo << "\n";
            for (int espacio = 0; espacio < anchoTienda; espacio++) archivo << "-";
            for (int j = inicio; j < fin; j++) archivo << "-+-----------------";
            archivo << "\n";
            for (int i = 0; i < numTiendas; i++) {
                string etiqueta = tiendas[i].codigo + " - " + tiendas[i].nombre;
                archivo << etiqueta;
                int largo = etiqueta.length();
                for (int espacio = largo; espacio < anchoTienda; espacio++) archivo << " ";
                for (int j = inicio; j < fin; j++) {
                    archivo << " | ";
                    archivo.width(16);
                    archivo << matriz[i][j];
                }
                archivo << "\n";
            }
        }
        delete[] totales;
        delete[] indices;
    }
    archivo.close();
    if (archivo.fail()) { cout << "Escritura incompleta de reportes.txt.\n"; return false; }
    return true;
}


bool cargarVenta(ifstream& archivo, string& codigo, Fecha& fecha, double& monto) {
    char sep1 = ' ', sep2 = ' ', sep3 = ' ';
    getline(archivo, codigo, '|');
    archivo >> fecha.dia >> sep1 >> fecha.mes >> sep2 >> fecha.anio >> sep3 >> monto;
    if (archivo.fail() || sep1 != '/' || sep2 != '/' || sep3 != '|') return false;
    if (terminarLinea(archivo) == false || textoValido(codigo) == false || fechaValida(fecha) == false) return false;
    return monto >= 0 && monto <= 1000000000000.0;
}

void cargarDatos(Tienda*& tiendas, int& numTiendas, double**& matriz, int& numDias, Producto*& productos, int& numProductos, Empleado*& empleados, int& numEmpleados, Fecha*& fechas) {
    ifstream archivoTiendas("tiendas.txt");
    ifstream archivoVentas("ventas.txt");
    ifstream archivoProductos("productos.txt");
    ifstream archivoEmpleados("empleados.txt");
    if (!archivoTiendas || !archivoVentas || !archivoProductos || !archivoEmpleados) {
        cout << "[Error] Se necesitan tiendas.txt, ventas.txt, productos.txt y empleados.txt.\n";
        cout << "No se modificaron los datos actuales.\n";
        return;
    }
    string primera;
    getline(archivoVentas, primera);
    bool formatoAnterior = false;
    if (primera == "MULTITIENDA_FECHAS_V1" || primera == "MULTITIENDA_FECHAS_V1\r") formatoAnterior = true;
    else if (primera.length() > 0) {
        formatoAnterior = true;
        int largo = primera.length();
        for (int i = 0; i < largo; i++) if (primera[i] == '|') formatoAnterior = false;
    }
    archivoVentas.clear();
    archivoVentas.seekg(0);
    if (formatoAnterior) {
        archivoTiendas.close(); archivoVentas.close(); archivoProductos.close(); archivoEmpleados.close();
        cargarDatosAnterior(tiendas, numTiendas, matriz, numDias, productos, numProductos, empleados, numEmpleados, fechas);
        return;
    }
    int nuevasTiendas = contarRegistros(archivoTiendas, 1000);
    int nuevasVentas = contarRegistros(archivoVentas, 366000);
    int nuevosProductos = contarRegistros(archivoProductos, 100000);
    int nuevosEmpleados = contarRegistros(archivoEmpleados, 100000);
    if (nuevasTiendas < 0 || nuevasVentas < 0 || nuevosProductos < 0 || nuevosEmpleados < 0) {
        cout << "[Error] Lineas vacias, lectura fallida o demasiados registros. No se modificaron los datos actuales.\n";
        return;
    }
    Tienda* tiendasCargadas = new Tienda[nuevasTiendas];
    Producto* productosCargados = new Producto[nuevosProductos];
    Empleado* empleadosCargados = new Empleado[nuevosEmpleados];
    string* codigosVenta = new string[nuevasVentas];
    Fecha* fechasVenta = new Fecha[nuevasVentas];
    double* montosVenta = new double[nuevasVentas];
    Fecha* fechasCargadas = new Fecha[366];
    double** ventasCargadas = nullptr;
    int nuevosDias = 0;
    bool valido = true;
    for (int i = 0; i < nuevasTiendas && valido; i++) {
        valido = cargarTienda(archivoTiendas, tiendasCargadas[i], '|');
        if (valido && existeTienda(tiendasCargadas, i, tiendasCargadas[i].codigo)) valido = false;
    }
    for (int i = 0; i < nuevasVentas && valido; i++) {
        valido = cargarVenta(archivoVentas, codigosVenta[i], fechasVenta[i], montosVenta[i]);
        if (valido && buscarFecha(fechasCargadas, nuevosDias, fechasVenta[i]) == -1) {
            if (nuevosDias >= 366) valido = false;
            else fechasCargadas[nuevosDias++] = fechasVenta[i];
        }
    }
    for (int i = 0; i < nuevosProductos && valido; i++) {
        valido = cargarProducto(archivoProductos, productosCargados[i], '|');
        if (valido && existeProducto(productosCargados, i, productosCargados[i].codigo)) valido = false;
    }
    for (int i = 0; i < nuevosEmpleados && valido; i++) {
        valido = cargarEmpleado(archivoEmpleados, empleadosCargados[i], '|');
        if (valido && existeTienda(tiendasCargadas, nuevasTiendas, empleadosCargados[i].tiendaCodigo) == false) valido = false;
        for (int j = 0; j < i && valido; j++) {
            if (empleadosCargados[j].codigo == empleadosCargados[i].codigo) valido = false;
        }
    }
    if (valido) {
        for (int i = 1; i < nuevosDias; i++) {
            Fecha actual = fechasCargadas[i];
            int j = i - 1;
            while (j >= 0 && fechaMenor(actual, fechasCargadas[j])) {
                fechasCargadas[j + 1] = fechasCargadas[j];
                j--;
            }
            fechasCargadas[j + 1] = actual;
        }
        ventasCargadas = new double*[nuevasTiendas];
        for (int i = 0; i < nuevasTiendas; i++) {
            ventasCargadas[i] = new double[nuevosDias];
            for (int j = 0; j < nuevosDias; j++) ventasCargadas[i][j] = -1.0;
        }
        for (int k = 0; k < nuevasVentas && valido; k++) {
            int fila = -1;
            for (int i = 0; i < nuevasTiendas; i++) if (tiendasCargadas[i].codigo == codigosVenta[k]) fila = i;
            int columna = buscarFecha(fechasCargadas, nuevosDias, fechasVenta[k]);
            if (fila == -1 || columna == -1) valido = false;
            else if (ventasCargadas[fila][columna] != -1.0) valido = false;
            else ventasCargadas[fila][columna] = montosVenta[k];
        }
        for (int i = 0; i < nuevasTiendas; i++) {
            for (int j = 0; j < nuevosDias; j++) if (ventasCargadas[i][j] == -1.0) ventasCargadas[i][j] = 0.0;
        }
    }
    delete[] codigosVenta;
    delete[] fechasVenta;
    delete[] montosVenta;
    if (valido == false) {
        if (ventasCargadas != nullptr) {
            for (int i = 0; i < nuevasTiendas; i++) delete[] ventasCargadas[i];
            delete[] ventasCargadas;
        }
        delete[] fechasCargadas;
        delete[] tiendasCargadas;
        delete[] productosCargados;
        delete[] empleadosCargados;
        cout << "[Error] Archivos incompletos, repetidos o con datos invalidos. No se modificaron los datos actuales.\n";
        return;
    }
    if (matriz != nullptr) {
        for (int i = 0; i < numTiendas; i++) delete[] matriz[i];
        delete[] matriz;
    }
    delete[] tiendas;
    delete[] productos;
    delete[] empleados;
    delete[] fechas;
    tiendas = tiendasCargadas;
    productos = productosCargados;
    empleados = empleadosCargados;
    matriz = ventasCargadas;
    fechas = fechasCargadas;
    numTiendas = nuevasTiendas;
    numProductos = nuevosProductos;
    numEmpleados = nuevosEmpleados;
    numDias = nuevosDias;
    cout << "[Exito] Datos cargados. Se reemplazo la sesion actual.\n";
}

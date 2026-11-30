#include <iostream>
#include <string>
#include <fstream>

using namespace std;
//estructuras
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
//funciones prototipadas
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
void registrarVentas(double** matriz, Tienda* tiendas, int numTiendas, int numDias);
void mostrarMatrizVentas(double** matriz, Tienda* tiendas, int numTiendas, int numDias);

bool existeProducto(Producto* productos, int tam, string codigo);
void registrarProducto(Producto*& productos, int& tam);
void mostrarProductos(Producto* productos, int tam);

void registrarEmpleado(Empleado*& empleados, int& tam, Tienda* tiendas, int numTiendas);
void mostrarEmpleados(Empleado* empleados, int tam);


void calcularVentasPorTienda(double** matriz, Tienda* tiendas, int numTiendas, int numDias);
void calcularPromedios(double** matriz, Tienda* tiendas, int numTiendas, int numDias);
void ventaMaximaMinima(double** matriz, Tienda* tiendas, int numTiendas, int numDias);
void totalGeneralYParticipacion(double** matriz, Tienda* tiendas, int numTiendas, int numDias);


void reportesSistema(double** matriz, Tienda* tiendas, int numTiendas, int numDias);
void ventasPorDia(double** matriz, int numTiendas, int numDias);
void mostrarPresentacion();

void guardarDatos(Tienda* tiendas, int numTiendas, double** matriz, int numDias, Producto* productos, int numProductos, Empleado* empleados, int numEmpleados);
void cargarDatos(Tienda*& tiendas, int& numTiendas, double**& matriz, int& numDias, Producto*& productos, int& numProductos, Empleado*& empleados, int& numEmpleados);

void menuTiendas(Tienda*& tiendas, int& numTiendas, double**& matrizVentas, int numDias);
void menuVentas(Tienda* tiendas, int numTiendas, double**& matrizVentas, int& numDias);
void menuReportes(Tienda* tiendas, int numTiendas, double** matrizVentas, int numDias);
void menuProductos(Producto*& productos, int& numProductos);
void menuEmpleados(Empleado*& empleados, int& numEmpleados, Tienda* tiendas, int numTiendas);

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

    int opcion;

    do {
        cout << "\n============================================\n";
		cout << "---------------Sistema multitienda---------------\n";
        cout << "============================================\n";
        cout << "1. Registrar tienda\n";
        cout << "2. Mostrar tiendas\n";
        cout << "3. Modificar tienda\n";
        cout << "4. Registrar ventas\n";
        cout << "5. Mostrar matriz de ventas\n";
        cout << "6. Consultar reportes\n";
        cout << "7. Gestionar productos\n";
        cout << "8. Gestionar empleados\n";
        cout << "9. Guardar datos\n";
        cout << "10. Cargar datos\n";
        cout << "0. Salir\n";
        if (leerEntero("Seleccione una opcion: ", opcion, 0, 10) == false) break;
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
                cout << "Error:: Primero debe registrar al menos una tienda.\n";
                break;
            }
            int nuevosDias;
            if (leerEntero("Numero de dias a evaluar: ", nuevosDias, 1, 366) == false) break;
            crearMatrizVentas(matrizVentas, numTiendas, numDias, numTiendas, nuevosDias);
            numDias = nuevosDias;
            registrarVentas(matrizVentas, tiendas, numTiendas, numDias);
            break;
        }
        case 5:
            mostrarMatrizVentas(matrizVentas, tiendas, numTiendas, numDias);
            break;
        case 6:
            menuReportes(tiendas, numTiendas, matrizVentas, numDias);
            break;
        case 7:
            menuProductos(productos, numProductos);
            break;
        case 8:
            menuEmpleados(empleados, numEmpleados, tiendas, numTiendas);
            break;
        case 9:
            guardarDatos(tiendas, numTiendas, matrizVentas, numDias, productos, numProductos, empleados, numEmpleados);
            break;
        case 10:
            cargarDatos(tiendas, numTiendas, matrizVentas, numDias, productos, numProductos, empleados, numEmpleados);
            break;
        case 0:
            cout << "Saliendo del sistema...\n";
            break;
        }
    } while (opcion != 0);


    // Liberar memoria
    delete[] tiendas;
    delete[] productos;
    delete[] empleados;
    if (matrizVentas != nullptr) {
        for (int i = 0; i < numTiendas; i++) delete[] matrizVentas[i];
        delete[] matrizVentas;
    }

    return 0;
}

//desarrollo de funciones prototipadas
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
    } while (opcion != 0 && cin.eof() == false);
}

void menuVentas(Tienda* tiendas, int numTiendas, double**& matrizVentas, int& numDias) {
    int opcion;
    do {
        cout << "\n--- GESTION DE VENTAS ---\n";
        cout << "1. Configurar dias y registrar ventas\n2. Consultar ventas por tienda y dia\n0. Volver\n";
        if (leerEntero("Seleccione una opcion: ", opcion, 0, 2) == false) return;
        switch (opcion) {
        case 1: {
            if (numTiendas == 0) {
                cout << "[Error] Primero debe registrar al menos una tienda.\n";
                break;
            }
            int nuevosDias;
            if (leerEntero("Numero de dias a evaluar: ", nuevosDias, 1, 366) == false) return;
            crearMatrizVentas(matrizVentas, numTiendas, numDias, numTiendas, nuevosDias);
            numDias = nuevosDias;
            registrarVentas(matrizVentas, tiendas, numTiendas, numDias);
            break;
        }
        case 2:
            mostrarMatrizVentas(matrizVentas, tiendas, numTiendas, numDias);
            break;
        }
    } while (opcion != 0 && cin.eof() == false);
}

void menuReportes(Tienda* tiendas, int numTiendas, double** matrizVentas, int numDias) {
    int opcion;
    do {
        cout << "\n--- Reporte ---\n";
        cout << "1. Ventas por tienda y promedios\n";
        cout << "2. Venta maxima y minima\n";
        cout << "3. Total general y participacion\n";
        cout << "4. Mayor y menor venta y ranking\n";
        cout << "5. Ventas por dia y dia de mayores ingresos\n0. Volver\n";
        if (leerEntero("Seleccione una opcion: ", opcion, 0, 5) == false) return;
        if (opcion != 0 && (matrizVentas == nullptr || numDias == 0)) {
            cout << "[Aviso] Primero debe registrar ventas.\n";
        }
        else {
            switch (opcion) {
            case 1:
                calcularVentasPorTienda(matrizVentas, tiendas, numTiendas, numDias);
                calcularPromedios(matrizVentas, tiendas, numTiendas, numDias);
                break;
            case 2:
                ventaMaximaMinima(matrizVentas, tiendas, numTiendas, numDias);
                break;
            case 3:
                totalGeneralYParticipacion(matrizVentas, tiendas, numTiendas, numDias);
                break;
            case 4:
                reportesSistema(matrizVentas, tiendas, numTiendas, numDias);
                break;
            case 5:
                ventasPorDia(matrizVentas, numTiendas, numDias);
                break;
            }
        }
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
        if (texto[i] == ';' || texto[i] == '\n') {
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

void registrarVentas(double** matriz, Tienda* tiendas, int numTiendas, int numDias) {
    bool hayActiva = false;
    for (int i = 0; i < numTiendas; i++) if (tiendas[i].estado) hayActiva = true;
    if (!hayActiva) { cout << "[Error] No hay tiendas activas.\n"; return; }
    int opc;
    do {
        cout << "\n--- REGISTRAR VENTAS ---\n";
        mostrarTiendas(tiendas, numTiendas);
        string codigo;
        if (leerTexto("Codigo de tienda: ", codigo) == false) return;
        int indice = -1;
        for (int i = 0; i < numTiendas; i++) {
            if (tiendas[i].codigo == codigo) { indice = i; break; }
        }
        if (indice == -1) {
            cout << "[Error] Tienda no encontrada.\n";
        }
        else if (!tiendas[indice].estado) {
            cout << "[Error] La tienda esta suspendida.\n";
        }
        else {
            int dia;
            double monto;
            cout << "Dias disponibles: 1 a " << numDias << "\n";
            if (leerEntero("Dia: ", dia, 1, numDias) == false) return;
            if (leerMonto("Monto total vendido en ese dia (reemplaza el anterior): ", monto) == false) return;
            matriz[indice][dia - 1] = monto;
            cout << "[Exito] Venta registrada.\n";
        }
        if (leerEntero("Desea registrar otra venta? (1: Si / 0: No): ", opc, 0, 1) == false) return;
    } while (opc == 1);
}

void mostrarMatrizVentas(double** matriz, Tienda* tiendas, int numTiendas, int numDias) {
    if (matriz == nullptr || numDias == 0) { cout << "Matriz no inicializada.\n"; return; }
    cout << "\n--- MATRIZ DE VENTAS ---\n" << "Tienda\\Dia\t";
    for (int d = 1; d <= numDias; d++) cout << "D" << d << "\t";
    cout << "\n";
    for (int i = 0; i < numTiendas; i++) {
        cout << tiendas[i].codigo << "\t\t";
        for (int j = 0; j < numDias; j++) {
            cout << matriz[i][j] << "\t";
        }
        cout << "\n";
    }
}

// --- GESTIÓN DE PRODUCTOS ---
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

void calcularPromedios(double** matriz, Tienda* tiendas, int numTiendas, int numDias) {
    if (matriz == nullptr || numTiendas == 0 || numDias == 0) {
        cout << "No hay ventas para calcular promedios.\n";
        return;
    }
    cout << "\n--- Promedios de ventas ---\n";
    double totalGlobal = 0;
    for (int i = 0; i < numTiendas; i++) {
        double totalTienda = 0;
        for (int j = 0; j < numDias; j++) {
            totalTienda += matriz[i][j];
        }
        totalGlobal += totalTienda;
        cout << "Tienda: " << tiendas[i].nombre << " (" << tiendas[i].codigo << ")";
        cout << " | Promedio diario: S/ " << totalTienda / numDias << "\n";
    }
    cout << "Promedio diario general: S/ " << totalGlobal / numDias << "\n";
    cout << "Total del periodo: S/ " << totalGlobal << "\n";
    if (numDias < 28) {
        cout << "Promedio mensual no calculado: el periodo no contiene un mes completo.\n";
        return;
    }
    // Un mes completo tiene al menos 28 dias. Sin fechas, el usuario identifica los meses.
    int maximoMeses = numDias / 28;
    if (maximoMeses > 12) maximoMeses = 12;
    int meses;
    cout << "El calculo mensual requiere un periodo de meses completos.\n";
    cout << "Si el periodo incluye meses incompletos, seleccione 0.\n";
    if (leerEntero("Cantidad de meses completos que representa el periodo (0: No corresponde): ", meses, 0, maximoMeses) == false) return;
    if (meses == 0) {
        cout << "No se calculo el promedio mensual.\n";
        return;
    }
    for (int i = 0; i < numTiendas; i++) {
        double totalTienda = 0;
        for (int j = 0; j < numDias; j++) totalTienda += matriz[i][j];
        cout << "Tienda: " << tiendas[i].nombre << " | Promedio mensual: S/ " << totalTienda / meses << "\n";
    }
    cout << "Promedio mensual general (" << meses << " meses declarados): S/ " << totalGlobal / meses << "\n";
}

void ventaMaximaMinima(double** matriz, Tienda* tiendas, int numTiendas, int numDias) {
    double maxV = matriz[0][0], minV = matriz[0][0];
    int tMax = 0, dMax = 0, tMin = 0, dMin = 0;

    for (int i = 0; i < numTiendas; i++) {
        for (int j = 0; j < numDias; j++) {
            if (matriz[i][j] > maxV) { maxV = matriz[i][j]; tMax = i; dMax = j; }
            if (matriz[i][j] < minV) { minV = matriz[i][j]; tMin = i; dMin = j; }
        }
    }
    cout << "\n--- Venta maxima y minima---\n";
    cout << "Venta Maxima: S/ " << maxV << " en la tienda " << tiendas[tMax].nombre << " el Dia " << (dMax + 1) << "\n";
    cout << "Venta Minima: S/ " << minV << " en la tienda " << tiendas[tMin].nombre << " el Dia " << (dMin + 1) << "\n";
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


void guardarDatos(Tienda* tiendas, int numTiendas, double** matriz, int numDias, Producto* productos, int numProductos, Empleado* empleados, int numEmpleados) {
    // Guardar reemplaza la sesion completa, incluso los registros vacios.
    // Comprobar primero si ya existen archivos para no borrarlos sin aviso.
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
    // Mostrar los montos igual que en consola: dos decimales.
    fv.setf(ios::fixed);
    fv.precision(2);
    fp.setf(ios::fixed);
    fp.precision(2);
    fe.setf(ios::fixed);
    fe.precision(2);
    for (int i = 0; i < numTiendas; i++) {
        ft << tiendas[i].codigo << ";" << tiendas[i].nombre << ";"
            << tiendas[i].direccion << ";" << tiendas[i].distrito << ";"
            << tiendas[i].encargado << ";" << tiendas[i].estado << "\n";
    }
    fv << numTiendas << " " << numDias << "\n";
    for (int i = 0; i < numTiendas; i++) {
        for (int j = 0; j < numDias; j++) fv << matriz[i][j] << " ";
        fv << "\n";
    }
    for (int i = 0; i < numProductos; i++) {
        fp << productos[i].codigo << ";" << productos[i].nombre << ";"
            << productos[i].precio << ";" << productos[i].stock << "\n";
    }
    for (int i = 0; i < numEmpleados; i++) {
        fe << empleados[i].codigo << ";" << empleados[i].nombre << ";"
            << empleados[i].puesto << ";" << empleados[i].sueldo << ";"
            << empleados[i].tiendaCodigo << "\n";
    }
    ft.close(); fv.close(); fp.close(); fe.close();
    if (!ft || !fv || !fp || !fe) {
        cout << "[Error] Escritura incompleta. Revise los archivos antes de cerrar.\n";
        return;
    }
    cout << "[Exito] Tiendas, ventas, productos y empleados guardados.\n";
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


bool cargarTienda(ifstream& archivo, Tienda& tienda) {
    int estado = 0;
    getline(archivo, tienda.codigo, ';');
    getline(archivo, tienda.nombre, ';');
    getline(archivo, tienda.direccion, ';');
    getline(archivo, tienda.distrito, ';');
    getline(archivo, tienda.encargado, ';');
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

bool cargarProducto(ifstream& archivo, Producto& producto) {
    char separador = ' ';
    getline(archivo, producto.codigo, ';');
    getline(archivo, producto.nombre, ';');
    archivo >> producto.precio;
    archivo >> separador;
    archivo >> producto.stock;
    if (archivo.fail()) {
        return false;
    }
    if (separador != ';') {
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

bool cargarEmpleado(ifstream& archivo, Empleado& empleado) {
    char separador = ' ';
    getline(archivo, empleado.codigo, ';');
    getline(archivo, empleado.nombre, ';');
    getline(archivo, empleado.puesto, ';');
    archivo >> empleado.sueldo;
    archivo >> separador;
    getline(archivo, empleado.tiendaCodigo);
    if (archivo.fail()) {
        return false;
    }
    if (separador != ';') {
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
void cargarDatos(Tienda*& tiendas, int& numTiendas, double**& matriz, int& numDias, Producto*& productos, int& numProductos, Empleado*& empleados, int& numEmpleados) {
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
        valido = cargarTienda(archivoTiendas, tiendasCargadas[i]);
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
        valido = cargarProducto(archivoProductos, productosCargados[i]);
        if (valido && existeProducto(productosCargados, i, productosCargados[i].codigo)) {
            valido = false;
        }
    }
    for (int i = 0; i < nuevosEmpleados && valido; i++) {
        valido = cargarEmpleado(archivoEmpleados, empleadosCargados[i]);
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
        delete[] ventasCargadas;
        delete[] tiendasCargadas;
        delete[] productosCargados;
        delete[] empleadosCargados;
        cout << "[Error] Archivo incompleto, duplicado o con datos invalidos. No se modificaron los datos actuales.\n";
        return;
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

void ventasPorDia(double** matriz, int numTiendas, int numDias) {
    if (matriz == nullptr || numTiendas == 0 || numDias == 0) {
        cout << "No hay ventas registradas.\n";
        return;
    }
    cout << "\n--- VENTAS TOTALES POR DIA ---\n";
    double mayorIngreso = 0;
    for (int dia = 0; dia < numDias; dia++) {
        double totalDia = 0;
        for (int tienda = 0; tienda < numTiendas; tienda++) {
            totalDia += matriz[tienda][dia];
        }
        cout << "Dia " << (dia + 1) << ": S/ " << totalDia << "\n";
        if (dia == 0 || totalDia > mayorIngreso) mayorIngreso = totalDia;
    }
    // Mostrar todos los dias empatados, no solamente el primero.
    cout << "Dia(s) con mayores ingresos: ";
    for (int dia = 0; dia < numDias; dia++) {
        double totalDia = 0;
        for (int tienda = 0; tienda < numTiendas; tienda++) {
            totalDia += matriz[tienda][dia];
        }
        if (totalDia == mayorIngreso) cout << (dia + 1) << " ";
    }
    cout << "| Total por dia: S/ " << mayorIngreso << "\n";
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

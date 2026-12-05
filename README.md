# SpeedyBite Delivery — Sistema multitienda

**Versión estable 2.0.0 · Rama principal: `main`**

Aplicación académica de consola en C++ para administrar tiendas, registrar sus ventas diarias con fechas ingresadas por el usuario y comparar los resultados. Utiliza estructuras, funciones, arreglos dinámicos y una matriz de ventas.

## Descargar y ejecutar

Requiere Git y un compilador de C++17, como g++.

```bash
git clone https://github.com/Zarek24/tp-multi_tienda.git
cd tp-multi_tienda
g++ -std=c++17 -Wall -Wextra -Wpedantic multitienda.cpp -o multitienda
./multitienda
```

En Windows, después de compilar, ejecuta `multitienda.exe`. Las extensiones de C++ de Visual Studio Code requieren un compilador instalado.

Para actualizar una copia existente de la rama principal:

```bash
git switch main
git pull --ff-only origin main
g++ -std=c++17 multitienda.cpp -o multitienda
./multitienda
```

## Menú principal

| Opción | Función |
|---|---|
| 1 | Registrar tienda |
| 2 | Mostrar tiendas |
| 3 | Modificar tienda, suspenderla o reactivarla |
| 4 | Registrar o corregir total diario |
| 5 | Mostrar matriz de ventas |
| 6 | Consultar reportes |
| 7 | Gestionar productos |
| 8 | Gestionar empleados |
| 9 | Guardar datos |
| 10 | Cargar datos |
| 11 | Vender producto y descontar stock |
| 12 | Exportar ventas para Excel |
| 0 | Salir |

Las consultas y operaciones permiten volver al menú presionando Enter. Los submenús incluyen la opción 0 para volver.

## Cómo registrar ventas

1. Registra una tienda con la opción 1.
2. Selecciona la opción 4 e ingresa su código, la fecha y el total vendido.
3. Consulta la matriz con la opción 5: las filas representan tiendas y las columnas, fechas.
4. Guarda con la opción 9 antes de salir.
5. Al iniciar otra sesión, selecciona la opción 10 para recuperar los datos.

La matriz se crea y amplía al incorporar fechas o tiendas; conserva los montos anteriores. Las fechas se ingresan manualmente y se muestran en el orden en que fueron registradas. Las casillas sin ventas contienen cero. El límite es de 1000 tiendas y 366 fechas distintas.

La opción 4 **reemplaza el total de una tienda en una fecha**, previa confirmación si la fecha ya existe. La opción 11 suma el importe de los productos vendidos al total de esa fecha y descuenta unidades del stock. No registres el mismo importe dos veces. El catálogo y el stock de productos son generales, sin inventario separado por tienda.

## Reportes disponibles

- Total vendido por tienda.
- Promedio por fecha registrada y por mes registrado.
- Venta diaria máxima y mínima, con tienda y fecha.
- Total general y participación de cada tienda.
- Tienda con mayor venta, tienda con menor venta y ranking.
- Ventas por fecha y fechas con mayores ingresos.

Los promedios consideran las fechas y meses presentes en la matriz; un mes parcial cuenta como un mes. El ranking compara ingresos por ventas, sin descontar costos ni calcular utilidad.

## Guardado y carga

El guardado y la carga son **manuales**. Los archivos se leen y escriben en la carpeta desde la que se ejecuta el programa.

| Archivo | Contenido |
|---|---|
| `tiendas.txt` | Código, tienda, dirección, distrito, encargado y estado |
| `ventas.txt` | Identificador de formato, dimensiones, fechas y matriz de montos |
| `productos.txt` | Código, nombre, precio y stock |
| `empleados.txt` | Código, nombre, puesto, sueldo y código de tienda |
| `ventas_excel.csv` | Exportación de código de tienda, nombre, fecha y monto |

Los registros de tiendas, productos y empleados usan `;` como separador y no llevan encabezados. El estado es 1 para activa y 0 para suspendida; los campos de texto no admiten `;`.

El archivo de ventas comienza con `MULTITIENDA_FECHAS_V1`, seguido de las cantidades de tiendas y fechas, las fechas y los montos por tienda.

La opción 10 requiere los cuatro TXT, incluso cuando productos o empleados estén vacíos. Valida los datos antes de reemplazar la sesión. La opción 9 solicita confirmación si encuentra datos guardados y reemplaza los cuatro TXT; carga primero los datos anteriores si deseas conservarlos. Salir no guarda automáticamente.

Los archivos antiguos sin fechas del formato admitido por el cargador permiten asignar una fecha inicial. Otros formatos, como los TXT con separador `|`, no deben mezclarse con esta versión.

## Exportación para Excel

La opción 12 genera `ventas_excel.csv`; también se actualiza al guardar. En Excel utiliza **Datos → Desde texto/CSV**, selecciona `;` como delimitador y configura el punto como separador decimal al importar los montos. La exportación sirve para consulta y no sustituye los cuatro TXT necesarios para cargar el sistema.

## Implementación y validación

- Bibliotecas: `iostream`, `string` y `fstream`.
- Estructuras: `Fecha`, `Tienda`, `Producto` y `Empleado`.
- Arreglos dinámicos para registros y matriz dinámica para montos.
- Validación de fechas, códigos duplicados, campos vacíos, montos y stock.
- Compilación sin advertencias con g++ C++17 y 13 pruebas de funcionamiento aprobadas, incluidas persistencia entre ejecuciones, ampliación de matriz y ventas de productos.

La rama `revision/guardado-g4` conserva la base de código de esta versión estable. El código fuente para compilar está en [multitienda.cpp](multitienda.cpp).

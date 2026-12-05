# SpeedyBite Delivery — Rama de pruebas

Esta rama, **`revision/guardado-g4`**, integra las mejoras del grupo sobre la versión estable. La versión estable sigue disponible en [main](https://github.com/Zarek24/tp-multi_tienda/tree/main).

## Ejecutar esta versión

Requiere Git y un compilador de C++17.

```bash
git clone --branch revision/guardado-g4 https://github.com/Zarek24/tp-multi_tienda.git
cd tp-multi_tienda
g++ -std=c++17 -Wall -Wextra -Wpedantic multitienda.cpp -o multitienda
./multitienda
```

Si ya tienes una copia del repositorio:

```bash
git switch revision/guardado-g4
git pull --ff-only origin revision/guardado-g4
g++ -std=c++17 multitienda.cpp -o multitienda
./multitienda
```

En Windows, ejecuta `multitienda.exe` después de compilar.

## Menú principal

| Opción | Función |
|---|---|
| 1 | Registrar tienda |
| 2 | Mostrar tiendas |
| 3 | Modificar tienda, suspenderla o reactivarla |
| 4 | Registrar o corregir total diario |
| 5 | Mostrar matriz de ventas |
| 6 | Consultar reportes e historial de totales diarios |
| 7 | Gestionar productos |
| 8 | Gestionar empleados |
| 9 | Guardar datos, reportes y exportación |
| 10 | Cargar datos manualmente |
| 11 | Vender producto y descontar stock |
| 12 | Exportar ventas para Excel |
| 13 | Crear o ampliar matriz para un periodo de días |
| 0 | Salir |

Las operaciones permiten volver al menú presionando Enter. Los submenús incluyen 0 para volver. Salir no guarda automáticamente.

## Matriz y fechas

Las filas representan tiendas y las columnas, fechas ingresadas manualmente. Al registrar una fecha nueva se inserta en orden cronológico y se conservan los montos de las demás columnas. Agregar tiendas también conserva las ventas anteriores.

La opción 13 solicita un periodo consecutivo y los montos diarios de las tiendas activas. Agrega únicamente fechas que todavía no existen; no reemplaza montos anteriores. Las tiendas suspendidas conservan sus registros y reciben cero en las nuevas columnas. Si se interrumpe el ingreso antes de terminar, no se modifica la matriz.

Se admiten hasta 1000 tiendas y 366 fechas distintas, entre 1900 y 2100. Se comprueban los años bisiestos y el límite de fechas antes de incorporar un periodo. La consulta divide las columnas en bloques para facilitar la lectura.

La opción 4 reemplaza el total de una tienda en una fecha, previa confirmación si la fecha ya existe. La opción 11 suma ventas de productos al total diario y descuenta stock. Si corriges ese total con la opción 4, incluye lo vendido por productos en el monto correcto. El catálogo y el stock son generales, sin inventario por tienda.

## Reportes

- Totales por tienda, total general y porcentajes de participación.
- Promedios diarios y mensuales según las fechas presentes, incluidos meses parciales y columnas con cero.
- Venta máxima y mínima entre los montos mayores a cero, con tienda y fecha.
- Ranking y tiendas con mayor y menor venta acumulada.
- Ventas por fecha y fechas con mayores ingresos.
- Historial de los totales diarios actuales mayores a cero.

El historial no conserva versiones anteriores de un total corregido ni transacciones individuales. El ranking compara ventas; no calcula utilidad ni descuenta costos.

Al guardar se genera `reportes.txt` con los resultados y la matriz. Se escribe con `ofstream`, sin redirigir la salida de la consola.

## Archivos y compatibilidad

El guardado y la carga son **manuales**, desde las opciones 9 y 10. Ejecuta el programa siempre desde la misma carpeta para encontrar los archivos.

Los nuevos TXT usan `|` como separador y no llevan encabezados:

| Archivo | Formato de cada línea |
|---|---|
| `tiendas.txt` | `codigo|tienda|direccion|distrito|encargado|estado` |
| `ventas.txt` | `codigoTienda|dia/mes/anio|monto` |
| `productos.txt` | `codigo|nombre|precio|stock` |
| `empleados.txt` | `codigo|nombre|puesto|sueldo|codigoTienda` |

Estado: 1 activa, 0 suspendida. Los montos se guardan con dos decimales y punto decimal. Se guardan todas las casillas de la matriz, incluidos los ceros, para recuperar también los días sin ventas. Los campos de texto no admiten `|` ni `;`.

La carga requiere los cuatro TXT, aunque productos o empleados estén vacíos. Verifica códigos, fechas, montos, duplicados y relaciones antes de reemplazar los datos de la sesión. Si detecta un archivo inválido o faltante, conserva la sesión actual.

El cargador también reconoce nuestros archivos anteriores con `;` y ventas con cabecera `MULTITIENDA_FECHAS_V1`. Para el formato anterior de matriz sin fechas permite asignar una fecha inicial y días consecutivos. Después de cargarlos, el siguiente guardado escribe el nuevo formato. No mezcles TXT de distintas versiones.

Guardar solicita confirmación si encuentra datos previos y reemplaza los cuatro TXT; carga primero los registros anteriores si quieres conservarlos. Se actualizan además `reportes.txt` y `ventas_excel.csv`.

## Excel

`ventas_excel.csv` contiene código, tienda, fecha y monto, separados por `|`. La primera línea `sep=|` indica el delimitador a Excel. Si lo importas mediante **Datos → Desde texto/CSV**, selecciona `|` y configura el punto como separador decimal.

La exportación es para consulta. Para recuperar el sistema se utilizan los cuatro TXT.

## Validación

- Bibliotecas del programa: `iostream`, `string` y `fstream`.
- Compilación con C++17, `-Wall -Wextra -Wpedantic -Werror`.
- 33 pruebas de funcionamiento: persistencia, migración de archivos, orden de fechas, matrices por bloques, periodos superpuestos e interrumpidos, stock, reportes y rechazo de datos inválidos.
- Cinco recorridos de memoria comprobados con AddressSanitizer y UndefinedBehaviorSanitizer, incluidos ampliación de matriz, carga y límite de fechas.

El código fuente está en [multitienda.cpp](multitienda.cpp). Esta rama queda disponible para revisión y pruebas antes de decidir su incorporación a `main`.

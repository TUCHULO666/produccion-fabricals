#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 5
#define LARGO_NOMBRE 30

/* Convierte una letra mayuscula a minuscula. */
char aMinuscula(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}

/* Compara dos textos sin distinguir mayusculas y minusculas. */
int sonIguales(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (aMinuscula(*a) != aMinuscula(*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

/* Lee una linea de texto y elimina el salto de linea. */
void leerTexto(char texto[], int capacidad) {
    size_t largo;

    if (fgets(texto, capacidad, stdin) != NULL) {
        largo = strlen(texto);
        if (largo > 0 && texto[largo - 1] == '\n') {
            texto[largo - 1] = '\0';
        } else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
                /* Descarta caracteres que no entraron en el arreglo. */
            }
        }
    } else {
        texto[0] = '\0';
    }
}

/* Lee un numero entero y valida que no sea negativo. */
int leerEntero(const char mensaje[]) {
    int valor;
    int resultado;
    int c;

    do {
        printf("%s", mensaje);
        resultado = scanf("%d", &valor);
        while ((c = getchar()) != '\n' && c != EOF) {
            /* Limpia el resto de la linea. */
        }

        if (resultado != 1 || valor < 0) {
            printf("Ingrese un numero entero valido (0 o mayor).\n");
        }
    } while (resultado != 1 || valor < 0);

    return valor;
}

/* Lee un numero real y valida que no sea negativo. */
double leerReal(const char mensaje[]) {
    double valor;
    int resultado;
    int c;

    do {
        printf("%s", mensaje);
        resultado = scanf("%lf", &valor);
        while ((c = getchar()) != '\n' && c != EOF) {
            /* Limpia el resto de la linea. */
        }

        if (resultado != 1 || valor < 0) {
            printf("Ingrese un numero valido (0 o mayor).\n");
        }
    } while (resultado != 1 || valor < 0);

    return valor;
}

/* Busca un producto por nombre y devuelve su posicion o -1. */
int buscarProducto(char nombres[MAX][LARGO_NOMBRE], int total,
                   const char buscado[]) {
    int i;

    for (i = 0; i < total; i++) {
        if (sonIguales(nombres[i], buscado)) {
            return i;
        }
    }
    return -1;
}

/* Registra los productos que faltan hasta completar cinco. */
void registrarProductos(char nombres[MAX][LARGO_NOMBRE],
                        double *tiempos, double *recursos,
                        int *cantidades, int *total) {
    char nombre[LARGO_NOMBRE];
    int cantidadPorRegistrar;
    int i;

    if (*total == MAX) {
        printf("Ya se registraron los cinco productos.\n");
        return;
    }

    cantidadPorRegistrar = MAX - *total;
    printf("Se pueden registrar %d producto(s).\n", cantidadPorRegistrar);

    for (i = 0; i < cantidadPorRegistrar; i++) {
        printf("\n--- Producto %d de %d ---\n", *total + 1, MAX);

        do {
            printf("Nombre: ");
            leerTexto(nombre, LARGO_NOMBRE);

            if (nombre[0] == '\0') {
                printf("El nombre no puede estar vacio.\n");
            } else if (buscarProducto(nombres, *total, nombre) != -1) {
                printf("Ese producto ya existe. Ingrese otro nombre.\n");
            }
        } while (nombre[0] == '\0' ||
                 buscarProducto(nombres, *total, nombre) != -1);

        strcpy(nombres[*total], nombre);
        *(tiempos + *total) = leerReal("Tiempo de fabricacion por unidad (min): ");
        *(recursos + *total) = leerReal("Recursos por unidad: ");
        *(cantidades + *total) = leerEntero("Cantidad demandada: ");
        (*total)++;
    }

    printf("Se registraron los productos.\n");
}

/* Muestra todos los productos registrados. */
void mostrarProductos(char nombres[MAX][LARGO_NOMBRE],
                      double *tiempos, double *recursos,
                      int *cantidades, int total) {
    int i;

    if (total == 0) {
        printf("No hay productos registrados.\n");
        return;
    }

    printf("\n%-3s %-20s %10s %12s %12s\n",
           "N", "Producto", "Min/u", "Recurso/u", "Cantidad");
    for (i = 0; i < total; i++) {
        printf("%-3d %-20s %10.2f %12.2f %12d\n",
               i + 1, nombres[i], *(tiempos + i),
               *(recursos + i), *(cantidades + i));
    }
}

/* Edita los datos de un producto encontrado por nombre. */
void editarProducto(char nombres[MAX][LARGO_NOMBRE],
                    double *tiempos, double *recursos,
                    int *cantidades, int total) {
    char buscado[LARGO_NOMBRE];
    char nuevoNombre[LARGO_NOMBRE];
    int pos;

    if (total == 0) {
        printf("No hay productos registrados.\n");
        return;
    }

    printf("Nombre del producto a editar: ");
    leerTexto(buscado, LARGO_NOMBRE);
    pos = buscarProducto(nombres, total, buscado);

    if (pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    printf("Producto encontrado: %s\n", nombres[pos]);
    printf("Nuevo nombre (Enter para dejar igual): ");
    leerTexto(nuevoNombre, LARGO_NOMBRE);

    if (nuevoNombre[0] != '\0') {
        int otraPos = buscarProducto(nombres, total, nuevoNombre);
        if (otraPos != -1 && otraPos != pos) {
            printf("Ya existe otro producto con ese nombre. Se conserva el nombre anterior.\n");
        } else {
            strcpy(nombres[pos], nuevoNombre);
        }
    }

    *(tiempos + pos) = leerReal("Nuevo tiempo por unidad (min): ");
    *(recursos + pos) = leerReal("Nuevos recursos por unidad: ");
    *(cantidades + pos) = leerEntero("Nueva cantidad demandada: ");

    printf("Producto actualizado.\n");
}

/* Elimina un producto y desplaza los siguientes elementos a la izquierda. */
void eliminarProducto(char nombres[MAX][LARGO_NOMBRE],
                      double *tiempos, double *recursos,
                      int *cantidades, int *total) {
    char buscado[LARGO_NOMBRE];
    int pos;
    int i;
    int j;

    if (*total == 0) {
        printf("No hay productos registrados.\n");
        return;
    }

    printf("Nombre del producto a eliminar: ");
    leerTexto(buscado, LARGO_NOMBRE);
    pos = buscarProducto(nombres, *total, buscado);

    if (pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    for (i = pos; i < *total - 1; i++) {
        j = 0;
        while (nombres[i + 1][j] != '\0') {
            nombres[i][j] = nombres[i + 1][j];
            j++;
        }
        nombres[i][j] = '\0';

        *(tiempos + i) = *(tiempos + i + 1);
        *(recursos + i) = *(recursos + i + 1);
        *(cantidades + i) = *(cantidades + i + 1);
    }

    (*total)--;
    printf("Producto eliminado.\n");
}

/* Registra el tiempo y los recursos disponibles de la fabrica. */
void ingresarDisponibilidad(double *tiempoDisp, double *recursoDisp,
                            int *disponibilidadIngresada) {
    *tiempoDisp = leerReal("Tiempo de produccion disponible (min): ");
    *recursoDisp = leerReal("Recursos disponibles (unidades): ");
    *disponibilidadIngresada = 1;
}

/* Calcula los totales y revisa si alcanzan los recursos disponibles. */
void calcularProduccion(double *tiempos, double *recursos,
                        int *cantidades, int total,
                        double tiempoDisp, double recursoDisp,
                        int disponibilidadIngresada) {
    double tiempoTotal = 0;
    double recursoTotal = 0;
    int i;
    int hayTiempo;
    int hayRecursos;

    if (total == 0) {
        printf("No hay productos registrados.\\n");
        return;
    }

    if (!disponibilidadIngresada) {
        printf("Primero debe ingresar el tiempo y los recursos disponibles (opcion 5).\\n");
        return;
    }

    for (i = 0; i < total; i++) {
        tiempoTotal += (*(tiempos + i)) * (*(cantidades + i));
        recursoTotal += (*(recursos + i)) * (*(cantidades + i));
    }

    hayTiempo = (tiempoTotal <= tiempoDisp);
    hayRecursos = (recursoTotal <= recursoDisp);

    printf("\\n===== RESULTADOS =====\\n");
    printf("Tiempo total requerido: %.2f min (disponible: %.2f)\\n",
           tiempoTotal, tiempoDisp);
    printf("Recursos necesarios: %.2f (disponibles: %.2f)\\n",
           recursoTotal, recursoDisp);

    if (hayTiempo && hayRecursos) {
        printf("La fabrica SI puede cumplir con la demanda.\\n");
    } else {
        printf("La fabrica NO puede cumplir con la demanda.\\n");
        if (!hayTiempo) {
            printf("- Faltan %.2f minutos.\\n", tiempoTotal - tiempoDisp);
        }
        if (!hayRecursos) {
            printf("- Faltan %.2f unidades de recursos.\\n",
                   recursoTotal - recursoDisp);
        }
    }
}

int main(void) {
    char nombres[MAX][LARGO_NOMBRE] = {{0}};
    double tiempos[MAX] = {0};
    double recursos[MAX] = {0};
    int cantidades[MAX] = {0};
    int total = 0;
    int opcion;
    double tiempoDisp = 0;
    double recursoDisp = 0;
    int disponibilidadIngresada = 0;

    do {
        printf("\n===== SISTEMA DE CONTROL DE PRODUCCION =====\n");
        printf("1. Registrar productos\n");
        printf("2. Mostrar productos\n");
        printf("3. Editar producto\n");
        printf("4. Eliminar producto\n");
        printf("5. Ingresar disponibilidad de tiempo y recursos\n");
        printf("6. Calcular produccion y verificar disponibilidad\n");
        printf("0. Salir\n");

        opcion = leerEntero("Opcion: ");

        switch (opcion) {
            case 1:
                registrarProductos(nombres, tiempos, recursos,
                                   cantidades, &total);
                break;
            case 2:
                mostrarProductos(nombres, tiempos, recursos,
                                 cantidades, total);
                break;
            case 3:
                editarProducto(nombres, tiempos, recursos,
                               cantidades, total);
                break;
            case 4:
                eliminarProducto(nombres, tiempos, recursos,
                                 cantidades, &total);
                break;
            case 5:
                ingresarDisponibilidad(&tiempoDisp, &recursoDisp,
                                       &disponibilidadIngresada);
                break;
            case 6:
                calcularProduccion(tiempos, recursos, cantidades, total,
                                   tiempoDisp, recursoDisp,
                                   disponibilidadIngresada);
                break;
            case 0:
                printf("Programa finalizado.\n");
                break;
            default:
                printf("Opcion no valida. Intente nuevamente.\n");
        }
    } while (opcion != 0);

    return 0;
}

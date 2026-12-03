//librerias
#include <stdio.h>
#include <stdlib.h>

// ej 1
void ej1_llenarCalificaciones(int puntos[], int n) {
    for (int i = 0; i < n; i++) { //para cada alumno se pide su calificacion y se guarda en el arreglo
        printf("Ingresa la calificacion del alumno %d (0-60): ", i + 1);
        while (scanf("%d", &puntos[i]) != 1 || puntos[i] < 0 || puntos[i] > 60) { //si no es un entero entre 0 y 60 se vuelve a pedir
            printf("Entrada invalida. Debes ingresar un entero entre 0 y 60. \nIntenta de nuevo: ");
            while (getchar() != '\n');
        }
        while (getchar() != '\n');
    }
}

// ej 2
int ej2_notaMaxima(int puntos[], int n) {
    int maxima = puntos[0]; //empieza tomando la primera calificacion en el arreglo como la maxima

    for (int i = 1; i < n; i++) { //la compara con las demas calificaciones
        if (puntos[i] > maxima) { //si encuentra una mas grande, pasa a ser la maxima
            maxima = puntos[i];
        }
    }
    return maxima;
}

// ej 3
int ej3_notaMinima(int puntos[], int n) {
    int minima = puntos[0]; //empieza en la primera calificacion

    for (int i = 1; i < n; i++) {
        if (puntos[i] < minima) { //si encuentra una menro, pasa a ser la minima
            minima = puntos[i];
        }
    }
    return minima;
}

// cuenta cuantos alumnos sacaron x nota esto se usa para saber cunatos sacan la nota maxima y minima
int ContarAlumnos(int puntos[], int n, int nota) {
    int contador = 0;

    for (int i = 0; i < n; i++) { //recorre todas las calificaciones
        if (puntos[i] == nota) { //cada vez que encuentra la nota buscada suma 1
            contador++;
        }
    }
    return contador; //retorna cuantos alumnos sacaron esa nota (se usa para la maxima y la minima)
}

// ej 4
double ej4_promedio(int puntos[], int n) {
    int suma = 0;

    for (int i = 0; i < n; i++) { //suma todas las calificaciones
        suma += puntos[i];
    }
    return (double) suma / n; //se convierte a double para que la division no sea entera y salgan decimales
}

// ej 5
void RangoNotas(int puntos[], int n, int notas[]) {
    for (int i = 0; i < 7; i++) { //para cda i de 0 a 6, inicializa el arreglo de notas
        notas[i] = 0;
    }

    for (int i = 0; i < n; i++) { //para cada cali, recorre el arreglo de calificaciones y suma 1 en el rango correspondiente
        notas[puntos[i] / 10]++; //sabe en que rango cae al dividir la calificacion entre 10
    }
}

// ej 5
void ej5_histograma(int puntos[], int n) {
    int notas[7]; //arreglo de 7 enteros que guardara cuantos alumnos cayeron en cada rango de calificaciones
    int maxn, fila, i;

    RangoNotas(puntos, n, notas); //llama a la funcion que llena el arreglo de notas con los rangos de calificaciones

    maxn = notas[0]; 
    for (i = 1; i < 7; i++) { //busca el valor maximo de notas, es el numero de lineas que tiene la grafica
        if (notas[i] > maxn) { 
            maxn = notas[i];
        }
    }

    for (fila = maxn; fila >= 1; fila--) { //para cada fila de la grafica, desde la de mas arriba hasta la de abajo
        printf("%2d >", fila); //imprime el numero de la fila, que es el numero de alumnos que tiene esa barra
        for (i = 0; i < 7; i++) { 
            if (notas[i] >= fila) { //si el rango tiene por lo menos fila calificaciones, se dibuja su barra
                printf(" #######");
            } else {
                printf("        "); //si no, se ponen espacios del mismo ancho para que no se recorran las barras
            }
        }
        printf("\n");
    }

    // imprime la base de la grafica, con los rangos de calificaciones
    printf("    +-------+-------+-------+-------+-------+-------+-------+\n");
    printf("    I 0 - 9 I 10-19 I 20-29 I 30-39 I 40-49 I 50-59 I  60   I\n");
}

// Menu principal
void menu() {
    int opcion, regresar = 1;
    int n = 0; //numero de alumnos
    int *puntos = NULL; //apuntador a arreglo de calificaciones inicializado en null

    do {
        system("clear");
        printf("\n===== MENU DE CALIFICACIONES =====\n");
        printf("1. Llenar calificaciones\n");
        printf("2. Nota maxima\n");
        printf("3. Nota minima\n");
        printf("4. Promedio de calificaciones\n");
        printf("5. Histograma\n");
        printf("6. Salir\n");
        printf("Selecciona la opcion que desea (1-5) o 6 para salir: ");

        // valida que lo ingresado sea un numero
        if (scanf("%d", &opcion) != 1) {
            opcion = -1;
        }
        while (getchar() != '\n'); // limpia el buffer

        if (opcion >= 2 && opcion <= 5 && n == 0) { //si todavia no hay calificaciones se marca error
            printf("\nTodavia no hay calificaciones. Usa la opcion 1 para llenarlas.\n");
        } else {
            switch (opcion) {
                case 1:
                    printf("\nIngresa el numero de alumnos (maximo 50): ");
                    while (scanf("%d", &n) != 1 || n < 1 || n > 50) { //si no es un entero entre 1 y 50 se vuelve a pedir
                        printf("Entrada invalida. Debes ingresar un entero entre 1 y 50. Intenta de nuevo: ");
                        while (getchar() != '\n');
                    }
                    while (getchar() != '\n');

                    if (puntos != NULL) { //si ya habia calificaciones, se libera ese arreglo para el nuevo
                        free(puntos);
                    }
                    //crea el arreglo justo del tamaño de alumnos que se ingreso
                    puntos = (int *) malloc(n * sizeof(int)); //puntos va ser igual a la direccion de memoria que regresa malloc, que es un arreglo de n enteros

                    if (puntos == NULL) { //si malloc regresa nulo es que hubo un error
                        printf("Error: no se pudo reservar memoria para las calificaciones.\n");
                        n = 0;
                    } else {
                        printf("\n");
                        ej1_llenarCalificaciones(puntos, n); //llama a la funcion que llena el arreglo de calificaciones
                        printf("\nSe guardaron las calificaciones de %d alumno(s).\n", n);
                    }
                    break;

                case 2: {
                    int maxima = ej2_notaMaxima(puntos, n);
                    printf("\nLa calificacion maxima es %d\n", maxima);
                    printf("La obtuvieron %d alumno(s).\n", ContarAlumnos(puntos, n, maxima));
                    break;
                }

                case 3: {
                    int minima = ej3_notaMinima(puntos, n);
                    printf("\nLa calificacion minima es %d\n", minima);
                    printf("La obtuvieron %d alumno(s).\n", ContarAlumnos(puntos, n, minima));
                    break;
                }

                case 4:
                    printf("\nEl promedio de las calificaciones es %.2f\n", ej4_promedio(puntos, n));
                    break;

                case 5:
                    printf("\nHistograma de calificaciones:\n\n");
                    ej5_histograma(puntos, n);
                    break;

                case 6:
                    regresar = 0;
                    break;

                default:
                    printf("Opcion invalida. Por favor seleccione un numero entre 1 y 6.\n");
                    printf("Presione enter para intentar de nuevo...");
                    while (getchar() != '\n'); //espera a que el usuario presione enter
                    break;
            }
        }

        if (opcion >= 1 && opcion <= 5) { // si se eligio una opcion valida, se pregunta si desea regresar o salir del menu
            printf("\nDesea regresar al menu? (1 = Si, 0 = No): ");
            while (scanf("%d", &regresar) != 1 || (regresar != 1 && regresar != 0)) { //solo se acepta 1 o 0
                printf("Entrada invalida. Debes ingresar 1 o 0. Intenta de nuevo: ");
                while (getchar() != '\n');
            }
            while (getchar() != '\n');
        }
    } while (regresar == 1); // mientras regresar sea 1, se vuelve a mostrar el menu

    printf("Saliendo del programa...\n");

}

// Main
int main() {
    //inicializa con la presentacion de la practica
    printf("\n===== PRACTICA No. 2 =====\n");
    printf("Fundamentos de Progra y Lab\n");
    printf("[Angel Nunez Zamudio]\n");

    printf("\nBienvenido al programa!\n");
    printf("Presione enter para comenzar...");
    while (getchar() != '\n'); // espera a que el usuario presione enter
    system("clear"); // limpia la pantalla de presentacion antes de mostrar el menu

    menu(); //llama al menu principal
    return 0;
}

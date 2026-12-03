//lbirerias
#include <stdio.h>
#include <stdlib.h>

// Ej 1
int ej1_esBisiesto(int anio) {
    if ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0) { //si año es divisible entre 4 y no entre 100, entonces es bisiesto. O si es divisible entre 400, tambien lo es
        return 1; //retorna 1 si es bisiesto
    }
    return 0;
}

// Ej 2
int DiasenMes(int mes, int anio) {
    int diasPorMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}; //arreglo que contiene los dias de cada mes, en orden

    if (mes == 2 && ej1_esBisiesto(anio)) { //si el mes es febrero y el año es bisiesto, entonces febrero tiene 29 dias
        return 29;
    }
    return diasPorMes[mes - 1]; // el arreglo empieza en 0, por eso mes - 1
}

int Cal_fechaADias(int dia, int mes, int anio) {
    int dias = 0;

    // suma los dias de todos los años completos anteriores
    for (int a = 1; a < anio; a++) { //para cada año desde 1 hasta el año anterior al ingresado, si es bisiesto suma 366 dias, si no suma 365
        if (ej1_esBisiesto(a)) {
            dias += 366;
        } else {
            dias += 365;
        }
    }

    for (int m = 1; m < mes; m++) { //para cada mes desde 1 hasta el mes anterior al ingresado, suma los dias de ese mes
        dias += DiasenMes(m, anio); //para saber cuantos dias tiene el mes y sumarlos, se llama a la funcion DiasenMes
    }

    // suma los dias que van
    dias += dia;
    return dias; 
}

int ej2_diasEntreFechas(int dia1, int mes1, int anio1, int dia2, int mes2, int anio2) {
    //convierte las fechas a dias 
    int dias1 = Cal_fechaADias(dia1, mes1, anio1); 
    int dias2 = Cal_fechaADias(dia2, mes2, anio2);

    //calcula la diferencia entre las fechas en dias
    int diferencia = dias2 - dias1;

    //si la diferencia es negativa, la hace positiva asi no se tiene que checar el orden mayor entre fechas
    if (diferencia < 0) {
        diferencia = -diferencia;
    }
    return diferencia;
}

int FechaValida(int dia, int mes, int anio) {
    if (anio < 1) {
        return 0;
    }
    if (mes < 1 || mes > 12) {
        return 0;
    }
    if (dia < 1 || dia > DiasenMes(mes, anio)) {
        return 0;
    }
    return 1;
}

//Ej 3
int ej3_esPrimo(int num) {
    if (num < 2) {
        return 0; // 0 y 1 no son primos por lo que retorna sin calcular nada
    }

    for (int i = 2; i <= num / i; i++) { //para cada i desde 2 hasta la raiz de num, si num es divisible entre i, entonces no es primo
        if (num % i == 0) { // si el residuo es 0, encontro un divisor y no es primo
            return 0;
        }
    }
    return 1; //retorna 1 si no encontro ningun divisor ya que es primo
}

//Ej4
void ej4_figGeometricas(int figura, int base, int altura) {
    int fila, columna, ancho, espacios, mitad;

    switch (figura) {
        //Triangulo rectangulo (contorno)
        case 1:
            for (fila = 1; fila <= altura; fila++) {
                ancho = fila * base / altura; //regla de tres: si en la ultima fila van base asteriscos, en esta fila van fila*base/altura

                for (columna = 1; columna <= ancho; columna++) {
                    if (columna == 1 || columna == ancho || fila == altura) { //solo se imprime la orilla: primera columna, ultima columna y la base
                        printf("* ");
                    } else {
                        printf("  "); //vacio por ser contorno
                    }
                }
                printf("\n");
            }
            break;
        //Triangulo isosceles (contorno)
        case 2:
            for (fila = 1; fila <= altura; fila++) {
                ancho = fila * base / altura; //igual que el primero

                espacios = base - ancho; //cada asterisco ocupa 2 caracteres ("* "), entonces 1 espacio por cada asterisco que falta lo deja centrado
                for (columna = 1; columna <= espacios; columna++) { //para cada columna de 1 a columna menor o igual a espacios, imprime un espacio
                    printf(" ");
                }

                for (columna = 1; columna <= ancho; columna++) {
                    if (columna == 1 || columna == ancho || fila == altura) { //igual que el primero, solo las orillas y la base
                        printf("* ");
                    } else {
                        printf("  ");
                    }
                }
                printf("\n");
            }
            break;

        //Rombo
        case 3:
            mitad = (altura + 1) / 2; //filas de la mitad de arriba, contando la del centro

            for (fila = 1; fila <= mitad; fila++) { //para cada fila de 1 a mitad
                ancho = fila * base / mitad; // regla de tres: si en la ultima fila van base asteriscos, en esta fila van fila*base/mitad
                espacios = base - ancho;
                for (columna = 1; columna <= espacios; columna++) {
                    printf(" ");
                }
                for (columna = 1; columna <= ancho; columna++) {
                    printf("* ");
                }
                printf("\n");
            }

            // mitad de abajo, es lo mismo pero con fila al reves
            for (fila = altura / 2; fila >= 1; fila--) {
                ancho = fila * base / mitad;
                espacios = base - ancho;
                for (columna = 1; columna <= espacios; columna++) {
                    printf(" ");
                }
                for (columna = 1; columna <= ancho; columna++) {
                    printf("* ");
                }
                printf("\n");
            }
            break;

        //Rectangulo
        case 4:
            for (fila = 0; fila < altura; fila++) { 
                for (columna = 0; columna < base; columna++) {
                    printf("* ");
                }
                printf("\n");
            }
            break;
    }
}

//Submenu
void Submenu_Fig() {
    int figura, base, altura;
    system("clear");
    do {
        printf("\n===== SUBMENU DE FIGURAS =====\n");
        printf("1. Triangulo rectangulo (contorno)\n");
        printf("2. Triangulo isosceles (contorno)\n");
        printf("3. Rombo (completo)\n");
        printf("4. Rectangulo (completo)\n");
        printf("5. Regresar\n");
        printf("Selecciona la figura que desea (1-4) o 5 para regresar: ");

        // si lo ingresado no es un numero, se pone -1 para que marque error
        if (scanf("%d", &figura) != 1) {
            figura = -1;
        }
        while (getchar() != '\n'); // limpia el buffer

        if (figura >= 1 && figura <= 4) {
            printf("\nIngresa la base de la figura: ");
            while (scanf("%d", &base) != 1 || base < 1) { //si no es un numero entero positivo
                printf("Entrada invalida. Debes ingresar un entero positivo. Intenta de nuevo: ");
                while (getchar() != '\n');
            }
            while (getchar() != '\n');

            printf("Ingresa la altura de la figura: ");
            while (scanf("%d", &altura) != 1 || altura < 1) {
                printf("Entrada invalida. Debes ingresar un entero positivo. Intenta de nuevo: ");
                while (getchar() != '\n');
            }
            while (getchar() != '\n');

            printf("\n");
            ej4_figGeometricas(figura, base, altura);
        } else if (figura != 5) {
            printf("Opcion invalida. Por favor seleccione un numero entre 1 y 4, o 5 para regresar.\n");
        }
    } while (figura != 5);
}

// Menu principal
void menu() {
    int opcion, regresar = 1;

    do {
        system("clear");
        printf("\n===== MENU DE EJERCICIOS =====\n");
        printf("1. Calcular si un anio es bisiesto\n");
        printf("2. Calcular los dias transcurridos entre dos fechas\n");
        printf("3. Checar si un numero es primo\n");
        printf("4. Generador de figuras\n");
        printf("5. Salir\n");
        printf("Selecciona la opcion que desea (1-4) o 5 para salir: ");

        // valida que lo ingresado sea un numero
        if (scanf("%d", &opcion) != 1) {
            opcion = -1;
        }
        while (getchar() != '\n'); // limpia el buffer

        switch (opcion) {
            case 1: {
                int anio;
                printf("\nIngresa el anio que deseas revisar: ");
                while (scanf("%d", &anio) != 1 || anio < 1) {
                    printf("Entrada invalida. Debes ingresar un anio entero positivo. Intenta de nuevo: ");
                    while (getchar() != '\n'); 
                }
                while (getchar() != '\n');

                if (ej1_esBisiesto(anio)) {
                    printf("El anio %d si es bisiesto.\n", anio);
                } else {
                    printf("El anio %d no es bisiesto.\n", anio);
                }
                break;
            }

            case 2: {
                int dia1, mes1, anio1, dia2, mes2, anio2, dias;

                printf("\nIngresa la primera fecha (dd-mm-aaaa): ");
                //Mientras no se lea correctamente o la fecha no sea valida, se vuelve a pedir
                while (scanf("%d-%d-%d", &dia1, &mes1, &anio1) != 3 || !FechaValida(dia1, mes1, anio1)) { //si scanf no lee los 3 enteros separados por guiones se vuelve a pedir
                    printf("Fecha invalida! Usa el formato dd-mm-aaaa con una fecha que exista: ");
                    while (getchar() != '\n');
                }
                while (getchar() != '\n');

                printf("Ingresa la segunda fecha (dd-mm-aaaa): ");
                while (scanf("%d-%d-%d", &dia2, &mes2, &anio2) != 3 || !FechaValida(dia2, mes2, anio2)) {
                    printf("Fecha invalida! Usa el formato dd-mm-aaaa con una fecha que exista: ");
                    while (getchar() != '\n');
                }
                while (getchar() != '\n');

                dias = ej2_diasEntreFechas(dia1, mes1, anio1, dia2, mes2, anio2);
                printf("Entre el %02d-%02d-%04d y el %02d-%02d-%04d han transcurrido %d dia(s).\n",
                       dia1, mes1, anio1, dia2, mes2, anio2, dias);
                break;
            }

            case 3: {
                int num;
                printf("\nIngresa el numero entero positivo que deseas revisar: ");
                while (scanf("%d", &num) != 1 || num < 1) {
                    printf("Entrada invalida. Debes ingresar un entero positivo. Intenta de nuevo: ");
                    while (getchar() != '\n');
                }
                while (getchar() != '\n');

                if (ej3_esPrimo(num)) {
                    printf("El numero %d si es primo.\n", num);
                } else {
                    printf("El numero %d no es primo.\n", num);
                }
                break;
            }

            case 4:
                Submenu_Fig();
                system("clear");
                break;

            case 5:
                regresar = 0;
                break;

            default:
                printf("Opcion invalida. Por favor seleccione un numero entre 1 y 5.\n");
                break;
        }
        if (opcion >= 1 && opcion <= 3) { // si se eligio una opcion valida, se pregunta si desea regresar o salir del menu
            //system("cls");
            printf("\nDesea regresar al menu? (1 = Si, 0 = No): ");
            if (scanf("%d", &regresar) != 1) { 
                printf("Entrada invalida. Intente de nuevo:\n");
                while (getchar() != '\n');
            }
            while (getchar() != '\n');
        }
    } while (regresar == 1); // mientras regresar sea 1, se vuevle a mostrar el menu
    
    printf("Saliendo del programa...\n");
}

// Main
int main() {
    //inicializa con la presentacion de la practica
    printf("\n===== PRACTICA No. 1 =====\n");
    printf("Fundamentos de Progra y Lab\n");
    printf("[Angel Nunez Zamudio]\n");

    printf("\nBienvenido al programa!\n");
    printf("Presione enter para comenzar...");
    getchar(); // espera a que el usuario presione enter
    //system("clear"); // limpia la pantalla de presentacion antes de mostrar el menu

    menu(); //llama al menu principal
    return 0;
}
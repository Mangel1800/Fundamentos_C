//librerias
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


//imprime el nombre de la especialidad
void ImprimirEspecialidad(int esp) {
    switch (esp) {
        case 1:
            printf("Medicina general");
            break;
        case 2:
            printf("Pediatria");
            break;
        case 3:
            printf("Ginecologia");
            break;
        case 4:
            printf("Odontologia");
            break;
    }
}

//muestra las especialidades y regresa la que se eligio
int PedirEspecialidad() {
    int esp;

    printf("\nEspecialidades:\n");
    printf("1. Medicina general\n");
    printf("2. Pediatria (menores de 18 anios)\n");
    printf("3. Ginecologia\n");
    printf("4. Odontologia\n");
    printf("Selecciona la especialidad (1-4): ");
    while (scanf("%d", &esp) != 1 || esp < 1 || esp > 4) { //si no es un entero entre 1 y 4 se vuelve a pedir
        printf("Entrada invalida. Debes ingresar un entero entre 1 y 4. Intenta de nuevo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return esp;
}

//pide el folio de una cita, solo acepta folios que ya existen
int PedirFolio(int n) {
    int folio;

    printf("\nIngresa el folio de la cita (1-%d): ", n);
    while (scanf("%d", &folio) != 1 || folio < 1 || folio > n) { //el folio tiene que ser de una cita que ya se registro
        printf("Entrada invalida. Debes ingresar un folio entre 1 y %d. Intenta de nuevo: ", n);
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return folio;
}

// cuenta cuantas citas tiene una especialidad sin contar las canceladas, esto se usa para el cupo y para la grafica del reporte
int ContarCitas(int especialidad[], int estado[], int n, int esp) {
    int contador = 0;

    for (int i = 0; i < n; i++) { //recorre todas las citas
        if (especialidad[i] == esp && estado[i] != 2) { //si es de esa especialidad y no esta cancelada suma 1
            contador++;
        }
    }
    return contador;
}

// cuenta cuantos pacinetes van antes que el paciente i en la fila de su especialidad
int PacientesAntes(int especialidad[], int prioridad[], int estado[], int n, int i) {
    int antes = 0;

    for (int j = 0; j < n; j++) {
        if (j != i && especialidad[j] == especialidad[i] && estado[j] == 0) { //solo cuentan los que siguen esperando en la misma especialidad
            if (prioridad[j] > prioridad[i]) { //si el otro tiene prioridad y este no, el otro va antes
                antes++;
            } else if (prioridad[j] == prioridad[i] && j < i) { //si tienen la misma prioridad va antes el que llego primero
                antes++;
            }
        }
    }
    return antes;
}

// funcon 1
//revisa que el nombre no este vacio y que no tenga numeros
int NombreValido(char nombre[]) {
    int largo = strlen(nombre);
    int letras = 0;

    for (int i = 0; i < largo; i++) {
        if (nombre[i] >= '0' && nombre[i] <= '9') { //si tiene un numero no es valido
            return 0;
        }
        if (nombre[i] != ' ') { //cuenta los caracteres que no son espacios
            letras++;
        }
    }
    if (letras == 0) { //si nada mas tenia espacios o estaba vacio
        return 0;
    }
    return 1; //retorna 1 si el nombre es valido
}

//revisa si el paciente es de un grupo prioritario
int EsPrioritario(int edad, int condicion) {
    if (edad >= 60 || condicion == 2 || condicion == 3) { //si es adulto mayor (60 años o mas), esta embarazada o tiene alguna discapacidad
        return 1; //retorna 1 si tiene prioridad
    }
    return 0;
}

int f1_registrarCita(char nombres[50][50], int edades[], char generos[], int especialidad[], int prioridad[], int estado[], int n) {
    int esp, condicion, largo;

    esp = PedirEspecialidad();
    if (ContarCitas(especialidad, estado, n, esp) >= 10) { //cada especialidad solo tiene 10 fichas al dia
        printf("\nYa no hay fichas disponibles para ");
        ImprimirEspecialidad(esp);
        printf(" el dia de hoy.\n");
        return 0; //retorna 0 si no se pudo regsitrar
    }

    do { //se pide el nombre hasta que sea valido
        printf("\nIngresa el nombre completo del paciente: ");
        fgets(nombres[n], 50, stdin);
        largo = strlen(nombres[n]);
        if (largo > 0 && nombres[n][largo - 1] == '\n') { //fgets guarda el enter al final, se quita
            nombres[n][largo - 1] = '\0';
        } else {
            while (getchar() != '\n'); //si el nombre era muy largo se limpia lo que sobro
        }

        if (!NombreValido(nombres[n])) {
            printf("Nombre invalido. No puede estar vacio ni tener numeros.\n");
        }
    } while (!NombreValido(nombres[n]));

    printf("Ingresa la edad del paciente: ");
    while (scanf("%d", &edades[n]) != 1 || edades[n] < 0 || edades[n] > 120) { //si no es un entero entre 0 y 120 se vuelve a pedir
        printf("Entrada invalida. Debes ingresar un entero entre 0 y 120. Intenta de nuevo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    if (esp == 2 && edades[n] >= 18) { //pediatria nada mas atiende niños y adolescentes
        printf("\nPediatria solo atiende a menores de 18 anios, no se registro la cita.\n");
        return 0;
    }

    printf("Ingresa el genero del paciente. Masculino(M) o Femenino(F): ");
    while (scanf(" %c", &generos[n]) != 1 || (generos[n] != 'M' && generos[n] != 'F')) { //solo se acepta M o F en mayuscula, el espacio antes de %c se salta los enter
        printf("Entrada invalida. Debes ingresar M o F en mayuscula. Intenta de nuevo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    if (esp == 3 && generos[n] == 'M') { //ginecologia nada mas atiende pacientes de genero F
        printf("\nGinecologia solo atiende a pacientes de genero F, no se registro la cita.\n");
        return 0;
    }

    printf("\nCondicion especial del paciente:\n");
    printf("1. Ninguna\n");
    printf("2. Embarazada\n");
    printf("3. Persona con discapacidad\n");
    printf("Selecciona una opcion (1-3): ");
    while (scanf("%d", &condicion) != 1 || condicion < 1 || condicion > 3 || (condicion == 2 && generos[n] == 'M')) { //solo se aceptan las 3 opciones y la 2 no puede ser de genero M
        printf("Entrada invalida. Debes ingresar 1, 2 o 3 (la 2 solo es para genero F). Intenta de nuevo: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');

    //se guardan los datos de la cita en la posicion n
    especialidad[n] = esp;
    prioridad[n] = EsPrioritario(edades[n], condicion);
    estado[n] = 0; //toda cita nueva empieza en espera

    //resumen de la cita
    printf("\n----- CITA REGISTRADA -----\n");
    printf("Folio: %d\n", n + 1); //el folio es la posicion + 1 porque el arreglo empieza en 0
    printf("Paciente: %s\n", nombres[n]);
    printf("Genero: %c\n", generos[n]);
    printf("Especialidad: ");
    ImprimirEspecialidad(esp);
    printf("\n");
    if (prioridad[n] == 1) { //se atiende antes que los pacientes sin prioridad
        printf("Prioridad: Si\n");
    } else {
        printf("Prioridad: No\n");
    }
    printf("Pacientes en espera antes de esta cita: %d\n", PacientesAntes(especialidad, prioridad, estado, n + 1, n)); //n + 1 porque ya se cuenta la cita nueva
    return 1; //retorna 1 si la cita se registro
}

// funcion 2
void f2_listaEspera(char nombres[50][50], int especialidad[], int prioridad[], int estado[], int n, int esp) {
    int turno = 1;

    printf("\nLista de espera de ");
    ImprimirEspecialidad(esp);
    printf(":\n\n");
    printf("Turno  Folio  Nombre                               Prioridad\n");

    for (int p = 1; p >= 0; p--) { //primero pasa por los que tienen prioridad (p = 1) y depsues por los que no (p = 0)
        for (int i = 0; i < n; i++) { //dentro de cada grupo van en el orden en que llegaron
            if (especialidad[i] == esp && estado[i] == 0 && prioridad[i] == p) { //solo los que siguen esperando en esa especialidad
                printf("%5d  %5d  %-35s  ", turno, i + 1, nombres[i]);
                if (p == 1) {
                    printf("Si\n");
                } else {
                    printf("No\n");
                }
                turno++;
            }
        }
    }

    if (turno == 1) { //si turno sigue en 1 es que no se imprimio a nadie
        printf("No hay pacientes en espera.\n");
    }
}

// funcion 3
//busca al siguiente paciente que se tiene que atender, primero los que tienen prioridad y despues por orden de llegada
int f3_SiguientePaciente(int especialidad[], int prioridad[], int estado[], int n, int esp) {
    for (int p = 1; p >= 0; p--) { //primero los que tienen prioridad
        for (int i = 0; i < n; i++) {
            if (especialidad[i] == esp && estado[i] == 0 && prioridad[i] == p) { //el primero que encuentre es el que sigue
                return i;
            }
        }
    }
    return -1; //retorna -1 si no hay nadie esperando
}

void f3_atenderPaciente(char nombres[50][50], int especialidad[], int prioridad[], int estado[], int n, int esp) {
    int i = f3_SiguientePaciente(especialidad, prioridad, estado, n, esp);

    if (i == -1) {
        printf("\nNo hay pacientes en espera para ");
        ImprimirEspecialidad(esp);
        printf(".\n");
    } else {
        estado[i] = 1; //se marca como atendido para que ya no salga en la lista
        printf("\nPasa a consulta de ");
        ImprimirEspecialidad(esp);
        printf(":\n");
        printf("Folio %d - %s", i + 1, nombres[i]);
        if (prioridad[i] == 1) {
            printf(" (con prioridad)");
        }
        printf("\n");
    }
}

// funcion 4
void f4_consultarCita(char nombres[50][50], int edades[], char generos[], int especialidad[], int prioridad[], int estado[], int n, int folio) {
    int i = folio - 1; //el folio empieza en 1 y el arreglo en 0

    printf("\n----- CITA FOLIO %d -----\n", folio);
    printf("Paciente: %s\n", nombres[i]);
    printf("Edad: %d anios\n", edades[i]);
    printf("Genero: %c\n", generos[i]);
    printf("Especialidad: ");
    ImprimirEspecialidad(especialidad[i]);
    printf("\n");
    if (prioridad[i] == 1) {
        printf("Prioridad: Si\n");
    } else {
        printf("Prioridad: No\n");
    }

    printf("Estado: ");
    if (estado[i] == 0) { //si sigue en espera tambien se dice cuantos van antes
        printf("En espera, faltan %d paciente(s) antes\n", PacientesAntes(especialidad, prioridad, estado, n, i));
    } else if (estado[i] == 1) {
        printf("Atendido\n");
    } else {
        printf("Cancelada\n");
    }
}

// funcion 5
void f5_cancelarCita(char nombres[50][50], int estado[], int folio) {
    int i = folio - 1;
    int confirmar;

    if (estado[i] == 1) { //si ya se atendio ya no se puede cancelar
        printf("\nLa cita con folio %d ya fue atendida, no se puede cancelar.\n", folio);
    } else if (estado[i] == 2) {
        printf("\nLa cita con folio %d ya estaba cancelada.\n", folio);
    } else {
        printf("\nSeguro que quieres cancelar la cita de %s? (1 = Si, 0 = No): ", nombres[i]);
        while (scanf("%d", &confirmar) != 1 || (confirmar != 1 && confirmar != 0)) { //solo se acepta 1 o 0
            printf("Entrada invalida. Debes ingresar 1 o 0. Intenta de nuevo: ");
            while (getchar() != '\n');
        }
        while (getchar() != '\n');

        if (confirmar == 1) {
            estado[i] = 2; //se marca como cancelada, como ContarCitas no cuenta las canceladas la ficha queda libre
            printf("La cita se cancelo. La ficha queda libre para otro paciente.\n");
        } else {
            printf("No se cancelo la cita.\n");
        }
    }
}

//funcion 6
//dibuja la grafica de cuantas citas tiene cada especialidad
void f6_Histograma(int especialidad[], int estado[], int n) {
    int citas[4]; //arreglo de 4 enteros con las citas de cada especialidad
    int maxc, fila, i;

    for (i = 0; i < 4; i++) { //i + 1 porque las especialidades van de 1 a 4
        citas[i] = ContarCitas(especialidad, estado, n, i + 1);
    }

    maxc = citas[0];
    for (i = 1; i < 4; i++) { //busca la espcialidad con mas citas, es el numero de lineas que tiene la grafica
        if (citas[i] > maxc) {
            maxc = citas[i];
        }
    }

    if (maxc == 0) { //si todas se cancelaron no hay nada que dibujar
        printf("No hay citas activas para graficar.\n");
        return;
    }

    for (fila = maxc; fila >= 1; fila--) { //para cada fila de la grafica, desde la de mas arriba hasta la de abajo
        printf("%2d >", fila);
        for (i = 0; i < 4; i++) {
            if (citas[i] >= fila) { //si la especialidad tiene por lo menos fila citas, se dibuja su barra
                printf(" #######");
            } else {
                printf("        "); //si no, espacios del mismo ancho para que no se recorran las barras
            }
        }
        printf("\n");
    }

    // base de la grafica 
    printf("    +-------+-------+-------+-------+\n");
    printf("    I M.Gen I Pedia I Ginec I Odont I\n");
}

void f6_reporteDia(int especialidad[], int prioridad[], int estado[], int n) {
    int atendidos = 0, espera = 0, cancelados = 0, prioritarios = 0;
    int activas;

    for (int i = 0; i < n; i++) { //recorre todas las citas y va contando
        if (estado[i] == 0) {
            espera++;
        } else if (estado[i] == 1) {
            atendidos++;
        } else {
            cancelados++;
        }

        if (estado[i] != 2 && prioridad[i] == 1) { //pacientes con prioridad sin contar los cancelados
            prioritarios++;
        }
    }
    activas = n - cancelados;

    printf("\n===== REPORTE DEL DIA =====\n");
    printf("Citas registradas: %d\n", n);
    printf("Atendidas: %d\n", atendidos);
    printf("En espera: %d\n", espera);
    printf("Canceladas: %d\n", cancelados);
    printf("Pacientes con prioridad: %d", prioritarios);
    if (activas > 0) { //para no dividir entre 0 si todas se cancelaron
        printf(" (%.2f%% de las citas)", (double) prioritarios / activas * 100); //se convierte a double para que salgan decimales
    }
    printf("\n");

    printf("\nCitas por especialidad (sin contar canceladas):\n\n");
    f6_Histograma(especialidad, estado, n);
}

// Menu principal
void menu() {
    int opcion, regresar = 1;
    int n = 0; //numero de citas registradas en el dia
    //datos de cada cita, la posicion i es la cita con folio i + 1
    char nombres[50][50];
    char generos[50]; //M o F
    int edades[50], especialidad[50], prioridad[50];
    int estado[50]; //0 = en espera, 1 = atendido, 2 = cancelado

    do {
        system("clear");
        printf("\n===== HOSPITAL PUBLICO - MENU DE CITAS =====\n");
        printf("1. Registrar cita\n");
        printf("2. Ver lista de espera\n");
        printf("3. Atender siguiente paciente\n");
        printf("4. Consultar cita por folio\n");
        printf("5. Cancelar cita\n");
        printf("6. Reporte del dia\n");
        printf("0. Salir\n");
        printf("Selecciona la opcion que desea (1-6) o 0 para salir: ");

        // valida que lo ingresado sea un numero
        if (scanf("%d", &opcion) != 1) {
            opcion = -1;
        }
        while (getchar() != '\n'); // limpia el buffer

        if (opcion >= 2 && opcion <= 6 && n == 0) { //si todavia no hay citas se marca error
            printf("\nTodavia no hay citas registradas. Usa la opcion 1 para registrar una.\n");
        } else {
            switch (opcion) {
                case 1:
                    if (n == 50) { //ya no caben mas citas en los arreglos
                        printf("\nYa se lleno el registro de citas del dia.\n");
                    } else if (f1_registrarCita(nombres, edades, generos, especialidad, prioridad, estado, n) == 1) { //si se registro, hay una cita mas
                        n++;
                    }
                    break;

                case 2: {
                    int esp = PedirEspecialidad();
                    f2_listaEspera(nombres, especialidad, prioridad, estado, n, esp);
                    break;
                }

                case 3: {
                    int esp = PedirEspecialidad();
                    f3_atenderPaciente(nombres, especialidad, prioridad, estado, n, esp);
                    break;
                }

                case 4: {
                    int folio = PedirFolio(n);
                    f4_consultarCita(nombres, edades, generos, especialidad, prioridad, estado, n, folio);
                    break;
                }

                case 5: {
                    int folio = PedirFolio(n);
                    f5_cancelarCita(nombres, estado, folio);
                    break;
                }

                case 6:
                    f6_reporteDia(especialidad, prioridad, estado, n);
                    break;

                case 0:
                    regresar = 0;
                    break;

                default:
                    printf("Opcion invalida. Por favor seleccione un numero entre 1 y 6.\n");
                    printf("Presione enter para intentar de nuevo...");
                    while (getchar() != '\n'); //espera a que el usuario presione enter
                    break;
            }
        }

        if (opcion >= 1 && opcion <= 6) { // si se eligio una opcion valida, se pregunta si desea regresar o salir del menu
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
    //inicializa con la presentacion del proyecto
    printf("\n===== PROYECTO =====\n");
    printf("Fundamentos de Progra y Lab\n");
    printf("[Angel Nunez Zamudio]\n");

    printf("\nSistema de gestion de citas medicas para un hospital publico\n");

    printf("\nBienvenido al programa!\n");
    printf("Presione enter para comenzar...");
    while (getchar() != '\n'); // espera a que el usuario presione enter
    system("clear"); // limpia la pantalla de presentacion antes de mostrar el menu

    menu(); //llama al menu principal
    return 0;
}

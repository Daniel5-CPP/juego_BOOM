#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#ifdef _WIN32
#include <windows.h>

#endif

#define MAX_JUGADORES 100
#define MAX_NOMBRE 30
#define PUNTOS_POR_ACIERTO 3
#define NUM_JUGADORES 2

/* aqui estan los arreglos globlaes  */
char nombres[MAX_JUGADORES][MAX_NOMBRE];
int puntuaciones[MAX_JUGADORES];
int totalJugadores = 0;
char nombre[100];
int jugadores[NUM_JUGADORES]; // Indices de los jugadores registrados
int aciertos[NUM_JUGADORES], fallos[NUM_JUGADORES];
int puntos[NUM_JUGADORES];

void registrarJugador(void);
void mostrarPuntuaciones(void);
void jugar(void);
void mostrarResultadosFinales(void);
void pausar(void);

/* ===== UTILIDADES DE PANTALLA ===== */

void esperar(int milisegundos) {
#ifdef _WIN32
    Sleep(milisegundos);
#else
    (void)milisegundos;
#endif
}

void limpiarPantalla(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
#endif
}

// Banner grande del juego
void mostrarBanner(void) {
    printf("  ____   ___   ___  __  __ _ \n");
    printf(" | __ ) / _ \\ / _ \\|  \\/  | |\n");
    printf(" |  _ \\| | | | | | | |\\/| | |\n");
    printf(" | |_) | |_| | |_| | |  | |_|\n");
    printf(" |____/ \\___/ \\___/|_|  |_(_)\n");
    printf("\n");
}

// BOOMY: osito animatronico con mecha de bomba
void mostrarBoomy(void) {
    printf("              *\n");
    printf("              |\n");
    printf("     .--.  .-------.  .--.\n");
    printf("    /    \\/         \\/    \\\n");
    printf("    \\ ,, /|  (O) (O)  |\\ ,, /\n");
    printf("     '--' |   ___   | '--'\n");
    printf("          |  (_^_)  |\n");
    printf("          | |_|_|_| |\n");
    printf("           '-.___.-'\n\n");
}

// Pausa hasta que el jugador presione ENTER
void pausar(void) {
    int c;
    printf("\nPresiona ENTER para continuar...");
    fflush(stdout);
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Barra de vidas tipo bateria
void barraVidas(int vidas) {
    printf("[");
    for (int i = 0; i < 3; i++) {
        if (i < vidas) printf("#");
        else printf("-");
    }
    printf("] %d/3", vidas);
}

void mostrarVidas(int vidasJ1, int vidasJ2) {
    printf("\n%s: ", nombres[jugadores[0]]);
    barraVidas(vidasJ1);
    printf(" | %s: ", nombres[jugadores[1]]);
    barraVidas(vidasJ2);
    printf("\n-------------------------------\n");
}

// Menu principal
void mostrarMenu(void) {
    limpiarPantalla();
    mostrarBanner();
    mostrarBoomy();

    printf("+----------------------------------------------+\n");
    printf("|                   M E N U                    |\n");
    printf("+----------------------------------------------+\n");
    printf("| %-44s |\n", "> 1. Registrar jugador");
    printf("| %-44s |\n", "> 2. Verificar puntuaciones");
    printf("| %-44s |\n", "> 3. Jugar");
    printf("| %-44s |\n", "> 4. Salir");
    printf("+----------------------------------------------+\n");
    printf("\n");
    printf("Seleccione una opcion > ");
    fflush(stdout);
}

// Funciones compartidas para leer datos sin dejar residuos en la entrada
int leerNombre(void) {
    int c, i = 0, largo = 0;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (i < (int)sizeof(nombre) - 1) nombre[i++] = (char)c;
        else largo = 1;
    }
    nombre[i] = '\0';
    if (c == EOF && i == 0) return 0;
    return largo ? -1 : 1;
}

// Lee una opcion entera de una linea completa
int leerOpcion(void) {
    int c, valor = 0, digitos = 0, invalido = 0, terminado = 0;
    while ((c = getchar()) != '\n' && c != EOF) {
        if (c >= '0' && c <= '9' && !terminado) {
            digitos = 1;
            if (valor > 1000) invalido = 1;
            else valor = valor * 10 + c - '0';
        } else if (c == ' ' || c == '\t' || c == '\r') {
            if (digitos) terminado = 1;
        } else invalido = 1;
    }
    if (c == EOF && !digitos) return -2;
    return invalido || !digitos ? -1 : valor;
}

// REGISTRO Y RANKING

/* con este se busca a los juagdores sino existe es un -1 y se devuelve? */
int buscarJugador(void) {
    for (int i = 0; i < totalJugadores; i++) {
        if (strcmp(nombres[i], nombre) == 0) {
            return i;
        }
    }
    return -1;
}

/* aqui se registarn a los jugadores
    0 -> registrado | -1 -> duplicado | -2 -> lleno
   -3 -> vacio      | -4 -> nombre muy largo */
int guardarJugador(void) {
    if (totalJugadores >= MAX_JUGADORES) return -2;
    if (strlen(nombre) == 0 || strspn(nombre, " \t\r") == strlen(nombre)) return -3;
    if (strlen(nombre) >= MAX_NOMBRE) return -4;
    if (buscarJugador() != -1) return -1;

    strcpy(nombres[totalJugadores], nombre);
    puntuaciones[totalJugadores] = 0;
    totalJugadores++;
    return 0;
}

void registrarJugador(void) {
    int resultado;
    limpiarPantalla();
    printf("\n===== REGISTRAR JUGADOR =====\n");
    if (totalJugadores >= MAX_JUGADORES) {
        printf("Error: no caben mas jugadores.\n");
        pausar();
        return;
    }
    printf("Registra tu nombre para comenzar.\n\n");
    printf("0. Salir al Menu\n\n");
    do {
        printf("Introduce tu nombre de jugador > ");
        fflush(stdout);
        int lectura = leerNombre();
        if (lectura == 0) return;
        if (lectura == 1 && strcmp(nombre, "0") == 0) return; // volver al menu
        resultado = lectura == -1 ? -4 : guardarJugador();
        switch (resultado) {
            case 0: printf("Jugador registrado con 0 puntos.\n"); break;
            case -1: printf("Error: ese nombre ya existe.\n"); break;
            case -2: printf("Error: no caben mas jugadores.\n"); return;
            case -3: printf("Error: el nombre no puede estar vacio.\n"); break;
            case -4: printf("Error: el nombre es demasiado largo (max %d).\n", MAX_NOMBRE - 1); break;
        }
    } while (resultado != 0);
    pausar();
}

void mostrarPuntuaciones(void) {
    int pos, ranking[MAX_JUGADORES], auxiliar;
    limpiarPantalla();
    printf("\n===== PUNTUACIONES =====\n");
    if (totalJugadores == 0) {
        printf("No hay jugadores registrados.\n");
        pausar();
        return;
    }
    do {
        printf("Ingrese el nombre del jugador > ");
        fflush(stdout);
        int lectura = leerNombre();
        if (lectura == 0) return;
        pos = lectura == 1 ? buscarJugador() : -1;
        if (pos == -1) printf("Jugador no encontrado.\n");
    } while (pos == -1);

    // Ordenar indices sin modificar los arreglos originales
    for (int i = 0; i < totalJugadores; i++) ranking[i] = i;
    for (int i = 0; i < totalJugadores - 1; i++) {
        for (int j = 0; j < totalJugadores - 1 - i; j++) {
            if (puntuaciones[ranking[j]] < puntuaciones[ranking[j + 1]]) {
                auxiliar = ranking[j];
                ranking[j] = ranking[j + 1];
                ranking[j + 1] = auxiliar;
            }
        }
    }
    printf("\nHola %s tu puntuacion mas alta es %d puntos\n", nombres[pos], puntuaciones[pos]);
    for (int i = 0; i < totalJugadores; i++) {
        if (ranking[i] == pos) printf("Actualmente te encuentras en la posicion %d del Ranking.\n", i + 1);
    }
    printf("\n======== RANKING ========\n");
    for (int i = 0; i < totalJugadores; i++) {
        printf("%d. %s - %d puntos\n", i + 1, nombres[ranking[i]], puntuaciones[ranking[i]]);
    }
    pausar();
}

//  MECANICAS DEL JUEGO

// Funcion para decidir al azar que jugador empieza
int decidirJugadorInicial(void) {
    int turno = rand() % 2;
    printf("El jugador %s empieza primero\n", nombres[jugadores[turno]]);
    printf("%s sera el Jugador 1 y %s el Jugador 2.\n", nombres[jugadores[turno]], nombres[jugadores[1 - turno]]);
    esperar(1500);
    limpiarPantalla();
    return turno;
}

// Funcion del juego
void Juego(int multiplo, int limite) {
    int numero = 1, vidasJ1 = 3, vidasJ2 = 3, aciertosJ1 = 0, aciertosJ2 = 0, fallosJ1 = 0, fallosJ2 = 0;
    char respuesta[12], jugada[100];

    printf("\n===== PREPARENSE PARA JUGAR =====\n");
    esperar(1500);
    // Se decide quien empieza antes de comenzar la partida
    limpiarPantalla();
    int actual = decidirJugadorInicial();

    mostrarVidas(vidasJ1, vidasJ2);

    // Ciclo del juego
    while (vidasJ1 > 0 && vidasJ2 > 0 && numero <= limite) {
        // Comprobacion de si el numero es multiplo
        if (numero % multiplo == 0) {
            strcpy(respuesta, "BOOM!");
        } else {
            sprintf(respuesta, "%d", numero);
        }

        printf("Turno de: %s > ", nombres[jugadores[actual]]);
        fflush(stdout);
        int lectura = leerNombre();
        if (lectura == 0) return;
        strcpy(jugada, nombre);
        for (int i = 0; jugada[i] != '\0'; i++) {
            jugada[i] = (char)toupper((unsigned char)jugada[i]);
        }

        if (lectura == 1 && strcmp(jugada, respuesta) == 0) {
            printf("Correcto!\n");
            if (actual == 0) {
                aciertosJ1++;
            } else {
                aciertosJ2++;
            }
        } else {
            printf("Incorrecto! la respuesta correcta es: %s\n", respuesta);
            if (actual == 0) {
                vidasJ1--;
                fallosJ1++;
            } else {
                vidasJ2--;
                fallosJ2++;
            }
        }

        // Mostrar las vidas actualizadas despues de cada jugada
        mostrarVidas(vidasJ1, vidasJ2);
        if (numero % multiplo == 0 || strcmp(jugada, respuesta) != 0 || lectura != 1) {
            esperar(1500);
            limpiarPantalla();
            mostrarVidas(vidasJ1, vidasJ2);
        }

        numero++;
        actual = 1 - actual; // Cambio de turno
    }

    // Resultado final
    limpiarPantalla();
    mostrarBanner();
    mostrarVidas(vidasJ1, vidasJ2);
    if (vidasJ1 == 0) {
        printf("La bomba exploto! Felicidades %s, ganaste!\n", nombres[jugadores[1]]);
    } else if (vidasJ2 == 0) {
        printf("La bomba exploto! Felicidades %s, ganaste!\n", nombres[jugadores[0]]);
    } else if (vidasJ1 > vidasJ2) {
        printf("Felicidades %s, ganaste!\n", nombres[jugadores[0]]);
    } else if (vidasJ2 > vidasJ1) {
        printf("Felicidades %s, ganaste!\n", nombres[jugadores[1]]);
    } else {
        printf("Empate!\n");
    }

    printf("\nEstadisticas:\n");
    printf("%s -> Aciertos: %d | Fallos: %d\n", nombres[jugadores[0]], aciertosJ1, fallosJ1);
    printf("%s -> Aciertos: %d | Fallos: %d\n", nombres[jugadores[1]], aciertosJ2, fallosJ2);

    aciertos[0] = aciertosJ1;
    aciertos[1] = aciertosJ2;
    fallos[0] = fallosJ1;
    fallos[1] = fallosJ2;
    mostrarResultadosFinales();
}

// Funcion que define el multiplo segun el modo elegido y ejecuta el juego
void iniciarModo(int modoJuego) {
    int multiplo;
    if (modoJuego == 1) {
        multiplo = 3;
    } else if (modoJuego == 2) {
        multiplo = 7;
    } else return;
    int limite = multiplo * 30; // 90 para el 3 y 210 para el 7

    limpiarPantalla();
    printf("\n===== MODO DE JUEGO =====\n");
    printf("Multiplos de %d\n", multiplo);
    esperar(1500);
    limpiarPantalla();
    printf("El juego consiste en que ambos jugadores deben ir escribiendo consecutivamente los numeros del 1 al %d,\npero si el numero es multiplo de %d el jugador debe escribir BOOM!\n", limite, multiplo);
    esperar(5000);
    limpiarPantalla();

    Juego(multiplo, limite);
}

void jugar(void) {
    int modoJuego;
    // Menu para elegir el modo de juego
    do {
        limpiarPantalla();
        printf("\n===== JUGAR =====\n");
        printf("Elije un modo de juego:\n\n1. Multiplos de 3\n2. Multiplos de 7\n\nSeleccione una opcion > ");
        fflush(stdout);
        modoJuego = leerOpcion();
        if (modoJuego == -2) return;
        if (modoJuego <= 0 || modoJuego > 2) {
            printf("Opcion invalida, intente de nuevo\n");
            esperar(1000);
        }
    } while (modoJuego <= 0 || modoJuego > 2);

    // Buscar a los dos jugadores en el registro
    printf("\n");
    for (int i = 0; i < NUM_JUGADORES; i++) {
        printf("Ingrese el nombre del jugador %d > ", i + 1);
        fflush(stdout);
        int lectura = leerNombre();
        if (lectura == 0) return;
        jugadores[i] = lectura == 1 ? buscarJugador() : -1;
        if (jugadores[i] == -1) {
            printf("Jugador no encontrado. Primero deben registrarse para poder jugar.\n");
            pausar();
            return;
        }
    }
    if (jugadores[0] == jugadores[1]) {
        printf("Deben participar dos jugadores diferentes.\n");
        pausar();
        return;
    }
    esperar(1000);
    limpiarPantalla();
    iniciarModo(modoJuego);
    pausar();
}

// PUNTUACIONES: AVANCE CORREGIDO Y COMPLETADO

// 1. Calcular puntos base BOOM
int calcularPuntosJugador(int correctas) {
    return correctas * PUNTOS_POR_ACIERTO;
}

// 2 y 3. Bonificaciones y penalizaciones BOOM
int aplicarReglasBoom(int puntosBase, int errores) {
    int puntos = puntosBase;
    if (errores == 0) {
        puntos *= 2;
    } else if (errores == 1) {
        puntos += 30;
    } else if (errores == 2) {
        puntos += 15;
    } else if (errores == 3) {
        puntos -= 10;
    }
    return puntos;
}

// 4. Bonificacion por empate en BOOM
int bonificacionEmpateBoom(int puntos, int esEmpate) {
    if (esEmpate) {
        return puntos + 20;
    }
    return puntos;
}

// 5. Comparar con record
void compararConRecord(int puntos, int indiceJugador) {
    int recordAnterior = puntuaciones[indiceJugador];
    if (puntos > recordAnterior) {
        printf(">>> NUEVO RECORD BOOM! %d -> %d <<<\n", recordAnterior, puntos);
        puntuaciones[indiceJugador] = puntos;
    } else {
        printf("Record actual BOOM: %d | Tu puntaje: %d\n", recordAnterior, puntos);
    }
}

// 6. Mostrar resultado final de partida BOOM
void mostrarResultadosFinales(void) {
    for (int i = 0; i < NUM_JUGADORES; i++) {
        int base = calcularPuntosJugador(aciertos[i]);
        puntos[i] = aplicarReglasBoom(base, fallos[i]);
    }
    if (puntos[0] == puntos[1]) {
        printf("\nEMPATE a %d puntos! BONUS +20 para ambos.\n", puntos[0]);
        for (int i = 0; i < NUM_JUGADORES; i++) {
            puntos[i] = bonificacionEmpateBoom(puntos[i], 1);
        }
    }
    // Tabla final (ya con el bonu)
    printf("\n===== RESULTADOS BOOM =====\n");
    for (int i = 0; i < NUM_JUGADORES; i++) {
        printf("%s | Aciertos: %d | Fallos: %d | PUNTOS: %d\n",
               nombres[jugadores[i]], aciertos[i], fallos[i], puntos[i]);
        compararConRecord(puntos[i], jugadores[i]);
    }
    printf("----------------------------\n");
}

// MENU PRINCIPAL

int main(void) {
    int opcion = 0; // Variable para la opcion del menu
    srand((unsigned int)time(NULL));
    do { // Menu de opciones
        mostrarMenu();
        opcion = leerOpcion();
        if (opcion == -2) break;

        switch (opcion) {
            case 1:
                registrarJugador();
                break;
            case 2:
                mostrarPuntuaciones();
                break;
            case 3:
                jugar();
                break;
            case 4:
                limpiarPantalla();
                mostrarBanner();
                printf("Gracias por jugar BOOM! owO\nQue tengas un buen dia!\n\n");
                break;
            default:
                printf("\nOpcion no valida.\n");
                esperar(1000);
                break;
        }
    } while (opcion != 4);
    return 0;
}

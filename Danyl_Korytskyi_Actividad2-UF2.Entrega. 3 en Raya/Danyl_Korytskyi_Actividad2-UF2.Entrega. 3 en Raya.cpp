#include <stdio.h>

void inicializarTablero(char* tablero);
void mostrarTablero(char* tablero);
int movimientoJugador(char* tablero);
int movimientoCPU(char* tablero);
char comprobarGanador(char* tablero);

int main() {
    char tablero[9];
    int seguir = 1;
    int ganadas = 0, perdidas = 0;

    while (seguir) {
        inicializarTablero(tablero);

        char ganador = ' ';
        int turnoJugador = 1;

        while (ganador == ' ') {
            mostrarTablero(tablero);

            if (turnoJugador) {
                movimientoJugador(tablero);
            }
            else {
                movimientoCPU(tablero);
            }

            ganador = comprobarGanador(tablero);
            turnoJugador = !turnoJugador;
        }

        mostrarTablero(tablero);

        if (ganador == 'X') {
            printf("¡Has ganado!\n");
            ganadas++;
        }
        else if (ganador == 'O') {
            printf("Has perdido...\n");
            perdidas++;
        }
        else {
            printf("Empate.\n");
        }

        printf("¿Quieres jugar otra vez? (1=si / 0=no): ");
        scanf_s("%d", &seguir);
    }

    printf("\n--- HISTORIAL ---\n");
    printf("%d ganadas\n", ganadas);
    printf("%d perdidas\n", perdidas);

    return 0;
}

void inicializarTablero(char* tablero) {
    for (int i = 0; i < 9; i++)
        tablero[i] = ' ';
}

void mostrarTablero(char* tablero) {
    printf("\n");
    for (int i = 0; i < 9; i += 3) {
        printf(" %c | %c | %c \n", tablero[i], tablero[i + 1], tablero[i + 2]);
        if (i < 6) printf("---|---|---\n");
    }
    printf("\n");
}

int movimientoJugador(char* tablero) {
    int pos = -1;
    do {
        printf("Elige posicion (1-9): ");
        scanf_s("%d", &pos);
        pos--;
    } while (pos < 0 || pos > 8 || tablero[pos] != ' ');

    tablero[pos] = 'X';
    return pos;
}

int movimientoCPU(char* tablero) {
    for (int i = 0; i < 9; i++) {
        if (tablero[i] == ' ') {
            tablero[i] = 'O';
            return i;
        }
    }
    return -1;
}

char comprobarGanador(char* tablero) {
    int lineas[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for (int i = 0; i < 8; i++) {
        int a = lineas[i][0], b = lineas[i][1], c = lineas[i][2];
        if (tablero[a] != ' ' &&
            tablero[a] == tablero[b] &&
            tablero[b] == tablero[c]) {
            return tablero[a];
        }
    }

    for (int i = 0; i < 9; i++)
        if (tablero[i] == ' ') return ' ';

    return 'E';
}

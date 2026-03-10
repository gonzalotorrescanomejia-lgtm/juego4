#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <time.h>

#define FILAS 10
#define COLUMNAS 10
#define TROFEOS_OBJETIVO 10

enum EstadoJuego{
    MENU,
    JUGANDO,
    INSTRUCCIONES,
    SALIR
};

void mostrarMapa(char mapa[FILAS][COLUMNAS]){

    for(int i=0;i<FILAS;i++){
        for(int j=0;j<COLUMNAS;j++){
            printf("%c ", mapa[i][j]);
        }
        printf("\n");
    }
}

void inicializarMapa(char mapa[FILAS][COLUMNAS]){

    char temp[FILAS][COLUMNAS] = {
        {'#','#','#','#','#','#','#','#','#','#'},
        {'#','P',' ',' ','#',' ',' ',' ',' ','#'},
        {'#',' ','#',' ','#',' ','#','#',' ','#'},
        {'#',' ','#',' ',' ',' ',' ','#',' ','#'},
        {'#',' ','#','#','#','#',' ','#',' ','#'},
        {'#',' ',' ',' ',' ','#',' ',' ',' ','#'},
        {'#','#','#','#',' ','#','#','#',' ','#'},
        {'#',' ',' ','#',' ',' ',' ','#',' ','#'},
        {'#',' ',' ',' ',' ','#',' ',' ',' ','#'},
        {'#','#','#','#','#','#','#','#','#','#'}
    };

    for(int i=0;i<FILAS;i++){
        for(int j=0;j<COLUMNAS;j++){
            mapa[i][j]=temp[i][j];
        }
    }
}

void generarTrofeo(char mapa[FILAS][COLUMNAS]){

    int x,y;

    do{
        x = rand()%FILAS;
        y = rand()%COLUMNAS;
    }while(mapa[x][y] != ' ');

    mapa[x][y] = 'T';
}

void mostrarHUD(int x,int y,char tecla,int choques,int trofeos){

    printf("\n---------------------------------\n");
    printf("POSICION: X=%d Y=%d\n",x,y);
    printf("ULTIMA TECLA: %c\n",tecla);
    printf("CHOQUES: %d\n",choques);
    printf("TROFEOS: %d / %d\n",trofeos,TROFEOS_OBJETIVO);
    printf("---------------------------------\n");
}

void mostrarMenu(){

    printf("\n===== MENU PRINCIPAL =====\n");
    printf("1. Iniciar Juego\n");
    printf("2. Instrucciones\n");
    printf("3. Salir\n");
}

void mostrarInstrucciones(){

    printf("\n===== INSTRUCCIONES =====\n");
    printf("Recolecta 10 trofeos (T) para ganar.\n");
    printf("Controles:\n");
    printf("W = Arriba\n");
    printf("S = Abajo\n");
    printf("A = Izquierda\n");
    printf("D = Derecha\n");
    printf("Q = Volver al menu\n");
    printf("\nPresiona cualquier tecla para volver...\n");

    _getch();
}

int main(){

    srand(time(NULL));

    char mapa[FILAS][COLUMNAS];

    int jugadorX=1;
    int jugadorY=1;

    int choques=0;
    int trofeos=0;

    char tecla='-';

    enum EstadoJuego estado = MENU;

    while(estado!=SALIR){

        if(estado==MENU){

            system("cls");
            mostrarMenu();

            char opcion=_getch();

            if(opcion=='1'){

                inicializarMapa(mapa);

                jugadorX=1;
                jugadorY=1;
                choques=0;
                trofeos=0;

                generarTrofeo(mapa);

                estado=JUGANDO;
            }

            else if(opcion=='2'){
                estado=INSTRUCCIONES;
            }

            else if(opcion=='3'){
                estado=SALIR;
            }
        }

        else if(estado==INSTRUCCIONES){

            system("cls");
            mostrarInstrucciones();
            estado=MENU;
        }

        else if(estado==JUGANDO){

            system("cls");

            mostrarMapa(mapa);
            mostrarHUD(jugadorX,jugadorY,tecla,choques,trofeos);

            printf("\nMover (W A S D) | Q=Menu\n");

            tecla=_getch();

            int nuevaX=jugadorX;
            int nuevaY=jugadorY;

            if(tecla=='w'||tecla=='W') nuevaX--;
            else if(tecla=='s'||tecla=='S') nuevaX++;
            else if(tecla=='a'||tecla=='A') nuevaY--;
            else if(tecla=='d'||tecla=='D') nuevaY++;
            else if(tecla=='q'||tecla=='Q'){

                printf("\nSalir al menu? (S/N)\n");
                char c=_getch();

                if(c=='s'||c=='S')
                    estado=MENU;

                continue;
            }
            else{

                printf("\nComando no valido\n");
                _getch();
                continue;
            }

            if(mapa[nuevaX][nuevaY]=='#'){

                choques++;

                printf("\nChocaste contra una pared!\n");
                _getch();
                continue;
            }

            if(mapa[nuevaX][nuevaY]=='T'){

                trofeos++;

                if(trofeos<TROFEOS_OBJETIVO)
                    generarTrofeo(mapa);
            }

            mapa[jugadorX][jugadorY]=' ';

            jugadorX=nuevaX;
            jugadorY=nuevaY;

            mapa[jugadorX][jugadorY]='P';

            if(trofeos==TROFEOS_OBJETIVO){

                system("cls");

                mostrarMapa(mapa);

                printf("\nFELICIDADES GANASTE!\n");
                printf("Recolectaste los %d trofeos\n",TROFEOS_OBJETIVO);
                printf("Choques contra paredes: %d\n",choques);

                printf("\nPresiona una tecla para volver al menu");
                _getch();

                estado=MENU;
            }
        }
    }

    printf("\nGracias por jugar!\n");

    return 0;
}
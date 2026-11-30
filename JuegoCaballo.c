#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 8

int imprimirTablero(int[SIZE][SIZE],int);
int imprimirCuadrado(int,int,int);
int calcularEspaciosOcupados(int[SIZE][SIZE]);
int main(){
    int tablero[SIZE][SIZE] = {0};
    int x,y;
    unsigned short int lugarElegido = 0;
    int movimientosRealizados = 0;
    
    srand(time(NULL));
    x = rand()%SIZE;
    y = rand()%SIZE;

    while(1){

    //printf("%d %d\n",x+1,y+1);
    //printf("%d %d\n",x,y);
    int movimientos[8][2] = {
        {x+2,y+1},
        {x+2,y-1},

        {x+1,y-2},
        {x-1,y-2},

        {x-2,y-1},
        {x-2,y+1},

        {x-1,y+2},
        {x+1,y+2},
    };
    int movimientosDisponibles[8][2] = {0};

    tablero[x][y] = 1;
    int longitud = 0;
    for (size_t i = 0; i < 8; i++)
    {
        if(((movimientos[i][0]<=SIZE-1)&&(movimientos[i][0]>=0))&&((movimientos[i][1]<=SIZE-1)&&(movimientos[i][1]>=0))&&(tablero[movimientos[i][0]][movimientos[i][1]]!=2)){
            
            movimientosDisponibles[longitud][0] = movimientos[i][0];
            movimientosDisponibles[longitud][1] = movimientos[i][1];
            longitud++;
            tablero[movimientos[i][0]][movimientos[i][1]] = 10+longitud;
        }        
    }
    imprimirTablero(tablero,movimientosRealizados);
    if (longitud != 0){
        //continua
        printf("%s\n","Elige un lugar disponible para moverte");
        
        do{
            scanf("%d",&lugarElegido);
            if ((lugarElegido>=0)&&(lugarElegido<=longitud)){
                printf("Moviendose al lugar %u\n",lugarElegido);
                //printf("%d %d",movimientosDisponibles[lugarElegido][0],movimientosDisponibles[lugarElegido][1]);
                tablero[x][y] = 2;
                movimientosRealizados++;
                x = movimientosDisponibles[lugarElegido-1][0];
                y = movimientosDisponibles[lugarElegido-1][1];

                for (size_t i = 0; i < longitud; i++)
                {
                    tablero[movimientosDisponibles[i][0]][movimientosDisponibles[i][1]] = 0;
                }
                
            }else{
                puts("Numero invalido, intenta denuevo");
            }

        }while((lugarElegido>longitud)||(lugarElegido<0));


    }else{
        //perdio o gano
        
        puts("No quedan lugares disponibles para moverte");
        int Espacios = calcularEspaciosOcupados(tablero);
        
        if (Espacios == (SIZE*SIZE)){
            printf("%s","Ganaste!");
            
            
        }else{
            printf("%s","Perdiste..");
            
            
        }
        printf(" Visitastes a %d de %d espacios\n",Espacios,SIZE*SIZE);
        scanf("%d",&lugarElegido);
        break;
    }
    }
    

    

    return 0;
}
/*tipos:
0 = espacio vacio
1 = caballo
2 = espacio ya viajado
11-18 = movimientos del caballo
*/
int imprimirTablero(int tablero[SIZE][SIZE],int movimientosRealizados){
    int Espacios = calcularEspaciosOcupados(tablero);
    printf("Movimientos realizados %d | casillas visitadas %d/%d\n",movimientosRealizados,Espacios,SIZE*SIZE);
    printf("  ");
    for (size_t i = 0; i < SIZE; i++)
    {
        printf(" %c ","HGFEDCBA"[i]);
    }
    puts("");
    for (size_t y = 0; y < SIZE; y++)
    {
        printf("%d ",(y+1));
        for (size_t x = 0; x < SIZE; x++)
        {
            imprimirCuadrado(tablero[x][y],x,y);
            
        }
        puts("");
    }
    
    return 0;
}
int imprimirCuadrado(int tipo,int x, int y){
    if (x%2 == y%2){
        printf("%s","(");
    }else{
        printf("%s","[");
    }
    switch(tipo)
    {
    case 0:
        printf("%s"," ");
        break;
    case 1:
        printf("%s","K");
        break;
    case 2:
        printf("%s","#");
        break;
    default:
        printf("%d",tipo-10);
        break;
    }
    if (x%2 == y%2){
        printf("%s",")");
    }else{
        printf("%s","]");
    }
    return 0;
}
int calcularEspaciosOcupados(int tablero[SIZE][SIZE]){
    int Espacios = 0;
    for (size_t y = 0; y < SIZE; y++)
    {
        for (size_t x = 0; x < SIZE; x++)
        {
            if(tablero[x][y] == 2){
                Espacios++;
            }
        }
    }   
    return Espacios+1;
}
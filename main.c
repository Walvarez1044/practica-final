#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Apellido, Nombre


// ─── Structs ────────────────────────────────────────────────────────────────





typedef struct {
    char direccion[10];
    int  intensidad;
} VientoST;

typedef struct {
    char  tipo[20];
    float altura;
    int   cobertura;
} NubosidadST;

typedef struct {
    char       fecha[20];
    float      precipitacion;
    int        temperaturaMAX;
    int        temperaturaMIN;
    int        presionAtmosferica;
    NubosidadST nubes;
    VientoST   viento;
} ClimaST;

// ─── Prototipos ─────────────────────────────────────────────────────────────
//
void    cargarUnClima(FILE *archivo);
void    cargarClimas();
void mostrarClimaRecursivo(FILE *archivo);
int arregloCalurosos(ClimaST **arreglo);
int diaMayorViento(ClimaST *arreglo, int cant);


int main() {

    int opcion;

    do{
        system("cls");

        printf("\n===>SISTEMA METEREOLOGICO<===\n\n");

        printf("1.- Cargar Registro de Climas\n");
        printf("2.- Mostrar Registros de Clima\n");
        printf("3.- Mostrar dias calurosos >= 30 grados\n");
        printf("4.- Dia de mayor intensidad de viento\n");
        printf("0.- Salir\n");

        printf("ELIJA LA OPCION QUE DESEA UTILIZAR: \n");
        scanf("%d", &opcion);

        switch(opcion){
            //ejercicio 1
        case 1:
            system("cls");

            cargarClimas();

            system("pause");
            break;
            //ejercicio 2
        case 2:{
            system("cls");

            FILE *arch = fopen("clima.dat", "rb");

            if(arch == NULL){
                printf("No existe archivo de datos.\n");
            }else{
                printf("\n===REGISTRO DE CLIMAS ALMACENADOS===\n");
                mostrarClimaRecursivo(arch);

                fclose(arch);
            }


            system("pause");
            break;
        }
            //ejercicio 3
        case 3:{
            system("cls");

            ClimaST *arreglo;
            int cant = arregloCalurosos(&arreglo);

            if(cant > 0){
                printf("\n===REGISTRO DE DIAS CALUROSOS (TEMP. >= 30 GRADOS)===");
                for(int i = 0; i < cant; i++){
                    printf("\n (%d) %s - Temp MAX: %d grados\n", i+1, arreglo[i].fecha,arreglo[i].temperaturaMAX);
                }
            }
            free(arreglo);

            system("pause");
            break;
            }
            //ejercicio 4
        case 4:{
            system("cls");

            ClimaST *arreglo = NULL;
            int cant = arregloCalurosos(&arreglo);

            diaMayorViento(arreglo, cant);
            free(arreglo);

            system("pause");
            break;
            }
        }


    }while(opcion != 0);






//    int opcion;
//
//    do {
//        printf("\n╔══════════════════════════════════════╗\n");
//        printf("║     SISTEMA METEOROLOGICO             ║\n");
//        printf("╠══════════════════════════════════════╣\n");
//        printf("║  1. Cargar registros de clima         ║\n");
//        printf("║  2. Mostrar todos los registros       ║\n");
//        printf("║  3. Filtrar dias calurosos (>=30 C)   ║\n");
//        printf("║  4. Dia con mayor viento (calurosos)  ║\n");
//        printf("║  5. Gestionar investigadores          ║\n");
//        printf("║  0. Salir                             ║\n");
//        printf("╚══════════════════════════════════════╝\n");
//        printf("Opcion: ");
//        scanf("%d", &opcion);
//
//        switch (opcion) {
//
//            // Ejercicio 1
//            case 1:
//                cargarClimas();
//                break;
//
//            // Ejercicio 2
//            case 2: {
//                FILE *arch = fopen("clima.dat", "rb");
//                if (arch == NULL) {
//                    printf("No existe el archivo de datos.\n");
//                } else {
//                    printf("\n=== Registros almacenados ===\n");
//                    mostrarRegistrosRecursivo(arch);
//                    fclose(arch);
//                }
//                break;
//            }
//
//            // Ejercicio 3
//            case 3: {
//                ClimaST *arregloCalurosos = NULL;
//                int cant = pasarCalurosos(&arregloCalurosos);
//
//                if (cant > 0) {
//                    printf("\n=== Dias calurosos (tempMAX >= 30) ===\n");
//                    for (int i = 0; i < cant; i++) {
//                        printf("  [%d] %s  -  TempMAX: %d grados\n",
//                               i + 1,
//                               arregloCalurosos[i].fecha,
//                               arregloCalurosos[i].temperaturaMAX);
//                    }
//                }
//                free(arregloCalurosos);
//                break;
//            }
//
//            // Ejercicio 4 (requiere re-cargar el arreglo)
//            case 4: {
//                ClimaST *arregloCalurosos = NULL;
//                int cant = pasarCalurosos(&arregloCalurosos);
//
//                diaMayorViento(arregloCalurosos, cant);
//
//                free(arregloCalurosos);
//                break;
//            }
//
//            // Ejercicio 5
//            case 5:
//                gestionInvestigadores();
//                break;
//
//            case 0:
//                printf("Hasta luego.\n");
//                break;
//
//            default:
//                printf("Opcion invalida.\n");
//        }
//
//    } while (opcion != 0);
//
    return 0;
}
//// ────────────────────────────────────────────────────────────────────────────
////  Ejercicio 1 – Cargar un registro y guardarlo en archivo
//// ────────────────────────────────────────────────────────────────────────────
//
///* Carga los datos de UN día desde teclado y los escribe en el archivo. */

/*typedef struct {
    char       fecha[20];
    float      precipitacion;
    int        temperaturaMAX;
    int        temperaturaMIN;
    int        presionAtmosferica;
    NubosidadST nubes;
    VientoST   viento;
} ClimaST;*/

void cargarUnClima(FILE *archivo){
    ClimaST clima;

    printf("\nFecha (dd/mm/aaaa): ");
    scanf("%s", &clima.fecha);

    printf("\nPrecipitacion (mm): ");
    scanf("%f", &clima.precipitacion);

    printf("\nTemperatura MAX: ");
    scanf("%d", &clima.temperaturaMAX);

    printf("\nTemperatura MIN: ");
    scanf("%d", &clima.temperaturaMIN);

    printf("\nPresion Atmosferica (HPa): ");
    scanf("%d", &clima.presionAtmosferica);

    printf("\n-- NUBOSIDAD --\n");

    printf("\nTipo de nube: ");
    scanf("%s", &clima.nubes.tipo);
    printf("\nAltura (m): ");
    scanf("%f", &clima.nubes.altura);
    printf("\nCobertura (%%): ");
    scanf("%d", &clima.nubes.cobertura);

    printf("\n-- VIENTO --\n");
    printf("\nDireccion (N/S/E/O): ");
    scanf("%s", &clima.viento.direccion);
    printf("\nInternsidad (km/h): ");
    scanf("%d", &clima.viento.intensidad);

    fwrite(&clima, sizeof(ClimaST), 1, archivo);
    printf("\nRegistro guardado correctamente\n");

}

//void cargarUnClima(FILE *archivo) {
//    ClimaST c;
//
//    printf("  Fecha (dd/mm/aaaa): ");
//    scanf("%s", c.fecha);
//
//    printf("  Precipitacion (mm): ");
//    scanf("%f", &c.precipitacion);
//
//    printf("  Temperatura MAX: ");
//    scanf("%d", &c.temperaturaMAX);
//
//    printf("  Temperatura MIN: ");
//    scanf("%d", &c.temperaturaMIN);
//
//    printf("  Presion atmosferica (hPa): ");
//    scanf("%d", &c.presionAtmosferica);
//
//    printf("  -- Nubosidad --\n");
//    printf("  Tipo de nube: ");
//    scanf("%s", c.nubes.tipo);
//    printf("  Altura (m): ");
//    scanf("%f", &c.nubes.altura);
//    printf("  Cobertura (%%): ");
//    scanf("%d", &c.nubes.cobertura);
//
//    printf("  -- Viento --\n");
//    printf("  Direccion (N/S/E/O...): ");
//    scanf("%s", c.viento.direccion);
//    printf("  Intensidad (km/h): ");
//    scanf("%d", &c.viento.intensidad);
//
//    fwrite(&c, sizeof(ClimaST), 1, archivo);
//    printf("  [Registro guardado correctamente]\n\n");
//}
//
///* Permite cargar cuantos registros desee el usuario. */

void cargarClimas(){
    char seguir = 's';

    FILE *archivo = fopen("clima.dat", "ab");

    if (archivo!= NULL){
        while(seguir == 's' || seguir == 'S'){
            printf("===NUEVO DE REGISTRO DE CLIMA===\n");
            cargarUnClima(archivo);

            printf("\nDesea cargar otro registro? (s/n)\n");
            scanf(" %c", &seguir);
        }
        }else{
            printf("ERROR!: No se pudo abrir el archivo\n");

        fclose(archivo);
    }
}


//void cargarClimas() {
//    FILE *archivo = fopen("clima.dat", "ab");
//    if (archivo == NULL) {
//        printf("Error: no se pudo abrir el archivo.\n");
//        return;
//    }
//
//    char seguir = 's';
//    while (seguir == 's' || seguir == 'S') {
//        printf("=== Nuevo registro de clima ===\n");
//        cargarUnClima(archivo);
//        printf("Desea cargar otro registro? (s/n): ");
//        scanf(" %c", &seguir);
//    }
//
//    fclose(archivo);
//}
//
//// ────────────────────────────────────────────────────────────────────────────
////  Ejercicio 2 – Mostrar registros del archivo de forma recursiva
//// ────────────────────────────────────────────────────────────────────────────
//
///* Recorre el archivo recursivamente e imprime cada registro. */


void mostrarClimaRecursivo(FILE *archivo){
    ClimaST clima;

    if(fread(&clima,sizeof(ClimaST), 1, archivo) !=1){
        return;
    }
    printf("------------------------------\n");
    printf("Fecha          :%s\n", clima.fecha);
    printf("Precipitacion  :%.2f mm\n", clima.precipitacion);
    printf("Temperatura MAX:%d grados\n", clima.temperaturaMAX);
    printf("Temperatura MIN:%d grados\n", clima.temperaturaMIN);
    printf("Presion Atm.   :%d Hpa\n", clima.presionAtmosferica);
    printf("Nube: Tipo = %s, Altura =%.1f m, Cobertura =%d%%\n",
           clima.nubes.tipo, clima.nubes.altura, clima.nubes.cobertura);
    printf("Viento: Direccion =%s, Intensidad =%d km/h\n",
           clima.viento.direccion, clima.viento.intensidad);

    //llamada recursiva para el siguiente registro

    mostrarClimaRecursivo(archivo);


}

//void mostrarRegistrosRecursivo(FILE *archivo) {
//    ClimaST c;
//
//    // Caso base: no hay mas registros
//    if (fread(&c, sizeof(ClimaST), 1, archivo) != 1) {
//        return;
//    }
//
//    printf("-------------------------------\n");
//    printf("Fecha          : %s\n",   c.fecha);
//    printf("Precipitacion  : %.2f mm\n", c.precipitacion);
//    printf("Temp. MAX      : %d grados\n", c.temperaturaMAX);
//    printf("Temp. MIN      : %d grados\n", c.temperaturaMIN);
//    printf("Presion Atm.   : %d hPa\n",   c.presionAtmosferica);
//    printf("Nube: tipo=%-12s  altura=%.1fm  cobertura=%d%%\n",
//           c.nubes.tipo, c.nubes.altura, c.nubes.cobertura);
//    printf("Viento: dir=%-6s  intensidad=%d km/h\n",
//           c.viento.direccion, c.viento.intensidad);
//
//    // Llamada recursiva para el siguiente registro
//    mostrarRegistrosRecursivo(archivo);
//}
//
//// ────────────────────────────────────────────────────────────────────────────
////  Ejercicio 3 – Pasar al arreglo dinámico registros con tempMAX >= 30
//// ────────────────────────────────────────────────────────────────────────────
//
///*
// * Lee el archivo y carga en *arreglo (dinámico) los registros con
// * temperaturaMAX >= 30. Devuelve la cantidad de elementos guardados.
// * El llamador es responsable de liberar la memoria.
// */
int arregloCalurosos(ClimaST **arreglo){

    FILE *archivo = fopen("clima.dat", "rb");

    *arreglo = NULL;
    int cant = 0;
    ClimaST clima;

    if(archivo == NULL){
        printf("\nError!! No se pudo abrir archivo\n");
        *arreglo = NULL;
        return 0;
    }

    while(fread(&clima, sizeof(ClimaST),1, archivo) ==1){
        if(clima.temperaturaMAX >= 30){
            //si encuentra agrandar el arreglo dinamico en 1
            *arreglo = (ClimaST*) realloc (*arreglo, (cant + 1) * sizeof(ClimaST));
            if(*arreglo == NULL){
                printf("Error de memoria\n");
                fclose(archivo);
                return cant;
            }
            (*arreglo)[cant]= clima;
            cant++;
        }

    }

    fclose(archivo);
    printf("\nSe encontraron %d dias con temperaturas >= 30\n", cant);
    return cant;

}







//int pasarCalurosos(ClimaST **arreglo) {
//    FILE *archivo = fopen("clima.dat", "rb");
//    if (archivo == NULL) {
//        printf("Error: no se pudo abrir el archivo.\n");
//        *arreglo = NULL;
//        return 0;
//    }
//
//    *arreglo    = NULL;
//    int cantidad = 0;
//    ClimaST c;
//
//    while (fread(&c, sizeof(ClimaST), 1, archivo) == 1) {
//        if (c.temperaturaMAX >= 30) {
//            // Agrandar el arreglo dinámico en 1
//            *arreglo = (ClimaST *) realloc(*arreglo,
//                                           (cantidad + 1) * sizeof(ClimaST));
//            if (*arreglo == NULL) {
//                printf("Error de memoria.\n");
//                fclose(archivo);
//                return cantidad;
//            }
//            (*arreglo)[cantidad] = c;
//            cantidad++;
//        }
//    }
//
//    fclose(archivo);
//    printf("Se encontraron %d dia(s) con temperatura maxima >= 30 grados.\n",
//           cantidad);
//    return cantidad;
//}
//
//// ────────────────────────────────────────────────────────────────────────────
////  Ejercicio 4 – Día con mayor intensidad de viento en el arreglo
//// ────────────────────────────────────────────────────────────────────────────
//
///*
// * Recibe el arreglo del ejercicio 3 y su tamaño.
// * Devuelve el índice del registro con mayor intensidad de viento
// * e imprime su información por pantalla.
// */
int diaMayorViento(ClimaST *arreglo, int cant){
    int mayor = 0;

    if(arreglo == NULL || cant == 0){
        printf("ERROR!! EL ARREGLO ESTA VACIO\n");
        return -1;
    }
    for(int i = 1; i < cant; i++){
        if(arreglo[i].viento.intensidad > arreglo[mayor].viento.intensidad){
            mayor = i;
        }
    }
    printf("\nEL REGISTRO CON MAYOR INTENSIDAD DE VIENTO ES: \n");
    printf("DIA: %s\n", arreglo[mayor].fecha);
    printf("DIRECCION: %s\n", arreglo[mayor].viento.direccion);
    printf("INTENSIDAD: %d\n", arreglo[mayor].viento.intensidad);

    return mayor;
}



//int diaMayorViento(ClimaST *arreglo, int cantidad) {
//    if (arreglo == NULL || cantidad == 0) {
//        printf("El arreglo esta vacio.\n");
//        return -1;
//    }
//
//    int indiceMayor = 0;
//    for (int i = 1; i < cantidad; i++) {
//        if (arreglo[i].viento.intensidad >
//            arreglo[indiceMayor].viento.intensidad) {
//            indiceMayor = i;
//        }
//    }
//
//    printf("=== Dia con mayor intensidad de viento ===\n");
//    printf("Fecha      : %s\n", arreglo[indiceMayor].fecha);
//    printf("Direccion  : %s\n", arreglo[indiceMayor].viento.direccion);
//    printf("Intensidad : %d km/h\n", arreglo[indiceMayor].viento.intensidad);
//
//    return indiceMayor;
//}
//
//// ────────────────────────────────────────────────────────────────────────────
////  Ejercicio 5 – Cargar y mostrar nombres de investigadores en una matriz
//// ────────────────────────────────────────────────────────────────────────────
//
///* Carga los nombres de los investigadores en una matriz de strings. */
//void cargarInvestigadores(char matriz[][50], int filas) {
//    for (int i = 0; i < filas; i++) {
//        printf("Nombre del investigador %d: ", i + 1);
//        scanf(" ");               // consumir espacios/newlines previos
//        fgets(matriz[i], 50, stdin);
//        // Eliminar el '\n' que deja fgets
//        int len = strlen(matriz[i]);
//        if (len > 0 && matriz[i][len - 1] == '\n') {
//            matriz[i][len - 1] = '\0';
//        }
//    }
//}
//
///* Muestra la matriz de investigadores por pantalla. */
//void mostrarInvestigadores(char matriz[][50], int filas) {
//    printf("\n=== Lista de investigadores ===\n");
//    for (int i = 0; i < filas; i++) {
//        printf("  %d. %s\n", i + 1, matriz[i]);
//    }
//}
//
///* Gestiona la carga y muestra de investigadores pidiendo la cantidad. */
//void gestionInvestigadores() {
//    int filas;
//    printf("Cuantos investigadores desea registrar? ");
//    scanf("%d", &filas);
//
//    if (filas <= 0) {
//        printf("Cantidad invalida.\n");
//        return;
//    }
//
//    // VLA (C99) — también podría usarse malloc
//    char matriz[filas][50];
//
//    cargarInvestigadores(matriz, filas);
//    mostrarInvestigadores(matriz, filas);
//}
//
//// ────────────────────────────────────────────────────────────────────────────
////  Ejercicio 6 – Main
//// ────────────────────────────────────────────────────────────────────────────
//

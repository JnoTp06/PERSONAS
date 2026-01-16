#include <stdio.h>
#include <string.h>

#define TOTAL 2

typedef struct {
    char nombreCompleto[50];
    int edadPersona;
} Registro;

int main() {
    Registro lista[TOTAL];

    for (int i = 0; i < TOTAL; i++) {
        printf("Persona %d - Nombre: ", i + 1);
        fgets(lista[i].nombreCompleto, sizeof(lista[i].nombreCompleto), stdin);
        lista[i].nombreCompleto[strcspn(lista[i].nombreCompleto, "\n")] = '\0';

        printf("Persona %d - Edad: ", i + 1);
        scanf("%d", &lista[i].edadPersona);
        while (getchar() != '\n'); // limpiar buffer
    }

    FILE *archivo = fopen("personas.txt", "w");
    if (!archivo) {
        printf("No se pudo crear el archivo\n");
        return 1;
    }

    for (int i = 0; i < TOTAL; i++) {
        fprintf(archivo, "%s;%d\n",
                lista[i].nombreCompleto,
                lista[i].edadPersona);
    }
    fclose(archivo);

    archivo = fopen("personas.txt", "r");
    if (!archivo) {
        printf("No se pudo leer el archivo\n");
        return 1;
    }

    char nombreArchivo[50];
    int edadArchivo;

    printf("\n--- Lectura del archivo ---\n");
    while (fscanf(archivo, "%49[^;];%d\n", nombreArchivo, &edadArchivo) == 2) {
        printf("Nombre: %s | Edad: %d\n", nombreArchivo, edadArchivo);
    }

    fclose(archivo);
    return 0;
}

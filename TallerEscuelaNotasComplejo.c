#include <stdio.h>

#define ESTUDIANTES 5
#define ASIGNATURAS 3

void mostrarMenu();
void ingresarAsignaturas(char Nombreasign[][30], char Nombredocent[][30]);
void ingresarDatos(float CalificacionesEstud[][ASIGNATURAS], char Nombreestud[][30], char Nombreasign[][30],
                   float totalestud[], float totalasig[], int aprobados[], int reprobados[]);
void mostrarPromediosEstudiantes(char Nombreestud[][30], float totalestud[]);
void mostrarPromediosAsignaturas(char Nombreasign[][30], char Nombredocent[][30], float totalasig[]);
void mostrarNotasEstudiantes(float CalificacionesEstud[][ASIGNATURAS], char Nombreestud[][30]);
void mostrarNotasAsignaturas(float CalificacionesEstud[][ASIGNATURAS], char Nombreasign[][30], char Nombredocent[][30]);
void mostrarAprobadosReprobados(char Nombreasign[][30], char Nombredocent[][30], int aprobados[], int reprobados[]);

int main() {

    float CalificacionesEstud[ESTUDIANTES][ASIGNATURAS];
    char Nombreestud[ESTUDIANTES][30];
    char Nombreasign[ASIGNATURAS][30];
    char Nombredocent[ASIGNATURAS][30];

    float totalestud[ESTUDIANTES] = {0};
    float totalasig[ASIGNATURAS] = {0};

    int aprobados[ASIGNATURAS] = {0};
    int reprobados[ASIGNATURAS] = {0};

    mostrarMenu();
    ingresarAsignaturas(Nombreasign, Nombredocent);

    ingresarDatos(CalificacionesEstud, Nombreestud, Nombreasign,
                  totalestud, totalasig, aprobados, reprobados);

    mostrarPromediosEstudiantes(Nombreestud, totalestud);
    mostrarPromediosAsignaturas(Nombreasign, Nombredocent, totalasig);
    mostrarNotasEstudiantes(CalificacionesEstud, Nombreestud);
    mostrarNotasAsignaturas(CalificacionesEstud, Nombreasign, Nombredocent);
    mostrarAprobadosReprobados(Nombreasign, Nombredocent, aprobados, reprobados);

    return 0;
}

void mostrarMenu() {
    printf("==============================\n");
    printf("--- MENU DE CALIFICACIONES ---");
    printf("\n==============================\n");
}

void ingresarAsignaturas(char Nombreasign[][30], char Nombredocent[][30]) {
    int j;

    printf("Ingrese los nombres de las asignaturas\n");

    for (j = 0; j < ASIGNATURAS; j++) {
        printf("Asignatura %d: ", j + 1);
        scanf("%s", Nombreasign[j]);

        printf("Que docente la imparte?\n");
        scanf("%s", Nombredocent[j]);
    }
}

void ingresarDatos(float CalificacionesEstud[][ASIGNATURAS], char Nombreestud[][30], char Nombreasign[][30],
                   float totalestud[], float totalasig[], int aprobados[], int reprobados[]) {

    int i, j;

    for (i = 0; i < ESTUDIANTES; i++) {

        printf("Ingrese el apellido del estudiante: ");
        scanf("%s", Nombreestud[i]);

        for (j = 0; j < ASIGNATURAS; j++) {

            printf("Ingrese la calificacion del estudiante %s en %s\n",
                   Nombreestud[i], Nombreasign[j]);

            scanf("%f", &CalificacionesEstud[i][j]);

            while (CalificacionesEstud[i][j] < 0 || CalificacionesEstud[i][j] > 10) {
                printf("La calificacion ingresada no es valida\n");
                printf("Ingrese de nuevo\n");
                scanf("%f", &CalificacionesEstud[i][j]);
            }

            totalestud[i] += CalificacionesEstud[i][j];
            totalasig[j] += CalificacionesEstud[i][j];

            if (CalificacionesEstud[i][j] >= 6) {
                aprobados[j]++;
            } else {
                reprobados[j]++;
            }
        }
    }
}

void mostrarPromediosEstudiantes(char Nombreestud[][30], float totalestud[]) {
    int i;

    printf("\n--- PROMEDIOS DE LOS ESTUDIANTES ---\n");

    for (i = 0; i < ESTUDIANTES; i++) {
        printf("Estudiante %s: %.2f\n", Nombreestud[i], totalestud[i] / 3);
    }
}

void mostrarPromediosAsignaturas(char Nombreasign[][30], char Nombredocent[][30], float totalasig[]) {
    int j;

    printf("\n--- PROMEDIOS DE LAS ASIGNATURAS ---\n");

    for (j = 0; j < ASIGNATURAS; j++) {
        printf("Asignatura %s del docente %s: %.2f\n",
               Nombreasign[j], Nombredocent[j], totalasig[j] / 5);
    }
}

void mostrarNotasEstudiantes(float CalificacionesEstud[][ASIGNATURAS], char Nombreestud[][30]) {
    int i, j;
    float alta, baja;

    printf("\n--- NOTAS POR ESTUDIANTE ---\n");

    for (i = 0; i < ESTUDIANTES; i++) {

        alta = CalificacionesEstud[i][0];
        baja = CalificacionesEstud[i][0];

        for (j = 0; j < ASIGNATURAS; j++) {

            if (CalificacionesEstud[i][j] > alta) {
                alta = CalificacionesEstud[i][j];
            }

            if (CalificacionesEstud[i][j] < baja) {
                baja = CalificacionesEstud[i][j];
            }
        }

        printf("Estudiante %s -> Alta: %.2f | Baja: %.2f\n",
               Nombreestud[i], alta, baja);
    }
}

void mostrarNotasAsignaturas(float CalificacionesEstud[][ASIGNATURAS], char Nombreasign[][30], char Nombredocent[][30]) {
    int i, j;
    float alta, baja;

    printf("\n--- NOTAS POR ASIGNATURA ---\n");

    for (j = 0; j < ASIGNATURAS; j++) {

        alta = CalificacionesEstud[0][j];
        baja = CalificacionesEstud[0][j];

        for (i = 0; i < ESTUDIANTES; i++) {

            if (CalificacionesEstud[i][j] > alta) {
                alta = CalificacionesEstud[i][j];
            }

            if (CalificacionesEstud[i][j] < baja) {
                baja = CalificacionesEstud[i][j];
            }
        }

        printf("Asignatura %s - Docente %s -> Alta: %.2f | Baja: %.2f\n",
               Nombreasign[j], Nombredocent[j], alta, baja);
    }
}

void mostrarAprobadosReprobados(char Nombreasign[][30], char Nombredocent[][30], int aprobados[], int reprobados[]) {
    int j;

    printf("\n--- APROBADOS Y REPROBADOS ---\n");

    for (j = 0; j < ASIGNATURAS; j++) {
        printf("Asignatura %s - Docente %s -> Aprobados: %d | Reprobados: %d\n",
               Nombreasign[j], Nombredocent[j], aprobados[j], reprobados[j]);
    }
}
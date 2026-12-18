#include <stdio.h>

struct fecha {
    int dia;
    int mes;
    int anio;
};

int main(void)
{
    struct fecha f;
    int diasmes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    char *nombres[7] = {"lunes", "martes", "miercoles", "jueves",
                        "viernes", "sabado", "domingo"};
    char *meses[12] = {"enero", "febrero", "marzo", "abril", "mayo", "junio",
                       "julio", "agosto", "septiembre", "octubre",
                       "noviembre", "diciembre"};
    int i, bisiesto, valido = 1;
    long total = 0;

    printf("Introduce la fecha (dia mes anio): ");
    if (scanf("%d %d %d", &f.dia, &f.mes, &f.anio) != 3) {
        printf("Entrada no valida\n");
        return 1;
    }

    // Validar la fecha
    if (f.anio < 1900 || f.mes < 1 || f.mes > 12) {
        valido = 0;
    } else {
        // Si el anio es bisiesto, febrero tiene 29 dias
        bisiesto = (f.anio % 4 == 0 && f.anio % 100 != 0) || f.anio % 400 == 0;
        if (bisiesto)
            diasmes[1] = 29;

        if (f.dia < 1 || f.dia > diasmes[f.mes - 1])
            valido = 0;
    }

    if (!valido) {
        printf("Fecha no valida\n");
        return 1;
    }

    // Dias de los anios completos desde 1900
    for (i = 1900; i < f.anio; i++) {
        if ((i % 4 == 0 && i % 100 != 0) || i % 400 == 0)
            total += 366;
        else
            total += 365;
    }

    // Dias de los meses completos del anio actual
    for (i = 0; i < f.mes - 1; i++)
        total += diasmes[i];

    // Dias del mes actual (el 1/1/1900 cuenta como 0)
    total += f.dia - 1;

    printf("%d de %s %d fue un %s\n", f.dia, meses[f.mes - 1], f.anio,
           nombres[total % 7]);

    return 0;
}

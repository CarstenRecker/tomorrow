#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_leap_year(int year) {
    return (year % 400 == 0) || ((year % 4 == 0) && (year % 100 != 0));
}

int days_in_month(int month, int year) {
    switch (month) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return is_leap_year(year) ? 29 : 28;
        default:
            return 0;
    }
}

int main(void) {
    FILE *f;
    char line[256];
    char rest[4096];
    char date[32];
    int day, month, year;
    int i;
    char sep = ';';  // Standard-Trenner

    // Datei öffnen zum Lesen
    f = fopen("date.csv", "r");
    if (!f) {
        fprintf(stderr, "Fehler: date.csv konnte nicht geoeffnet werden.\n");
        return 1;
    }

    // Erste Zeile lesen
    if (!fgets(line, sizeof(line), f)) {
        fprintf(stderr, "Fehler: date.csv ist leer.\n");
        fclose(f);
        return 1;
    }

    // UTF-8 BOM entfernen, falls vorhanden
    unsigned char *p = (unsigned char*)line;
    if (p[0] == 0xEF && p[1] == 0xBB && p[2] == 0xBF) {
        memmove(line, line + 3, strlen(line) - 2);
    }

    // Rest der Datei lesen
    rest[0] = '\0';
    size_t rest_pos = 0;
    while (fgets(line + 0, sizeof(line), f)) {
        size_t len = strlen(line);
        if (rest_pos + len < sizeof(rest) - 1) {
            memcpy(rest + rest_pos, line, len);
            rest_pos += len;
        } else {
            break;
        }
    }
    rest[rest_pos] = '\0';
    fclose(f);

    // Datum extrahieren (bis Trenner oder Zeilenende)
    i = 0;
    while (line[i] != '\0' && line[i] != ';' && line[i] != ',' &&
           line[i] != '\n' && line[i] != '\r' && i < (int)sizeof(date) - 1) {
        date[i] = line[i];
        i++;
    }
    date[i] = '\0';

    // Trenner übernehmen
    while (line[i] != '\0') {
        if (line[i] == ';' || line[i] == ',') {
            sep = line[i];
            break;
        }
        if (line[i] == '\n' || line[i] == '\r')
            break;
        i++;
    }

    // Datum aus dd.mm.yyyy parsen
    if (sscanf(date, "%d.%d.%d", &day, &month, &year) != 3) {
        fprintf(stderr, "Fehler: Datum in Zeile 1, Spalte 1 ist ungueltig: '%s'\n", date);
        return 1;
    }

    // Neuen Tag berechnen
    day++;
    int dim = days_in_month(month, year);
    if (dim == 0) {
        fprintf(stderr, "Fehler: Ungueltiger Monat im Datum: '%s'\n", date);
        return 1;
    }

    if (day > dim) {
        day = 1;
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }

    // Neue erste Zeile erzeugen
    char newLine[256];
    snprintf(newLine, sizeof(newLine),
             "%s%c%02d.%02d.%04d\r\n",
             date, sep, day, month, year);

    // Datei neu schreiben
    f = fopen("date.csv", "w");
    if (!f) {
        fprintf(stderr, "Fehler: date.csv konnte nicht zum Schreiben geoeffnet werden.\n");
        return 1;
    }

    fputs(newLine, f);
    fputs(rest, f);
    fclose(f);

    return 0;
}


#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define maxNazwa 30


struct obraz {

    char nazwa[maxNazwa];
    int szerokosc;
    int wysokosc;
    int szarosc;
    int** piksele;

};

struct bazaObrazow {
    struct obraz* obrazy;
    int liczbaObrazow;
    int maxRozmiar;
};


int pomKom(FILE* plik) {
    int liczba;

    while (1) {

        int wynik = fscanf(plik, "%d", &liczba);

        if (wynik == 1) {
            return liczba;
        }
        else if (wynik == 0) {
            int znak = fgetc(plik);

            if (znak == '#') {
                while ((znak = fgetc(plik)) != '\n' && znak != EOF);
            }
        }
        else {
            return -1;
        }

    }

}

void odczyt(FILE* plik, struct obraz* img) {

    char format[3];
    fscanf(plik, "%s", format);

   /* int Wy;
    int Sz;
    fscanf(plik, "%d %d", &Sz, &Wy);*/

    /*int Szar;
    fscanf(plik, "%d", &Szar);*/

    int Sz = pomKom(plik);
    int Wy = pomKom(plik);
    int Szar = pomKom(plik);

    img->wysokosc = Wy;
    img->szerokosc = Sz;
    img->szarosc = Szar;


    img->piksele = malloc(Wy * sizeof(int*));

    for (int i = 0; i < Wy; i++) {
        img->piksele[i] = malloc(Sz * sizeof(int));
    }

    for (int y = 0; y < Wy; y++) {
        for (int x = 0; x < Sz; x++) {
            img->piksele[y][x] = pomKom(plik);
        }
       
    }

    

}

void zapis(FILE* plik, struct obraz* img) {

    fprintf(plik, "P2\n");
    fprintf(plik, "%d %d\n", img->szerokosc, img->wysokosc);
    fprintf(plik, "%d\n", img->szarosc);

    for (int y = 0; y < img->wysokosc; y++) {
        for (int x = 0; x < img->szerokosc; x++) {
            fprintf(plik, "%d ", img->piksele[y][x]);
        }
        fprintf(plik, "\n");
    }

    

}

void zwolPam(struct obraz* img) {

    if (img->piksele != NULL) {
        for (int i = 0; i < img->wysokosc; i++) {
            free(img->piksele[i]);
        }

        free(img->piksele);
        img->piksele = NULL;
    }

}

void obrot(struct obraz* img) {
    
    int nowaSzerokosc = img->wysokosc;
    int nowaWysokosc = img->szerokosc;

    //nowa tablica dynamiczna na obrocony obraz
    int** nowePiksele = malloc(nowaWysokosc * sizeof(int*));


    for (int i = 0; i < nowaWysokosc; i++) {
            nowePiksele[i] = malloc(nowaSzerokosc * sizeof(int));
    }

    for (int y = 0; y < img->wysokosc; y++) {
        for (int x = 0; x < img->szerokosc; x++) {
            nowePiksele[x][img->wysokosc - 1 - y] = img->piksele[y][x];
        }

    }

    for (int i = 0; i < img->wysokosc; i++) {
        free(img->piksele[i]);
    }
    free(img->piksele);

    img->piksele = nowePiksele;
    img->szerokosc = nowaSzerokosc;
    img->wysokosc = nowaWysokosc;


}

void negatyw(struct obraz* img) {

    if (img->piksele == NULL) {
        printf("Brak wczytanego obrazu");
        return;
    }
    
    for (int y = 0; y < img->wysokosc; y++) {
        for (int x = 0; x < img->szerokosc; x++) {
            img->piksele[y][x] = img->szarosc - img->piksele[y][x];
        }
    }

}

void histogram(struct obraz* img) {
    if (img->piksele == NULL) {
        printf("brak wczytanego obrazu");
        return;
    }

    int rozmiarTab = img->szarosc + 1;
    int* Tab = (int*)calloc(rozmiarTab, sizeof(int));

    int min = img->szarosc;
    int max = 0;
    long long suma = 0;
    int liczbaPikseli = img->wysokosc * img->szerokosc;

    for (int y = 0; y < img->wysokosc; y++) {
        for (int x = 0; x < img->szerokosc; x++) {
            int wartosc = img->piksele[y][x];

            
            Tab[wartosc]++;

            
            suma += wartosc;
            if (wartosc < min) min = wartosc;
            if (wartosc > max) max = wartosc;
        }
    }
    double srednia = (double)suma / liczbaPikseli;

    printf("\nStatystyki obrazu\n");
    printf("Wartosc minimalna: %d\n", min);
    printf("Wartosc maksymalna: %d\n", max);
    printf("Srednia wartosc piksela: %.2f\n", srednia);

    FILE* plikCSV = fopen("histogram.csv", "w");
    if (plikCSV != NULL) {
        fprintf(plikCSV, "Wartosc;LiczbaWystapien\n"); 
        for (int i = 0; i < rozmiarTab; i++) {
           
            fprintf(plikCSV, "%d;%d\n", i, Tab[i]);
        }
        fclose(plikCSV);
        printf("\n\nZapisano dane histogramu do pliku 'histogram.csv'.\n");
    }
    else {
        printf("\n\nNie udalo sie utworzyc plik\n");
    }

  
    free(Tab);
}

void odbicie(struct obraz* img) {
    if (img->piksele == NULL) {
        printf("Brak wczytanego obrazu!\n");
        return;
    }

    int Sz = img->szerokosc;


    for (int y = 0; y < img->wysokosc; y++) {

        for (int x = 0; x < Sz / 2; x++) {


            int lustrzany_x = Sz - 1 - x;

            int temp = img->piksele[y][x];
            img->piksele[y][x] = img->piksele[y][lustrzany_x];
            img->piksele[y][lustrzany_x] = temp;
        }
    }
    printf("Wykonano odbicie lustrzane obrazu.\n");
}

void szumPieprzISol(struct obraz* img, int poziom) {
    if (img->piksele == NULL) {
        printf("Brak wczytanego obrazu!\n");
        return;
    }

    for (int y = 0; y < img->wysokosc; y++) {
        for (int x = 0; x < img->szerokosc; x++) {

            if (rand() % 100 < poziom) {
                
                if (rand() % 2 == 0) {
                    
                    img->piksele[y][x] = img->szarosc;
                }
                else {
                    
                    img->piksele[y][x] = 0;
                }
            }
        }
    }
    printf("Wprowadzono szum 'pieprz i sol' na poziomie %d%%.\n", poziom);
}


void startBazy(struct bazaObrazow* baza) {
    baza->obrazy = NULL;
    baza->liczbaObrazow = 0;
}

void koniecBazy(struct bazaObrazow* baza) {
    if (baza->obrazy != NULL) {
        for (int i = 0; i < baza->liczbaObrazow; i++) {
            zwolPam(&(baza->obrazy[i]));
        }

        free(baza->obrazy);
        baza->obrazy = NULL;
        baza->liczbaObrazow = 0;
    }
}

void dodajObraz(struct bazaObrazow* baza, struct obraz nowyObraz) {

    struct obraz* tablicaObrazow = (struct obraz*)realloc(
        baza->obrazy, 
        (baza->liczbaObrazow + 1) * sizeof(struct obraz)
    );

    if (tablicaObrazow == NULL) {
        printf("Blad alokacji pamieci dla tablicy obrazow");
        return;
    }

    baza->obrazy = tablicaObrazow;
    baza->obrazy[baza->liczbaObrazow] = nowyObraz;
    baza->liczbaObrazow++;

    printf("\nObraz '%s' dodany do bazy\n", nowyObraz.nazwa);
    printf("Aktualna liczba obrazow w bazie: %d", baza->liczbaObrazow);

}

void usunObraz(struct bazaObrazow* baza, int indeks) {

    if (indeks < 0 || indeks >= baza->liczbaObrazow) {
        printf("Bledny indeks obrazu");
        return;
    }

    // zwolnienie pamięci usuwanego obrazu
    printf("Usuwanie: '%s'", baza->obrazy[indeks].nazwa);
    zwolPam(&baza->obrazy[indeks]);

    // przesunięcie pozostałych obrazów żeby nie było luki po usuniętym obrazie
    for (int i = indeks; i < baza->liczbaObrazow - 1; i++) {
        baza->obrazy[i] = baza->obrazy[i + 1];
    }

    baza->liczbaObrazow--;

    // realokacja, trzeba zmienić rozmiar tablicy po usunięciu jednego obrazu

    if (baza->liczbaObrazow == 0) { // jeśli w tablicy nie ma obrazów to można ją całą zwolnić od strzała
        free(baza->obrazy);
        baza->obrazy = NULL;
    }
    else {
        struct obraz* tablicaObrazow = (struct obraz*)realloc(
            baza->obrazy,
            baza->liczbaObrazow * sizeof(struct obraz)
        );
    }


    printf("Obraz zostal usuniety");
    printf("Aktualna liczba obrazów: %d", baza->liczbaObrazow);
}


int wybierzObraz(struct bazaObrazow* baza){
    if (baza->liczbaObrazow == 0) {
        printf("Baza jest pusta");
        return -1;
    }

    printf("\n--- Wybierz obraz do przetworzenia ---\n");
    for (int i = 0; i < baza->liczbaObrazow; i++) {
        printf("[%d] %s\n", i, baza->obrazy[i].nazwa);
    }

    int indeks;
    printf("Wybierz obraz[0-%d]: \n", baza->liczbaObrazow - 1);

    if (scanf("%d", &indeks) != 1 || indeks < 0 || indeks >= baza->liczbaObrazow) {
        printf("Niepoprawny indeks.\n");
        
        while (getchar() != '\n' && getchar() != EOF);
        return -1;
    }
    while (getchar() != '\n' && getchar() != EOF);

    

    return indeks;
   

}

























int main() {

    
    struct bazaObrazow baza;
    startBazy(&baza);

    srand(time(NULL));

    char nazwaPliku[100];
    int opcja;
    


    do {
        printf(" \n\nMenu\n\n");
        printf("1. Wczytywanie obrazu z pliku\n");
        printf("2. Zapisywanie obrazu do pliku\n");
        printf("3. Obrot obrazu\n");
        printf("4. Negatyw obrazu\n");
        printf("5. Histogram obrazu\n");
        printf("6. Odbicie\n");
        printf("7. Zaszumienie Sol-Pieprz\n");
        printf("8. Usuwanie obrazu\n");
        printf("0. Wyjscie\n\n");
        printf("--> ");
        scanf("%d", &opcja);

        while (getchar() != '\n' && getchar() != EOF); // DODANO


        switch (opcja) {

        case 1:{

            struct obraz nowyObraz;

            nowyObraz.piksele = NULL;

            printf("Podaj nazwe pliku do odczytu (wraz z rozszerzeniem): ");
            scanf("%s", nazwaPliku);
            strcpy(nowyObraz.nazwa, nazwaPliku);


            FILE* plikWejsciowy = fopen(nowyObraz.nazwa, "r");

            if (plikWejsciowy != NULL) {

                odczyt(plikWejsciowy, &nowyObraz);
                fclose(plikWejsciowy);
                dodajObraz(&baza, nowyObraz);

              

            }
            else {
                printf("Blad podczas otwierania pliku do odczytu");
                zwolPam(&nowyObraz);
            }
        }
        break;


        case 2: 
            if (baza.liczbaObrazow == 0) {
                printf("Blad: Brak obrazow w bazie.\n");
            }
            else {
                int indeks = wybierzObraz(&baza);
                if (indeks != -1) {

                    struct obraz* akt_img = &(baza.obrazy[indeks]);

                    printf("Podaj nazwe pliku do zapisu: ");
                    scanf("%s", nazwaPliku);
                    while (getchar() != '\n' && getchar() != EOF);

                    FILE* plikWyjsciowy = fopen(nazwaPliku, "w");

                    if (plikWyjsciowy != NULL) {

                        zapis(plikWyjsciowy, akt_img);
                        fclose(plikWyjsciowy);

                        printf("Zapisano obraz %s do pliku %s\n", akt_img->nazwa, nazwaPliku);
                    }
                    else {
                        printf("Blad podczas tworzenia pliku do zapisu");
                    }
                }
            }
        
        break;

        case 3: 
            if (baza.liczbaObrazow == 0) {
                printf("Blad: Brak obrazow w bazie.\n");
            }
            else {
                int indeks = wybierzObraz(&baza);
                if (indeks != -1) {

                    struct obraz* akt_img = &(baza.obrazy[indeks]);
                    int opcjaObrot;
                    printf("   |\n");
                    printf("   |-->");
                    printf(" Wybierz kat obrotu\n\n");
                    printf("        1. 90 stopni\n");
                    printf("        2. 180 stopni\n");
                    printf("        3. 270 stopni\n\n");
                    printf("--> ");
                    scanf("%d", &opcjaObrot);
                    while (getchar() != '\n' && getchar() != EOF);

                    switch (opcjaObrot) {
                    case 1:
                        obrot(akt_img);
                        break;

                    case 2:
                        obrot(akt_img);
                        obrot(akt_img);
                        break;

                    case 3:
                        obrot(akt_img);
                        obrot(akt_img);
                        obrot(akt_img);
                        break;

                    default:
                        printf("Niepoprawna opcja");
                        break;
                    }
                }
            }
        
        break;

        case 4: 
            if (baza.liczbaObrazow == 0) {
                printf("Blad: Brak obrazow w bazie.\n");
            }
            else {
                int indeks = wybierzObraz(&baza);
                if (indeks != -1) {

                    struct obraz* akt_img = &(baza.obrazy[indeks]);

                    negatyw(akt_img);
                }
                
            }
        
         break;
        case 5: 
            if (baza.liczbaObrazow == 0) {
                printf("Blad: Brak obrazow w bazie.\n");
            }
            else {
                int indeks = wybierzObraz(&baza);
                if (indeks != -1) {

                    struct obraz* akt_img = &(baza.obrazy[indeks]);

                    histogram(akt_img);
                }
            }
        
            break;

        case 6:
            if (baza.liczbaObrazow == 0) {
                printf("Blad: Brak obrazow w bazie.\n");
            }
            else {
                int indeks = wybierzObraz(&baza);
                if (indeks != -1) {

                    struct obraz* akt_img = &(baza.obrazy[indeks]);

                    odbicie(akt_img);
                }
            }
            break;

        case 7:
            if (baza.liczbaObrazow == 0) {
                printf("Blad: Brak obrazow w bazie.\n");
            }
            else {
                int indeks = wybierzObraz(&baza);
                if (indeks != -1) {

                    struct obraz* akt_img = &(baza.obrazy[indeks]);

                    int poziomSzumu;
                    printf("Podaj poziom zaszumienia w %: ");
                    scanf("%d", &poziomSzumu);
                    while (getchar() != '\n' && getchar() != EOF);

                    if (poziomSzumu >= 0 && poziomSzumu <= 100) {
                        szumPieprzISol(akt_img, poziomSzumu);
                    }
                    else {
                        printf("zly poziom szumu");
                    }
                }
            }
        
            break;


        case 8: {
            if (baza.liczbaObrazow == 0) {
                printf("Baza jest juz pusta");
            }
            else {

                int indeks = wybierzObraz(&baza);
                if (indeks != -1) {
                    usunObraz(&baza, indeks);
                }

            }
        }
              break;







        case 0:
            printf("Zakonczono program.\n");
            koniecBazy(&baza); 
        break;






        default:
            printf("Nie ma takiej opcji");
        break;

                

        }
           
    } 
    while (opcja != 0);

    return 0;
}

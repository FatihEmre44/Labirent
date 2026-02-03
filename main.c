#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define MIN_GENISLIK 30
#define MAX_GENISLIK 70
#define MIN_YUKSEKLIK 5
#define MAX_YUKSEKLIK 15

#define TUS_YUKARI 72
#define TUS_ASAGI 80
#define TUS_SOL 75
#define TUS_SAG 77
#define TUS_W 119
#define TUS_A 97
#define TUS_S 115
#define TUS_D 100
#define TUS_ESC 27

int genislik = 40;
int yukseklik = 20;
int alan[25][80];
int oyuncuX = 1;
int oyuncuY = 1;
int suankiMod = 1;
int programCalisiyor = 1;
int algoritmaSecimi = 0;

typedef struct
{
    int x, y;
    int pX, pY;
} Nokta;

void git(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void imlecGizle()
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(h, &info);
}

void renkDegistir(int renkKodu)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), renkKodu);
}

void ekraniTemizle()
{
    system("cls");
}

void boyutSor()
{
    char input[20];
    int g = 0, y = 0;
    int i, j;

    while (1)
    {
        ekraniTemizle();
        printf("Labirent Genisligi (%d-%d): ", MIN_GENISLIK, MAX_GENISLIK);
        fgets(input, sizeof(input), stdin);
        g = atoi(input);
        if (g >= MIN_GENISLIK && g <= MAX_GENISLIK)
        {
            genislik = g;
            break;
        }
        printf("Hata: Deger aralik disinda.\n");
        Sleep(1000);
    }

    while (1)
    {
        ekraniTemizle();
        printf("Labirent Yuksekligi (%d-%d): ", MIN_YUKSEKLIK, MAX_YUKSEKLIK);
        fgets(input, sizeof(input), stdin);
        y = atoi(input);
        if (y >= MIN_YUKSEKLIK && y <= MAX_YUKSEKLIK)
        {
            yukseklik = y;
            break;
        }
        printf("Hata: Deger aralik disinda.\n");
        Sleep(1000);
    }

    for (j = 0; j < 25; j++)
        for (i = 0; i < 80; i++)
            alan[j][i] = 0;
    oyuncuX = 1;
    oyuncuY = 1;
}

void cerceveCiz()
{
    int i, j;
    renkDegistir(3);
    git(0, yukseklik + 2);
    printf("[F1] Yol   [F2] Sil   [F3] BASLA   [F4] Duvar\n");
    printf("[F5] Kaydet [F6] Yukle [F7] Temizle [F8] COZUM (BFS/DFS)\n");
    printf("[ESC] Cikis | [W-A-S-D] Hareket");

    renkDegistir(7);
    for (j = 0; j <= yukseklik + 1; j++)
    {
        for (i = 0; i <= genislik + 1; i++)
        {
            if (j == 0 || j == yukseklik + 1 || i == 0 || i == genislik + 1)
            {
                git(i, j);
                if (j == 0 || j == yukseklik + 1)
                    printf("-");
                else
                    printf("|");
            }
        }
    }
    git(0, 0);
    printf("+");
    git(genislik + 1, 0);
    printf("+");
    git(0, yukseklik + 1);
    printf("+");
    git(genislik + 1, yukseklik + 1);
    printf("+");
}

void haritayiGuncelle()
{
    int i, j;
    for (j = 1; j <= yukseklik; j++)
    {
        for (i = 1; i <= genislik; i++)
        {
            git(i, j);
            if (alan[j][i] == 1)
            {
                renkDegistir(8);
                printf("X");
            }
            else if (alan[j][i] == 2)
            {
                renkDegistir(6);
                printf(".");
            }
            else if (alan[j][i] == 3)
            {
                renkDegistir(10);
                printf("+");
            }
            else
                printf(" ");
        }
    }
    git(genislik, yukseklik);
    renkDegistir(13);
    printf("C");
}

void noktaGuncelle(int x, int y)
{
    git(x, y);
    if (alan[y][x] == 1)
    {
        renkDegistir(8);
        printf("X");
    }
    else if (alan[y][x] == 2)
    {
        renkDegistir(6);
        printf(".");
    }
    else if (alan[y][x] == 3)
    {
        renkDegistir(10);
        printf("+");
    }
    else
        printf(" ");

    if (x == genislik && y == yukseklik && alan[y][x] != 1)
    {
        renkDegistir(13);
        git(x, y);
        printf("C");
    }
}

void oyuncuyuCiz()
{
    git(oyuncuX, oyuncuY);
    if (suankiMod == 3)
    {
        renkDegistir(11);
        printf("O");
    }
    else
    {
        renkDegistir(12);
        printf("+");
    }
}

void metinGirisiAl(char *depo)
{
    int i = 0;
    char c;
    while (1)
    {
        c = _getch();
        if (c == 13)
        {
            depo[i] = '\0';
            break;
        }
        else if (c == 8)
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if (i < 20 && c >= 32)
        {
            depo[i++] = c;
            printf("%c", c);
        }
    }
}

void haritaKaydet()
{
    char dosyaAdi[30];
    FILE *dosya;
    int i, j;
    git(0, yukseklik + 5);
    renkDegistir(15);
    printf("Kaydet Ismi:                ");
    git(13, yukseklik + 5);
    metinGirisiAl(dosyaAdi);
    dosya = fopen(dosyaAdi, "w");
    if (dosya)
    {
        fprintf(dosya, "%d %d\n", genislik, yukseklik);
        for (j = 1; j <= yukseklik; j++)
        {
            for (i = 1; i <= genislik; i++)
                fprintf(dosya, "%d ", alan[j][i]);
            fprintf(dosya, "\n");
        }
        fclose(dosya);
        git(0, yukseklik + 5);
        printf("Basariyla Kaydedildi!        ");
    }
    Sleep(800);
    git(0, yukseklik + 5);
    printf("                           ");
}

void haritaYukle()
{
    char dosyaAdi[30];
    FILE *dosya;
    int tempG, tempY, i, j;
    git(0, yukseklik + 5);
    renkDegistir(15);
    printf("Yukle Ismi:                 ");
    git(12, yukseklik + 5);
    metinGirisiAl(dosyaAdi);
    dosya = fopen(dosyaAdi, "r");
    if (dosya)
    {
        fscanf(dosya, "%d %d", &tempG, &tempY);
        if (tempG >= MIN_GENISLIK && tempG <= MAX_GENISLIK && tempY >= MIN_YUKSEKLIK && tempY <= MAX_YUKSEKLIK)
        {
            genislik = tempG;
            yukseklik = tempY;
            for (j = 0; j < 25; j++)
                for (i = 0; i < 80; i++)
                    alan[j][i] = 0;
            for (j = 1; j <= yukseklik; j++)
                for (i = 1; i <= genislik; i++)
                    fscanf(dosya, "%d", &alan[j][i]);
            fclose(dosya);
            ekraniTemizle();
            cerceveCiz();
            haritayiGuncelle();
        }
        else
        {
            fclose(dosya);
            git(0, yukseklik + 5);
            printf("Hata: Dosya boyutlari uygunsuz!");
            Sleep(1000);
        }
    }
    git(0, yukseklik + 5);
    printf("                           ");
}

void algoritmaCalistir(int tip)
{
    Nokta liste[2000];
    Nokta ebeveyn[MAX_YUKSEKLIK + 2][MAX_GENISLIK + 2];
    int bas = 0, son = 0;
    int tepe = 0;
    int ziyaret[MAX_YUKSEKLIK + 2][MAX_GENISLIK + 2] = {0};
    int dx[] = {0, 0, 1, -1};
    int dy[] = {1, -1, 0, 0};
    int i, j, nx, ny, bulundu = 0;
    Nokta aktif, baslangic = {1, 1, -1, -1};

    for (j = 1; j <= yukseklik; j++)
        for (i = 1; i <= genislik; i++)
            if (alan[j][i] == 3)
                alan[j][i] = 0;
    haritayiGuncelle();

    if (tip == 0)
    {
        liste[son++] = baslangic;
    }
    else
    {
        liste[tepe++] = baslangic;
    }
    ziyaret[1][1] = 1;

    char *algoAdi = (tip == 0) ? "BFS (Genislik)" : "DFS (Derinlik)";
    git(0, yukseklik + 5);
    renkDegistir(14);
    printf("Hesaplaniyor: %s...", algoAdi);

    while ((tip == 0 && bas < son) || (tip == 1 && tepe > 0))
    {
        if (tip == 0)
            aktif = liste[bas++];
        else
            aktif = liste[--tepe];

        if (aktif.x == genislik && aktif.y == yukseklik)
        {
            bulundu = 1;
            ebeveyn[aktif.y][aktif.x].pX = aktif.pX;
            ebeveyn[aktif.y][aktif.x].pY = aktif.pY;
            break;
        }

        if (!(aktif.x == 1 && aktif.y == 1))
        {
            git(aktif.x, aktif.y);
            renkDegistir(9);
            printf(".");
            Sleep(10);
        }

        for (i = 0; i < 4; i++)
        {
            nx = aktif.x + dx[i];
            ny = aktif.y + dy[i];

            if (nx >= 1 && nx <= genislik && ny >= 1 && ny <= yukseklik)
            {
                if (!ziyaret[ny][nx] && alan[ny][nx] != 1)
                {
                    ziyaret[ny][nx] = 1;

                    ebeveyn[ny][nx].pX = aktif.x;
                    ebeveyn[ny][nx].pY = aktif.y;

                    if (tip == 0)
                    {
                        liste[son].x = nx;
                        liste[son].y = ny;
                        liste[son].pX = aktif.x;
                        liste[son].pY = aktif.y;
                        son++;
                    }
                    else
                    {
                        liste[tepe].x = nx;
                        liste[tepe].y = ny;
                        liste[tepe].pX = aktif.x;
                        liste[tepe].pY = aktif.y;
                        tepe++;
                    }
                }
            }
        }
    }

    if (bulundu)
    {
        int cx = genislik, cy = yukseklik;
        int px, py;
        while (1)
        {
            if (cx == 1 && cy == 1)
                break;
            alan[cy][cx] = 3;
            px = ebeveyn[cy][cx].pX;
            py = ebeveyn[cy][cx].pY;
            cx = px;
            cy = py;
        }
        git(0, yukseklik + 5);
        renkDegistir(10);
        printf("COZUM BULUNDU! (%s)      ", algoAdi);
    }
    else
    {
        git(0, yukseklik + 5);
        renkDegistir(12);
        printf("COZUM YOK! (%s)            ", algoAdi);
    }

    Sleep(2000);
    haritayiGuncelle();
    git(0, yukseklik + 5);
    printf("                           ");
}

void rastgeleOlustur()
{
    int i, j;
    for (j = 1; j <= yukseklik; j++)
        for (i = 1; i <= genislik; i++)
            alan[j][i] = (rand() % 4 == 0) ? 1 : 0;

    alan[1][1] = 0;
    alan[1][2] = 0;
    alan[2][1] = 0;
    alan[yukseklik][genislik] = 0;
    alan[yukseklik][genislik - 1] = 0;
    alan[yukseklik - 1][genislik] = 0;

    haritayiGuncelle();
}

void tuslariDinle()
{
    int tus;
    int ex, ey, yx, yy;
    int k;

    if (_kbhit())
    {
        tus = _getch();
        ex = oyuncuX;
        ey = oyuncuY;
        yx = oyuncuX;
        yy = oyuncuY;

        if (tus == 0 || tus == 224)
        {
            tus = _getch();
            if (tus == TUS_YUKARI)
                yy--;
            else if (tus == TUS_ASAGI)
                yy++;
            else if (tus == TUS_SOL)
                yx--;
            else if (tus == TUS_SAG)
                yx++;

            if (tus == 59)
                suankiMod = 1;
            else if (tus == 60)
                suankiMod = 2;
            else if (tus == 61)
            {
                suankiMod = 3;
                oyuncuX = 1;
                oyuncuY = 1;
                yx = 1;
                yy = 1;
            }
            else if (tus == 62)
                suankiMod = 4;
            else if (tus == 63)
                haritaKaydet();
            else if (tus == 64)
                haritaYukle();
            else if (tus == 65)
            {
                int j, i;
                for (j = 1; j <= yukseklik; j++)
                    for (i = 1; i <= genislik; i++)
                        alan[j][i] = 0;
                haritayiGuncelle();
            }

            else if (tus == 66)
            {
                algoritmaCalistir(algoritmaSecimi);
                algoritmaSecimi = !algoritmaSecimi;
            }

            else if (tus == 67)
                rastgeleOlustur();
        }
        else
        {
            if (tus == TUS_W || tus == 'W')
                yy--;
            else if (tus == TUS_S || tus == 'S')
                yy++;
            else if (tus == TUS_A || tus == 'A')
                yx--;
            else if (tus == TUS_D || tus == 'D')
                yx++;
            else if (tus == TUS_ESC)
                programCalisiyor = 0;
        }

        if (yx >= 1 && yx <= genislik && yy >= 1 && yy <= yukseklik)
        {
            if (suankiMod == 3)
            {
                if (alan[yy][yx] != 1)
                {
                    oyuncuX = yx;
                    oyuncuY = yy;
                }
            }
            else
            {
                oyuncuX = yx;
                oyuncuY = yy;
            }
        }

        if (suankiMod == 1)
            alan[oyuncuY][oyuncuX] = 2;
        if (suankiMod == 2)
            alan[oyuncuY][oyuncuX] = 0;
        if (suankiMod == 4)
            alan[oyuncuY][oyuncuX] = 1;

        if (ex != oyuncuX || ey != oyuncuY || suankiMod != 3)
        {
            noktaGuncelle(ex, ey);
        }

        if (suankiMod == 3 && oyuncuX == genislik && oyuncuY == yukseklik)
        {
            renkDegistir(207);
            for (k = -1; k <= 1; k++)
            {
                git(genislik / 2 - 8, yukseklik / 2 + k);
                printf("                 ");
            }
            git(genislik / 2 - 7, yukseklik / 2);
            printf(" TEBRIKLER! ");
            git(genislik / 2 - 7, yukseklik / 2 + 1);
            printf(" KAZANDINIZ! ");
            Sleep(3000);
            haritayiGuncelle();
            oyuncuX = 1;
            oyuncuY = 1;
        }
    }
}

int main()
{
    imlecGizle();
    system("title Labirent Oyunu V5.0");

    ekraniTemizle();
    renkDegistir(11);
    git(10, 8);
    printf("==========================");
    git(10, 9);
    printf("|    LABIRENT OYUNU      |");
    git(10, 11);
    printf("==========================");
    git(10, 13);
    printf("Baslamak icin ENTER basin...");
    getchar();

    boyutSor();

    cerceveCiz();
    haritayiGuncelle();
    oyuncuyuCiz();

    while (programCalisiyor)
    {
        tuslariDinle();
        oyuncuyuCiz();

        git(0, yukseklik + 4);
        renkDegistir(7);
        if (suankiMod == 1)
            printf("| Mod: Yol Ciz |");
        else if (suankiMod == 2)
            printf("| Mod: Silgi   |");
        else if (suankiMod == 3)
            printf("| Mod: OYNA    |");
        else
            printf("| Mod: Duvar   |");

        printf(" Algoritma: %s ", (algoritmaSecimi == 0) ? "BFS" : "DFS");

        Sleep(30);
    }

    ekraniTemizle();
    return 0;
}

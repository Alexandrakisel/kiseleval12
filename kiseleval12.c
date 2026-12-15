#include <stdio.h>
#include <stddef.h>
#include <locale.h>

void z1();
void z2();
void z3();
void z4();
void z5();
void dz();
void print_bytes(const char *name, const void *p, unsigned n);

int main()
{
    int k = 0;
    setlocale(LC_CTYPE, "Rus");
    while (k != 7)
    {
        printf("1 - Задание 1 (размер указателей на char, int, double)\n");
        printf("2 - Задание 2 (два указателя на одну переменную)\n");
        printf("3 - Задание 3 (инкремент/декремент указателей разных типов)\n");
        printf("4 - Задание 4 (перемещение по массиву через указатель)\n");
        printf("5 - Задание 5 (побайтовый вывод, little-endian)\n");
        printf("6 - Домашнее задание (размеры типов без sizeof)\n");
        printf("7 - Выход\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &k) != 1)
            break;

        switch (k)
        {
            case 1: z1(); break;
            case 2: z2(); break;
            case 3: z3(); break;
            case 4: z4(); break;
            case 5: z5(); break;
            case 6: dz(); break;
            case 7: printf("Выход\n"); break;
            default: printf("Нет такого пункта\n");
        }
    }
    return 0;
}
void z1()
{
    char   *pc, c='c';
    int    *pi, i=5;
    double *pd, d=2.12;


    printf("\n--- Задание 1 ---\n");
    printf("Указатель на char  : %lu байт\n", sizeof(pc));
    printf("Указатель на int   : %lu байт\n", sizeof(pi));
    printf("Указатель на double: %lu байт\n", sizeof(pd));
    printf("Размер адреса не зависит от типа данных,\n");
    printf("он одинаков для всех указателей и зависит только от системы\n");
}


void z2()
{
    float PI = 3.14159f, *p1, *p2;

    p1 = p2 = &PI;

    printf("\n--- Задание 2 ---\n");
    printf("По адресу p1=%p хранится *p1=%g\n", p1, *p1);
    printf("По адресу p2=%p хранится *p2=%g\n", p2, *p2);
    printf("Тот же адрес в шестнадцатеричном коде:\n");
    printf("p1 = %#x, p2 = %#x\n", sizeof(p1), sizeof(p2));
}


void z3()
{
    int *pa, x = 5;
    pa = &x;
    double *pd, d = 1.5;
    pd = &d;
    char *pc, c = 'A';
    pc = &c;
    long double *pld, ld = 1.5L;
    pld = &ld;
    unsigned short *pus, us = 7;
    pus= &us;
    _Bool *pb, b = 1;
    pb = &b;

    printf("\n--- Задание 3 ---\n");

    printf("int (x = %d):\n", x);
    printf("  pa = %p, *pa = %d\n", pa, *pa);
    pa++;
    printf("  после pa++ : pa = %p, смещение %d байт\n", pa, pa - &x);
    pa--;
    printf("  после pa-- : pa = %p\n", pa);

    printf("double:\n");
    printf("  pd = %p\n", pd);
    pd++;
    printf("  после pd++ : смещение %d байт\n", pd - &d);
    pd--;

    printf("char:\n");
    printf("  pc = %p\n", pc);
    pc++;
    printf("  после pc++ : смещение %d байт\n", pc - &c);
    pc--;

    printf("long double:\n");
    printf("  pld = %p\n", pld);
    pld++;
    printf("  после pld++ : смещение %d байт\n", pld - &ld);
    pld--;

    printf("unsigned short:\n");
    printf("  pus = %p\n", pus);
    pus++;
    printf("  после pus++ : смещение %d байт\n",
          pus - &us);
    pus--;

    printf("_Bool:\n");
    printf("  pb = %p\n", pb);
    pb++;
    printf("  после pb++ : смещение %d байт\n", pb - &b);
    pb--;

    printf("Смещение указателя при ++/-- равно размеру типа,\n");
    printf("на который он ссылается, а не всегда 1 байт\n");
}

void z4()
{
    float array[10] = {1.1f, 2.2f, 3.3f, 4.4f, 5.5f, 6.6f, 7.7f, 8.8f, 9.9f, 10.1f};
    float *ptr_a;
    int i;

    printf("\n--- Задание 4 ---\n");

    printf("4.1 Имя массива - это его адрес:\n");
    printf("  array     = %p\n", array);
    printf("  &array[0] = %p\n", &array[0]);
    printf("  &array    = %p\n", &array);

    printf("4.2 Операции с указателем:\n");
    ptr_a = array;
    printf("  ptr_a        = %p, *ptr_a = %g\n", ptr_a, *ptr_a);
    ptr_a++;
    printf("  ptr_a++      = %p, *ptr_a = %g\n", ptr_a, *ptr_a);
    printf("  ptr_a + 4    = %p, *(ptr_a + 4) = %g (сам указатель не сдвинулся)\n", (ptr_a + 4), *(ptr_a + 4));
    printf("  ptr_a - 2    = %p, *(ptr_a - 2) = %g\n", (ptr_a - 2), *(ptr_a - 2));

    printf("4.3 Проход по массиву с шагом 2:\n");
    ptr_a = array;
    for (i = 0; i < 10; i += 2, ptr_a += 2)
        printf("  [%d] адрес %p значение %g\n", i, ptr_a, *ptr_a);

    printf("4.4 Обратный проход от конца массива:\n");
    ptr_a = array + 9;
    for (i = 9; i >= 0; i--, ptr_a--)
        printf("  [%d] адрес %p значение %g\n", i, ptr_a, *ptr_a);
}

/* Побайтовый вывод переменной любого типа (задание 5, п.2) */
void print_bytes(const char *name, const void *p, unsigned n)
{
    const unsigned char *b = (const unsigned char *)p;
    unsigned i;

    printf("%-8s (%u байт): ", name, n);
    for (i = 0; i < n; i++)
        printf("%02X ", b[i]);
    printf("\n");
}

void z5()
{
//        1. Вывод о порядке байтов
// В памяти целого числа x = 0x12345678 байт 78 (младший значащий разряд) лежит по наименьшему адресу,
//  а 12 (старший) — по наибольшему. Значит, в текущей системе порядок байтов little-endian (прямое размещение, «от младшего»).
//  Проверить легко: если напечатать байты в порядке возрастания адресов и получить 78 56 34 12 — младший байт первый; если бы вышло 12 34 56 78 — это была бы big-endian система.

// 2. Программа побайтового вывода переменной любого типа
// void print_bytes(const char *name, const void *p, unsigned n) смотрим выше

//3. Сравниваем код
    int    iv = 12345;
    float  fv = 12345.0f;
    double dv = 12345.0;

    printf("\n--- Задание 5 ---\n");
    print_bytes("int",    &iv, sizeof(iv));
    print_bytes("float",  &fv, sizeof(fv));
    print_bytes("double", &dv, sizeof(dv));
    printf("Вывод: по младшему адресу хранится младший значащий байт (LSB),\n");
    printf("значит порядок байтов в системе - little-endian (прямое размещение)\n");
}

/* Размер типа через разность указателей - без sizeof и limits.h */
#define TYPE_SIZE(var) ((&(var) + 1) - &(var))

/* ---------- Домашнее задание. Размеры основных типов ---------- */
void dz()
{
    char            c   = 0;
    short int       si  = 0;
    unsigned short  usi = 0;
    int             i   = 0;
    unsigned char   uc  = 0;
    wchar_t         w   = 0;
    long long int   lli = 0;
    size_t          st  = 0;
    float           f   = 0.0f;
    double          d   = 0.0;
    signed int      ssi = 0;
    long double     ld  = 0.0L;

    printf("\n--- Домашнее задание (без sizeof и limits.h) ---\n");
    printf("1)  char                 : %lu байт\n", TYPE_SIZE(c));
    printf("2)  short int            : %lu байт\n", TYPE_SIZE(si));
    printf("3)  unsigned short int   : %lu байт\n", TYPE_SIZE(usi));
    printf("4)  int                  : %lu байт\n", TYPE_SIZE(i));
    printf("5)  unsigned char        : %lu байт\n", TYPE_SIZE(uc));
    printf("6)  wchar_t              : %lu байт\n", TYPE_SIZE(w));
    printf("7)  long long int        : %lu байт\n", TYPE_SIZE(lli));
    printf("8)  size_t               : %lu байт\n", TYPE_SIZE(st));
    printf("9)  float                : %lu байт\n", TYPE_SIZE(f));
    printf("10) double               : %lu байт\n", TYPE_SIZE(d));
    printf("11) signed int           : %lu байт\n", TYPE_SIZE(ssi));
    printf("12) long double          : %lu байт\n", TYPE_SIZE(ld));
}


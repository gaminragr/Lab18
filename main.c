/* Лаб. 18: структуры, время и дата */
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <time.h>

/* ================= Задание 1: точки на плоскости ================= */

struct point {
    float x;
    float y;
    char name;
};

typedef struct point Point;

/* 2. Отображение точки */
void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

/* 3. Декартово расстояние между двумя точками */
float dist(Point z, Point w)
{
    float dx = w.x - z.x;
    float dy = w.y - z.y;
    return sqrtf(dx * dx + dy * dy);
}

/* 4. Середина отрезка между двумя точками */
Point middle(Point z, Point w)
{
    Point m;
    m.x = (z.x + w.x) / 2;
    m.y = (z.y + w.y) / 2;
    m.name = 'M';
    return m;
}

/* 5*. Координатная четверть (1..4), 0 - точка лежит на оси */
int quarter(Point z)
{
    if (z.x == 0 || z.y == 0) return 0;
    if (z.x > 0) return z.y > 0 ? 1 : 4;
    return z.y > 0 ? 2 : 3;
}

static int read_point(Point *p, const char *title)
{
    printf("%s (имя x y, например: A 1.5 -2): ", title);
    return scanf(" %c %f %f", &p->name, &p->x, &p->y) == 3;
}


int task1(void)
{
    Point b, a;

    /* 1. Инициализация структуры и её полей */
    a = (Point){1.f, 2.f, 'A'};
    b.name = 'B'; b.x = 5; b.y = -3;
    put_point(b); printf("\n");
    put_point(a); printf("\n\n");

    /* 4. Средняя из двух введённых пользователем точек */
    Point p1, p2;
    if (!read_point(&p1, "Первая точка") || !read_point(&p2, "Вторая точка")) {
        printf("Некорректный ввод\n");
        return 1;
    }

    printf("\n");
    put_point(p1); printf(" - четверть: %d\n", quarter(p1));
    put_point(p2); printf(" - четверть: %d\n", quarter(p2));
    printf("Расстояние между точками: %.2f\n", dist(p1, p2));
    Point m = middle(p1, p2);
    printf("Середина отрезка: ");
    put_point(m);
    printf("\n");
    return 0;
}

/* ================= Задание 2: текущее время и дата ================= */

#define N_MSG   12
#define MSG_LEN 200
#define WIN_W   80   /* ширина окна, символов */
#define WIN_H   10   /* высота окна, строк */

/* Расписание пар (минуты от начала суток). При необходимости поправьте. */
#define N_PAIRS 6
static const int pair_start[N_PAIRS] = {8 * 60 + 30, 10 * 60 + 15, 12 * 60, 13 * 60 + 50, 15 * 60 + 40, 17 * 60 + 25};
static const int pair_end[N_PAIRS]   = {10 * 60 + 5, 11 * 60 + 50, 13 * 60 + 35, 15 * 60 + 25, 17 * 60 + 15, 19 * 60};

static const char *weekdays[7] = {"воскресенье", "понедельник", "вторник", "среда", "четверг", "пятница", "суббота"};
static const char *months_gen[12] = {"января", "февраля", "марта", "апреля", "мая", "июня",
                                     "июля", "августа", "сентября", "октября", "ноября", "декабря"};
static const char *roman[12] = {"I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X", "XI", "XII"};

static int is_leap(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }

static int days_in_month(int y, int mon)
{
    static const int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return (mon == 1 && is_leap(y)) ? 29 : d[mon];
}

/* Число дней с 1 января до 1-го числа месяца mon (0-based) */
static int days_before_month(int y, int mon)
{
    int s = 0;
    for (int i = 0; i < mon; i++) s += days_in_month(y, i);
    return s;
}

/* Склонение: 1 день, 2 дня, 5 дней */
static const char *plural(int n, const char *one, const char *few, const char *many)
{
    int a = n % 100, b = n % 10;
    if (a >= 11 && a <= 14) return many;
    if (b == 1) return one;
    if (b >= 2 && b <= 4) return few;
    return many;
}

/* Формирует 12 сообщений по заданию 2.2 */
void build_messages(const struct tm *t, char msg[N_MSG][MSG_LEN])
{
    int year = t->tm_year + 1900;
    int mon = t->tm_mon;
    int mday = t->tm_mday;
    int now_min = t->tm_hour * 60 + t->tm_min;
    int dim = days_in_month(year, mon);

    /* 1. День недели словами */
    sprintf(msg[0], "Сегодня %s", weekdays[t->tm_wday]);

    /* 2. День, месяц и год через разделитель */
    sprintf(msg[1], "Дата: %02d.%02d.%d", mday, mon + 1, year);

    /* 3. День (цифра) и месяц (слово) */
    sprintf(msg[2], "%d %s", mday, months_gen[mon]);

    /* 4. N-й день k года */
    sprintf(msg[3], "Сегодня %d-й день %d года", t->tm_yday + 1, year);

    /* 5. До воскресенья k дней и m часов */
    if (t->tm_wday == 0) {
        sprintf(msg[4], "Сегодня воскресенье");
    } else {
        int mins = ((7 - t->tm_wday) % 7) * 24 * 60 - now_min;   /* до 00:00 воскресенья */
        int k = mins / (24 * 60), m = (mins % (24 * 60)) / 60;
        sprintf(msg[4], "До воскресенья %d %s и %d %s", k, plural(k, "день", "дня", "дней"),
                m, plural(m, "час", "часа", "часов"));
    }

    /* 6. С первой пары прошло k часов m минут */
    if (now_min < pair_start[0]) {
        sprintf(msg[5], "Первая пара ещё не началась");
    } else {
        int el = now_min - pair_start[0];
        sprintf(msg[5], "С первой пары прошло %d %s %d %s", el / 60, plural(el / 60, "час", "часа", "часов"),
                el % 60, plural(el % 60, "минута", "минуты", "минут"));
    }

    /* 7. До Нового года m месяцев и k дней */
    {
        int m = 11 - mon;                 /* полных месяцев после текущего */
        int k = dim - mday + 1;           /* дней до 1-го числа следующего месяца */
        sprintf(msg[6], "До Нового года осталось %d %s и %d %s", m, plural(m, "месяц", "месяца", "месяцев"),
                k, plural(k, "день", "дня", "дней"));
    }

    /* 8. До конца пары m минут и s секунд */
    {
        int found = 0;
        for (int i = 0; i < N_PAIRS; i++) {
            if (now_min >= pair_start[i] && now_min < pair_end[i]) {
                int left = (pair_end[i] - now_min) * 60 - t->tm_sec;
                sprintf(msg[7], "До конца пары %d %s и %d %s", left / 60, plural(left / 60, "минута", "минуты", "минут"),
                        left % 60, plural(left % 60, "секунда", "секунды", "секунд"));
                found = 1;
                break;
            }
        }
        if (!found) sprintf(msg[7], "Сейчас пары нет");
    }

    /* 9. До конца месяца d дней, до конца года m месяцев */
    {
        int d = dim - mday, m = 11 - mon;
        sprintf(msg[8], "До конца месяца %d %s, до конца года %d %s", d, plural(d, "день", "дня", "дней"),
                m, plural(m, "месяц", "месяца", "месяцев"));
    }

    /* 10. Месяц (римская цифра) и год */
    sprintf(msg[9], "%s %d", roman[mon], year);

    /* 11 и 12. Время года, две последние цифры года, k-й день сезона */
    {
        const char *season, *season_gen;
        int k;
        if (mon == 11 || mon <= 1) {
            season = "Зима"; season_gen = "зимы";
            k = (mon == 11) ? mday : 31 + t->tm_yday + 1;     /* с 1 декабря */
        } else if (mon <= 4) {
            season = "Весна"; season_gen = "весны";
            k = t->tm_yday + 1 - days_before_month(year, 2);
        } else if (mon <= 7) {
            season = "Лето"; season_gen = "лета";
            k = t->tm_yday + 1 - days_before_month(year, 5);
        } else {
            season = "Осень"; season_gen = "осени";
            k = t->tm_yday + 1 - days_before_month(year, 8);
        }
        sprintf(msg[10], "%s, %02d", season, year % 100);
        sprintf(msg[11], "Идёт %d день %s", k, season_gen);
    }
}

/* Число символов в UTF-8 строке */
static int utf8_len(const char *s)
{
    int n = 0;
    for (; *s; s++)
        if (((unsigned char)*s & 0xC0) != 0x80) n++;
    return n;
}

/* Окно WIN_W x WIN_H: сообщение по центру, остальное заполнено '*' */
static void put_window(const char *text)
{
    static const char stars[] =
        "********************************************************************************";
    char row[WIN_W + MSG_LEN];
    int len = utf8_len(text) + 2;            /* пробелы вокруг сообщения */
    int left = (WIN_W - len) / 2;
    int right = WIN_W - len - left;
    if (left < 0) left = 0;
    if (right < 0) right = 0;

    for (int r = 0; r < WIN_H; r++) {
        if (r == WIN_H / 2)
            sprintf(row, "%.*s %s %.*s", left, stars, text, right, stars);
        else
            sprintf(row, "%.*s", WIN_W, stars);
        puts(row);
    }
}


int task2(void)
{
    struct tm *mytime;      /* указатель на структуру tm */
    time_t t;               /* системное время */
    char msg[N_MSG][MSG_LEN];

    t = time(NULL);
    mytime = localtime(&t);

    /* Задание 2.1 */
    printf("Московское время %02d:%02d:%02d \n\n", mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    /* Задания 2.2 и 2.3 */
    build_messages(mytime, msg);
    for (int i = 0; i < N_MSG; i++) {
        put_window(msg[i]);
        printf("\n");
    }
    return 0;
}

int main(void)
{
    int choice;
    printf("1 - задание 1 (точки на плоскости)\n");
    printf("2 - задание 2 (текущее время и дата)\n");
    printf("Выбор: ");
    if (scanf("%d", &choice) != 1) return 1;
    printf("\n");

    if (choice == 1) return task1();
    if (choice == 2) return task2();
    printf("Неизвестный пункт\n");
    return 1;
}

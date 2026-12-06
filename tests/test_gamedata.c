/* Bilgisayarda çalışan test: tarama mantığını sahte bir klasör ağacıyla doğrular. */
#define _DEFAULT_SOURCE
#include "gamedata.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

static int g_fail = 0;
#define CHECK(cond) do { if (!(cond)) { printf("BASARISIZ %s:%d  %s\n", __FILE__, __LINE__, #cond); g_fail++; } } while (0)

static void make_dir(const char *base, const char *rel)
{
    char p[512];
    snprintf(p, sizeof p, "%s/%s", base, rel);
    mkdir(p, 0777);
}

static void make_file(const char *base, const char *rel, size_t size)
{
    char p[512];
    FILE *f;
    size_t i;
    snprintf(p, sizeof p, "%s/%s", base, rel);
    f = fopen(p, "wb");
    if (!f) { printf("dosya olusturulamadi: %s\n", p); exit(2); }
    for (i = 0; i < size; i++) fputc('x', f);
    fclose(f);
}

int main(void)
{
    char tmpl[] = "/tmp/gdtestXXXXXX";
    char cmd[300];
    GameDataScan s;
    char *root = mkdtemp(tmpl);

    if (!root) { printf("gecici klasor yok\n"); return 2; }

    /* 1) Olmayan klasör */
    gamedata_scan("/tmp/bu_klasor_yok_12345", &s, 4);
    CHECK(s.root_exists == 0);
    CHECK(s.total_files == 0);

    /* 2) Boş klasör */
    gamedata_scan(root, &s, 4);
    CHECK(s.root_exists == 1);
    CHECK(s.total_files == 0);
    CHECK(s.dvdroot_found == 0);

    /* 3) Örnek ağaç: büyük/küçük harf karışık, derinlik sınırı */
    make_dir(root, "DvdRoot");
    make_dir(root, "DvdRoot/sub");
    make_dir(root, "DvdRoot/sub/deep");
    make_dir(root, "DvdRoot/sub/deep/deeper");
    make_file(root, "notes.txt", 7);
    make_file(root, "DvdRoot/a.one", 100);
    make_file(root, "DvdRoot/sub/b.ONE", 200);
    make_file(root, "DvdRoot/sub/deep/c.cl", 50);
    make_file(root, "DvdRoot/sub/deep/deeper/d.bin", 10);   /* derinlik 3 sınırının ötesinde */

    gamedata_scan(root, &s, 3);
    CHECK(s.root_exists == 1);
    CHECK(s.dvdroot_found == 1);                 /* "DvdRoot" büyük/küçük harf fark etmeden bulunmalı */
    CHECK(s.total_files == 4);                   /* notes.txt, a.one, b.ONE, c.cl */
    CHECK(s.total_bytes == 7 + 100 + 200 + 50);
    CHECK(s.ext_count[GD_EXT_ONE] == 2);         /* ".ONE" de sayılmalı */
    CHECK(s.ext_count[GD_EXT_CL] == 1);
    CHECK(s.ext_count[GD_EXT_BIN] == 0);         /* d.bin sınırın ötesinde */
    CHECK(s.skipped_dirs == 1);                  /* "deeper" klasörüne girilmedi */
    CHECK(s.listed == 2);
    CHECK(s.first_ones[0].size + s.first_ones[1].size == 300);

    /* 4) Daha derin sınır: d.bin de görünmeli */
    gamedata_scan(root, &s, 4);
    CHECK(s.total_files == 5);
    CHECK(s.ext_count[GD_EXT_BIN] == 1);
    CHECK(s.skipped_dirs == 0);

    snprintf(cmd, sizeof cmd, "rm -rf '%s'", root);
    if (system(cmd) != 0) printf("uyari: gecici klasor silinemedi: %s\n", root);

    if (g_fail == 0) printf("TUM TESTLER GECTI\n");
    return g_fail ? 1 : 0;
}

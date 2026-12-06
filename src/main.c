/*
 * Heroes Vita - başlangıç iskeleti
 *
 * Şu an sadece iki şeyi doğrular:
 *   1) Derleme zinciri (VitaSDK + vita2d) çalışıyor mu,
 *   2) ux0:data/heroes/ altındaki PC oyun dosyaları bulunabiliyor mu.
 * Sonic Heroes'u ÇALIŞTIRMAZ.
 *
 * Ekran yazıları bilerek İngilizce/ASCII: Vita'nın varsayılan PGF fontunda
 * Türkçe karakterler (ş, ğ, ı ...) görünmeyebilir. Log dosyası ise UTF-8.
 */
#include <psp2/ctrl.h>
#include <psp2/kernel/processmgr.h>
#include <vita2d.h>

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#include "gamedata.h"
#include "log.h"

#define APP_VERSION "0.1"
#define DATA_DIR    "ux0:data/heroes"
#define LOG_PATH    DATA_DIR "/port_log.txt"
#define SCAN_DEPTH  4

#define COLOR_TITLE RGBA8(250, 220, 100, 255)
#define COLOR_TEXT  RGBA8(235, 235, 235, 255)
#define COLOR_OK    RGBA8(120, 230, 130, 255)
#define COLOR_BAD   RGBA8(240, 110, 110, 255)
#define COLOR_HINT  RGBA8(160, 170, 190, 255)

static void log_scan(const GameDataScan *s)
{
    int i;
    unsigned k;

    log_printf("--- tarama sonucu ---\n");
    log_printf("klasor var: %d, dvdroot bulundu: %d\n", s->root_exists, s->dvdroot_found);
    log_printf("toplam dosya: %u, toplam boyut: %llu bayt\n", s->total_files, s->total_bytes);
    for (i = 0; i < GD_EXT_COUNT; i++)
        log_printf(".%s: %u\n", gd_ext_names[i], s->ext_count[i]);
    log_printf("atlanan klasor: %u, okunamayan yol: %u\n", s->skipped_dirs, s->skipped_paths);
    for (k = 0; k < s->listed; k++)
        log_printf("ornek .one: %s (%llu bayt)\n", s->first_ones[k].name, s->first_ones[k].size);
}

static void draw_line(vita2d_pgf *pgf, int *y, unsigned int color, const char *text)
{
    vita2d_pgf_draw_text(pgf, 30, *y, color, 1.0f, text);
    *y += 30;
}

static void draw_screen(vita2d_pgf *pgf, const GameDataScan *s, float fps)
{
    char buf[160];
    unsigned k;
    int y = 56;

    draw_line(pgf, &y, COLOR_TITLE, "Heroes Vita - starter " APP_VERSION);
    y += 8;

    snprintf(buf, sizeof buf, "Game folder: %s", DATA_DIR);
    draw_line(pgf, &y, COLOR_TEXT, buf);

    if (!s->root_exists) {
        draw_line(pgf, &y, COLOR_BAD, "Folder not found.");
    } else if (s->total_files == 0) {
        draw_line(pgf, &y, COLOR_BAD, "Folder is empty.");
        draw_line(pgf, &y, COLOR_HINT, "Copy the PC game's dvdroot folder into it.");
    } else {
        draw_line(pgf, &y, COLOR_OK, "Game files detected.");
        draw_line(pgf, &y, s->dvdroot_found ? COLOR_OK : COLOR_BAD,
                  s->dvdroot_found ? "dvdroot folder: found" : "dvdroot folder: NOT found");

        snprintf(buf, sizeof buf, "Files: %u  (%.1f MB)", s->total_files,
                 (double)s->total_bytes / (1024.0 * 1024.0));
        draw_line(pgf, &y, COLOR_TEXT, buf);

        snprintf(buf, sizeof buf, ".one: %u   .cl: %u   .bin: %u   .pac: %u",
                 s->ext_count[GD_EXT_ONE], s->ext_count[GD_EXT_CL],
                 s->ext_count[GD_EXT_BIN], s->ext_count[GD_EXT_PAC]);
        draw_line(pgf, &y, COLOR_TEXT, buf);

        for (k = 0; k < s->listed && k < 3; k++) {
            snprintf(buf, sizeof buf, "  %s  (%.1f KB)", s->first_ones[k].name,
                     (double)s->first_ones[k].size / 1024.0);
            draw_line(pgf, &y, COLOR_HINT, buf);
        }
    }

    snprintf(buf, sizeof buf, "START: exit    TRIANGLE: rescan    FPS: %.0f", (double)fps);
    vita2d_pgf_draw_text(pgf, 30, 510, COLOR_HINT, 1.0f, buf);
}

int main(void)
{
    GameDataScan scan;
    vita2d_pgf *pgf;
    SceCtrlData pad;
    unsigned int prev_buttons = 0;
    unsigned long long last = 0, acc = 0;
    unsigned frames = 0;
    float fps = 0.0f;
    int running = 1;

    mkdir(DATA_DIR, 0777);
    log_open(LOG_PATH);
    log_printf("Heroes Vita starter %s\n", APP_VERSION);

    gamedata_scan(DATA_DIR, &scan, SCAN_DEPTH);
    log_scan(&scan);

    vita2d_init();
    vita2d_set_clear_color(RGBA8(18, 22, 46, 255));
    pgf = vita2d_load_default_pgf();

    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    last = sceKernelGetProcessTimeWide();

    while (running) {
        unsigned int pressed;
        unsigned long long now;

        memset(&pad, 0, sizeof pad);
        sceCtrlPeekBufferPositive(0, &pad, 1);
        pressed = pad.buttons & ~prev_buttons;
        prev_buttons = pad.buttons;

        if (pressed & SCE_CTRL_START)
            running = 0;
        if (pressed & SCE_CTRL_TRIANGLE) {
            gamedata_scan(DATA_DIR, &scan, SCAN_DEPTH);
            log_scan(&scan);
        }

        now = sceKernelGetProcessTimeWide();
        acc += now - last;
        last = now;
        frames++;
        if (acc >= 1000000ULL) {
            fps = (float)frames * 1000000.0f / (float)acc;
            frames = 0;
            acc = 0;
        }

        vita2d_start_drawing();
        vita2d_clear_screen();
        draw_screen(pgf, &scan, fps);
        vita2d_end_drawing();
        vita2d_swap_buffers();
    }

    vita2d_wait_rendering_done();
    vita2d_free_pgf(pgf);
    vita2d_fini();

    log_printf("cikis\n");
    log_close();
    sceKernelExitProcess(0);
    return 0;
}

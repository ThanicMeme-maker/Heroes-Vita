#ifndef GAMEDATA_H
#define GAMEDATA_H

#define GD_PATH_MAX   512
#define GD_MAX_LISTED 8

/* Sayılan dosya uzantıları (büyük/küçük harf fark etmez). */
enum {
    GD_EXT_ONE = 0,
    GD_EXT_CL,
    GD_EXT_BIN,
    GD_EXT_PAC,
    GD_EXT_PRS,
    GD_EXT_TXD,
    GD_EXT_DFF,
    GD_EXT_BSP,
    GD_EXT_COUNT
};

typedef struct {
    char name[64];             /* dosya adı (uzunsa kısaltılır) */
    unsigned long long size;   /* bayt */
} GameDataFile;

typedef struct {
    int root_exists;           /* kök klasör var mı */
    int dvdroot_found;         /* "dvdroot" adlı bir klasör görüldü mü */
    unsigned total_files;
    unsigned long long total_bytes;
    unsigned ext_count[GD_EXT_COUNT];
    unsigned skipped_dirs;     /* derinlik sınırı yüzünden girilmeyen klasörler */
    unsigned skipped_paths;    /* okunamayan veya çok uzun yollar */
    GameDataFile first_ones[GD_MAX_LISTED]; /* bulunan ilk .one dosyaları */
    unsigned listed;
} GameDataScan;

extern const char *const gd_ext_names[GD_EXT_COUNT];

/* root altını en fazla max_depth klasör derinliğine kadar tarar. */
void gamedata_scan(const char *root, GameDataScan *out, int max_depth);

#endif

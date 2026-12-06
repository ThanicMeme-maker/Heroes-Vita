#include "gamedata.h"

#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

const char *const gd_ext_names[GD_EXT_COUNT] = {
    "one", "cl", "bin", "pac", "prs", "txd", "dff", "bsp"
};

static char lower_ascii(char c)
{
    return (c >= 'A' && c <= 'Z') ? (char)(c - 'A' + 'a') : c;
}

static int equals_nocase(const char *a, const char *b)
{
    while (*a && *b) {
        if (lower_ascii(*a) != lower_ascii(*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

static const char *extension_of(const char *name)
{
    const char *dot = strrchr(name, '.');
    return (dot && dot[1]) ? dot + 1 : "";
}

static void count_file(const char *name, unsigned long long size, GameDataScan *out)
{
    const char *ext = extension_of(name);
    int i;

    out->total_files++;
    out->total_bytes += size;

    for (i = 0; i < GD_EXT_COUNT; i++) {
        if (equals_nocase(ext, gd_ext_names[i])) {
            out->ext_count[i]++;
            if (i == GD_EXT_ONE && out->listed < GD_MAX_LISTED) {
                GameDataFile *f = &out->first_ones[out->listed++];
                snprintf(f->name, sizeof f->name, "%s", name);
                f->size = size;
            }
            break;
        }
    }
}

static void scan_dir(const char *dir, int depth, int max_depth, GameDataScan *out)
{
    DIR *d = opendir(dir);
    struct dirent *e;

    if (!d) {
        out->skipped_paths++;
        return;
    }
    while ((e = readdir(d)) != NULL) {
        char path[GD_PATH_MAX];
        struct stat st;
        int n;

        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0)
            continue;
        n = snprintf(path, sizeof path, "%s/%s", dir, e->d_name);
        if (n < 0 || (size_t)n >= sizeof path || stat(path, &st) != 0) {
            out->skipped_paths++;
            continue;
        }
        if (S_ISDIR(st.st_mode)) {
            if (equals_nocase(e->d_name, "dvdroot"))
                out->dvdroot_found = 1;
            if (depth < max_depth)
                scan_dir(path, depth + 1, max_depth, out);
            else
                out->skipped_dirs++;
        } else if (S_ISREG(st.st_mode)) {
            count_file(e->d_name, (unsigned long long)st.st_size, out);
        }
    }
    closedir(d);
}

void gamedata_scan(const char *root, GameDataScan *out, int max_depth)
{
    struct stat st;

    memset(out, 0, sizeof *out);
    if (stat(root, &st) != 0 || !S_ISDIR(st.st_mode))
        return;
    out->root_exists = 1;
    scan_dir(root, 0, max_depth, out);
}

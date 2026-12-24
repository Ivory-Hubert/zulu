#pragma once

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <dirent.h>
#include <stdint.h>
#include <time.h>
#include <errno.h>
#include <stdarg.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>


#define MAX_PATH 4096

#define MSG_ERR 1
#define MSG_PLAIN 2

#define SHOW_VER 1
#define SHOW_HELP 2
#define SHOW_SUM_UI 3
#define SHOW_LIST_UI 4

#define KIB (si_units ? 1000       : 1ULL << 10)
#define MIB (si_units ? 1000 * KIB : 1ULL << 20)
#define GIB (si_units ? 1000 * MIB : 1ULL << 30)

#define HALF_KIB (KIB >> 1)
#define HALF_MIB (MIB >> 1)
#define HALF_GIB (GIB >> 1)

#define UNIT_KIB (si_units ? "KB" : "KiB")
#define UNIT_MIB (si_units ? "MB" : "MiB")
#define UNIT_GIB (si_units ? "GB" : "GiB")


typedef uint64_t u64;

extern volatile int no_colors;
extern volatile int is_piped;
extern volatile int lite_mode;
extern volatile int list_files;
extern volatile int byte_list;
extern volatile int list_broken;
extern volatile int show_blocks;
extern volatile int human_sizes;
extern volatile int si_units;

extern clock_t beginning;
extern char biggest[1024];
extern char smallest[1024];

struct fileParam {
    u64 file_count;
    u64 subdir_count;
    u64 link_count;
    u64 links_broken;
    u64 total_size;
    u64 min_size;
    u64 max_size;
};

struct displayParam {
    u64 biggest_bytes;
    u64 biggest_kb;
    u64 biggest_mb;
    u64 biggest_gb;
    u64 smallest_bytes;
    u64 smallest_kb;
    u64 smallest_mb;
    u64 smallest_gb;
    u64 total_bytes;
    u64 total_kb;
    u64 total_mb;
    u64 total_gb;
};

struct humanParam {
    char color[16];
    char unit[6];
    u64 convert;
};

// zulu.c
void listBytes(int argc, char **argv, const char *cwd);
void summary(int argc, char **argv, const char *cwd);
void convert(int argc, char **argv);
void auditFile(int argc, char **argv, const char *cwd);

// core.c
void searchDir(const char *path,int ui_mode);
void sizeMath(struct fileParam *fpp);
void humanOutput(struct humanParam *hpp, size_t size);

// standalone.c
void byteMath(const char *raw);
void fileAudit(const char *path, int dereference);

// interface.c
void stdoutUI(const char *path, int mode);
void message(int mode, const char *msg, ...);
void display(struct displayParam *dpp, struct fileParam *fpp, int timer_ms);
void liteDisplay(struct displayParam *dpp, struct fileParam *fpp, int timer_ms);

/* Zulu - fast & lightweight CLI for directory stats
 * Copyright (C) 2026 Ivori Huobolainen
 * Licensed under the GNU GPL v3 or later
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include "zulu.h"

static const char usage[] =
    "Usage: zulu [mode] [options] [arguments]\n"
    "\n"
    "Modes:\n"            
    "    -s  [PATH]     Summary of the current or provided directory\n"
    "        -a     Show allocated sizes on disk instead\n"
    "        --ls   Also list the files/directories counted\n"
    "        --lsu  Directory list with converted file sizes\n"
    "    -l  [PATH]     List the current or chosen directory in a table format,\n"
    "                    when piped outputs with no conversion and formatting\n"
    "        -h     Convert and print sizes in a more human readable way\n"
    "\n"
    "Standalone:\n"
    "    -a             Default minimal display, but in allocated sizes\n"
    "    -c  <bytes>    Convert provided bytes and display results\n"
    "    -f  <PATH>     Detailed file stats, for a CWD file or provided file path\n"
    "        -L     Follow symbolic links\n"
    "    -H, --help     Display this message and exit\n"
    "    -V, --version  Display version number and exit\n"
    "\n"
    "Global options:\n"
    "        --color    Override the env. var. color state (see below)\n"
    "        --si       Show SI units instead (powers of 1000)\n"
    "\n"
    "If no flags are provided Zulu will display the bare minimum, in apparent sizes.\n"
    "The optional flags only work as explained above, beyond that flags don't mix,\n"
    "but for example '-lh' would work.\n"
    "\n"
    "Use the 'NO_COLOR' or 'ZULU_NO_COLOR' env. variables to toggle colors,\n"
    "'--color' will override the option when needed, but there's no need to manually\n"
    "manipulate color for piping/redirecting output.\n";
    
static const char version[] = 
    "zulu 0.2.3\n"
    "(C) 2026 Ivori Huobolainen\n"
    "Licensed under the GNU GPL v3 or later\n"
    "<https://www.gnu.org/licenses/gpl-3.0.html>\n";


void stdoutUI(int mode, const char* path) {

    if (mode == SHOW_VER) {
        printf("%s", version);
    }
    else if (mode == SHOW_HELP) {
        printf("%s", usage);
    }
    else if (mode == SHOW_SUM_UI) {
        printf("zulu%s>%s '%s'\n", CYAN, RESET, path);

        if (list_files)
            printf("\n======= %sList%s =======\n", CYAN, RESET);
        
    }
    else if (mode == SHOW_LIST_UI) {
        printf("Listing: %s\n\n", path);

        if (!is_piped) {
            printf("  Sizes     | Files\n");
            printf(" ------     |------\n");
        }    
    }
}

void display(struct displayParam *dpp, struct fileParam *fpp, int timer_ms) {
    char mode[12];

    snprintf(mode, sizeof(mode), "%s",
             show_blocks ? "*Allocated" : "*Apparent");

        
    if (list_files) {
        printf("\n======= %sData%s =======",
            CYAN, RESET);
    }

    printf("\n[%sTotal%s]\n", CYAN, RESET);
    if (dpp->total_gb > 0) {
        printf(" * %s%llu%s %s\n * %llu %s\n",
            CYAN, (unsigned long long)dpp->total_gb, RESET,
            UNIT_GIB, (unsigned long long)dpp->total_mb, UNIT_MIB);
    }
    else if (dpp->total_mb > 0) {
        printf(" * %s%llu%s %s\n * %llu %s\n",
            CYAN, (unsigned long long)dpp->total_mb, RESET,
            UNIT_MIB, (unsigned long long)dpp->total_kb, UNIT_KIB);
    }
    else if (dpp->total_kb > 0) {
        printf(" * %s%llu%s %s\n * %llu bytes\n",
            CYAN, (unsigned long long)dpp->total_kb, RESET,
            UNIT_KIB, (unsigned long long)dpp->total_bytes);
    }
    else if (dpp->total_bytes > 0) {
        printf(" * %s%llu%s bytes\n",
            CYAN, (unsigned long long)dpp->total_bytes, RESET);
            
    } else {
        // early exit to not clutter UI
        printf("No regular files found\n");
        printf("\nSub-dirs: %s%llu%s",
            CYAN, (unsigned long long)fpp->folder_count, RESET);
		printf("\nSymlinks: %s%llu%s",
	        CYAN, (unsigned long long)fpp->link_count, RESET);
	
	    if (fpp->links_broken) {
	    	printf(" (%s%llu%s broken)\n",
	    		RED, (unsigned long long)fpp->links_broken, RESET);
	    } else {
	    	putchar('\n');
	    }
	
    	if (list_files) {
        	printf("====================\n");
    	}

        exit(0);
    }


    printf("\n[%sLargest%s]\n", YELLOW, RESET);
    if (biggest[0]) printf(" - %s\n", biggest);

    if (dpp->biggest_gb > 0) {
        printf(" * %s%llu%s %s\n * %llu %s\n",
            YELLOW, (unsigned long long)dpp->biggest_gb, RESET,
            UNIT_GIB, (unsigned long long)dpp->biggest_mb, UNIT_MIB);
    }
    else if (dpp->biggest_mb > 0) {
        printf(" * %s%llu%s %s\n * %llu %s\n",
            YELLOW, (unsigned long long)dpp->biggest_mb, RESET,
            UNIT_MIB, (unsigned long long)dpp->biggest_kb, UNIT_KIB);
    }
    else if (dpp->biggest_kb > 0) {
        printf(" * %s%llu%s %s\n * %llu bytes\n",
            YELLOW, (unsigned long long)dpp->biggest_kb, RESET,
            UNIT_KIB, (unsigned long long)dpp->biggest_bytes);
            
    } else {
        printf(" * %s%llu%s bytes\n",
            YELLOW, (unsigned long long)dpp->biggest_bytes, RESET);
    }


    printf("\n[%sTiniest%s]\n", GREEN, RESET);
    if (smallest[0]) printf(" - %s\n", smallest);

    if (dpp->smallest_gb > 0) {
        printf(" * %s%llu%s %s\n * %llu %s\n",
            GREEN, (unsigned long long)dpp->smallest_gb, RESET,
            UNIT_GIB, (unsigned long long)dpp->smallest_mb, UNIT_MIB);
    }
    else if (dpp->smallest_mb > 0) {
        printf(" * %s%llu%s %s\n * %llu %s\n",
            GREEN, (unsigned long long)dpp->smallest_mb, RESET,
            UNIT_MIB, (unsigned long long)dpp->smallest_kb, UNIT_KIB);
    }
    else if (dpp->smallest_kb > 0) {
        printf(" * %s%llu%s %s\n * %llu bytes\n",
            GREEN, (unsigned long long)dpp->smallest_kb, RESET,
            UNIT_KIB, (unsigned long long)dpp->smallest_bytes);
            
    } else {
        printf(" * %s%llu%s bytes\n",
            GREEN, (unsigned long long)dpp->smallest_bytes, RESET);
    }
    

    printf("\nFiles:    %s%llu%s",
        CYAN, (unsigned long long)fpp->file_count, RESET);
    printf("\nSub-dirs: %s%llu%s",
        CYAN, (unsigned long long)fpp->folder_count, RESET);
    printf("\nSymlinks: %s%llu%s",
        CYAN, (unsigned long long)fpp->link_count, RESET);

    if (fpp->links_broken) {
    	printf(" (%s%llu%s broken)\n",
    		RED, (unsigned long long)fpp->links_broken, RESET);
    } else {
    	putchar('\n');
    }
    
    if (timer_ms > 0) {
        printf("\n%s (%s%d%s ms)\n",
            mode, CYAN, timer_ms, RESET);
    } else {
        printf("\n%s (< %s%d%s ms)\n",
            mode, CYAN, timer_ms, RESET);
    }

    
    if (list_files) {
        printf("====================\n");
    }
    
    exit(0);
}

void liteDisplay(struct displayParam *dpp, struct fileParam *fpp, int timer_ms) {
    char mode[12];

    snprintf(mode, sizeof(mode), "%s",
             show_blocks ? "*Allocated" : "*Apparent");

        
    printf("\nTotal size:");
    if (dpp->total_gb > 0) {
        printf("\n * %llu %s\n * %llu %s\n",
            (unsigned long long)dpp->total_gb, UNIT_GIB, (unsigned long long)dpp->total_mb, UNIT_MIB);
    }
    else if (dpp->total_mb > 0) {
        printf("\n * %llu %s\n * %llu %s\n",
            (unsigned long long)dpp->total_mb, UNIT_MIB, (unsigned long long)dpp->total_kb, UNIT_KIB);
    }
    else if (dpp->total_kb > 0) {
        printf("\n * %llu %s\n * %llu bytes\n",
            (unsigned long long)dpp->total_kb, UNIT_KIB, (unsigned long long)dpp->total_bytes);
    }
    else if (dpp->total_bytes > 0) {
        printf("\n * %llu bytes\n", (unsigned long long)dpp->total_bytes);
            
    } else {
        printf(" no files or empty file(s)\n");
    }

    
    printf("\nFiles:    %llu", (unsigned long long)fpp->file_count);
    printf("\nSub-dirs: %llu", (unsigned long long)fpp->folder_count);
    printf("\nSymlinks: %llu", (unsigned long long)fpp->link_count);

    if (fpp->links_broken) {
    	printf(" (%llu broken)\n", (unsigned long long)fpp->links_broken);
    } else {
    	putchar('\n');
    }
    
    if (timer_ms > 0) {
        printf("\n%s (%d ms)\n", mode, timer_ms);
    } else {
        printf("\n%s (< %d ms)\n", mode, timer_ms);
    }
    
    exit(0);
}

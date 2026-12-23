/* Zulu - fast & lightweight CLI for directory stats
 * Copyright (C) 2026 Ivori Huobolainen
 * Licensed under the GNU GPL v3 or later
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include "zulu.h"

char biggest[1024]  = { 0 };
char smallest[1024] = { 0 };


int searchFolder(int ui_mode, const char *path) {
    struct dirent *de;
    DIR *dr = opendir(path);

    if (dr == NULL) {
        perror("zulu> error");
        return 0;
    } else {
        stdoutUI(ui_mode, path);
    }

    char full_path[MAX_PATH];
    
    struct fileParam fpp = { 0 };

    fpp.min_size = (u64)-1;
    // To have a base line higher than any normal file size
    // the moment a real file gets counted it's replaced
    
    while ((de = readdir(dr)) != NULL) {
        if (!strcmp(de->d_name, ".") ||
            !strcmp(de->d_name, ".."))
            continue;

        if (snprintf(full_path, sizeof(full_path), "%s/%s", path, de->d_name)
            >= (int)sizeof(full_path)) {                
            fprintf(stderr, "zulu> File path too long, terminated\n");
            exit(1);
        }
        
        struct stat st;
        if (lstat(full_path, &st) == -1) {
            continue;
        }

		// Handle subdirectories
        if (S_ISDIR(st.st_mode)) {
            fpp.folder_count++;

            if (list_files) {
                printf("%s%s/%s\n", GREY, de->d_name, RESET);
            }
        }

		// Handle symbolic links
        if (S_ISLNK(st.st_mode)) {
        	struct stat target_st;
        	int is_broken = 0;

			fpp.link_count++;
		
        	if (stat(full_path, &target_st) != 0) {
        		fpp.links_broken++;
        		is_broken = 1;
        	}

        	if (list_files) {
	        	char target[MAX_PATH];
	        	
	        	ssize_t len = readlink(full_path, target, sizeof(target) - 1);

				if (len != -1 && !is_broken) {
					target[len] = '\0';
					printf(" %s%s%s -> %s\n", GREEN, de->d_name, RESET, target);
				} else {
					printf(" %s%s%s -> %s%s%s\n", RED, de->d_name, RESET, RED, target, RESET);
				}
			}
        }

        // Ignore others
        if (!S_ISREG(st.st_mode)) {
            continue;
        }
		// Skip pseudo-filesystems
        if ((u64)st.st_size > (1ULL << 40)) {
            printf("zulu%s>%s '%s' skipped\n", RED, RESET, de->d_name);
            continue;
        }

        size_t size = show_blocks ? st.st_blocks : st.st_size;
        
        if (!(lite_mode || byte_list)) {
            if (fpp.file_count == 0) {
                fpp.min_size = size;
                fpp.max_size = size;

                snprintf(biggest, sizeof(biggest), "%s", de->d_name);
                snprintf(smallest, sizeof(smallest), "%s", de->d_name);
            }

            if (size > fpp.max_size) {
                fpp.max_size = size;

                snprintf(biggest, sizeof(biggest), "%s", de->d_name);
            }
            if (size < fpp.min_size) {
                fpp.min_size = size;
                
                snprintf(smallest, sizeof(smallest), "%s", de->d_name);
            }
            
            if (list_files) {
                if (human_sizes) {
                    struct humanParam hpp = { 0 };
                    humanOutput(&hpp, size);

                    printf("%s%-4llu %-4s%s%s\n",
                        hpp.color, (unsigned long long)hpp.convert,
                        hpp.unit, de->d_name, RESET);
                        
                } else {
                    printf(" %s\n", de->d_name);
                }
            }
        }

        if (byte_list) {
            if (is_piped) {
                printf("%s|%zu\n", de->d_name, size);
                
            } else {
                if (human_sizes) {
                    struct humanParam hpp = { 0 };
                    humanOutput(&hpp, size);

                    printf(" - %s%-4llu %-4s%s| %s%s%s\n",
                        hpp.color, (unsigned long long)hpp.convert, hpp.unit, RESET,
                        hpp.color, de->d_name, RESET);
                        
                } else {
                    printf(" - %s%-9zu%s| %s\n",
                        CYAN, size, RESET,
                        de->d_name);
                }
            }
        }
        
        fpp.file_count++;
        fpp.total_size += size;
    }

    closedir(dr);
    if (!byte_list) sizeMath(&fpp);
    return fpp.file_count;
}

void sizeMath(struct fileParam *fpp) {
    struct displayParam dpp = { 0 };

    if (show_blocks) {
        fpp->total_size = fpp->total_size * 512;

        if (!lite_mode) {
            fpp->max_size = fpp->max_size * 512;
            fpp->min_size = fpp->min_size * 512;
        }
    }

    
    if (fpp->total_size >= GIB) {
        dpp.total_gb = (fpp->total_size + HALF_GIB) / GIB;
        dpp.total_mb = (fpp->total_size + HALF_MIB) / MIB;
    }
    else if (fpp->total_size >= MIB) {
        dpp.total_mb = (fpp->total_size + HALF_MIB) / MIB;
        dpp.total_kb = (fpp->total_size + HALF_KIB) / KIB;
    }
    else if (fpp->total_size >= KIB) {
        dpp.total_kb    = (fpp->total_size + HALF_KIB) / KIB;
        dpp.total_bytes = fpp->total_size;
        
    } else {
        dpp.total_bytes = fpp->total_size;
    }

    
    if (!lite_mode) {
        if (fpp->max_size >= GIB) {
            dpp.biggest_gb = (fpp->max_size + HALF_GIB) / GIB;
            dpp.biggest_mb = (fpp->max_size + HALF_MIB) / MIB;
        }
        else if (fpp->max_size >= MIB) {
            dpp.biggest_mb = (fpp->max_size + HALF_MIB) / MIB;
            dpp.biggest_kb = (fpp->max_size + HALF_KIB) / KIB;
        }
        else if (fpp->max_size >= KIB) {
            dpp.biggest_kb    = (fpp->max_size + HALF_KIB) / KIB;
            dpp.biggest_bytes = fpp->max_size;
            
        } else {
            dpp.biggest_bytes = fpp->max_size;
        }


        if (fpp->min_size >= GIB) {
            dpp.smallest_gb = (fpp->min_size + HALF_GIB) / GIB;
            dpp.smallest_mb = (fpp->min_size + HALF_MIB) / MIB;
        }
        else if (fpp->min_size >= MIB) {
            dpp.smallest_mb = (fpp->min_size + HALF_MIB) / MIB;
            dpp.smallest_kb = (fpp->min_size + HALF_KIB) / KIB;
        }
        else if (fpp->min_size >= KIB) {
            dpp.smallest_kb    = (fpp->min_size + HALF_KIB) / KIB;
            dpp.smallest_bytes = fpp->min_size;
            
        } else {
            dpp.smallest_bytes = fpp->min_size;
        }
    }

    clock_t elapsed = clock() - beginning;
    int timer_ms  = (elapsed * 1000) / CLOCKS_PER_SEC;
    
    if (lite_mode) liteDisplay(&dpp, fpp, timer_ms);
    display(&dpp, fpp, timer_ms);
}

void byteMath(const char *raw) {
    errno = 0;
    char *endptr;

    unsigned long long tmp = strtoull(raw, &endptr, 10);
    
    if (errno == ERANGE) {
        perror("zulu> error");
        return;
    }

    if (endptr == raw) {
        fprintf(stderr, "zulu> No digits found\n");
        return;
    }

    u64 val = (u64)tmp;
    
    u64 gib = (val + HALF_GIB) / GIB;
    u64 mib = (val + HALF_MIB) / MIB;
    u64 kib = (val + HALF_KIB) / KIB;

    printf("zulu> Results:");

    if (val >= GIB) {
        printf("\n * %s%llu%s %s\n * %llu %s\n\n",
                CYAN, (unsigned long long)gib, RESET, UNIT_GIB, (unsigned long long)mib, UNIT_MIB);
    }
    else if (val >= MIB) {
        printf("\n * %s%llu%s %s\n * %llu %s\n\n",
                CYAN, (unsigned long long)mib, RESET, UNIT_MIB, (unsigned long long)kib, UNIT_KIB);
    }
    else if (val >= KIB) {
        printf(" %llu %s\n", (unsigned long long)kib, UNIT_KIB);
        
    } else {
        printf(" None\n");
    }
}

void humanOutput(struct humanParam *hpp, size_t size) {
    if (show_blocks)
        size = size * 512;
    
    if (size >= GIB) {
        hpp->convert = (size + HALF_GIB) / GIB;
        snprintf(hpp->unit, sizeof(hpp->unit), UNIT_GIB);
        snprintf(hpp->color, sizeof(hpp->color), RED);
    }
    else if (size >= MIB) {
        hpp->convert = (size + HALF_MIB) / MIB;
        snprintf(hpp->unit, sizeof(hpp->unit), UNIT_MIB);
        snprintf(hpp->color, sizeof(hpp->color), YELLOW);
    }
    else if (size >= KIB) {
        hpp->convert = (size + HALF_KIB) / KIB;
        snprintf(hpp->unit, sizeof(hpp->unit), UNIT_KIB);
        
    } else {
        hpp->convert = size;
    }

}

void fileData(const char *path, int dereference) {
    struct stat st;
    const char *slash = strrchr(path, '/');
    const char *fname = slash != NULL ? slash + 1 : path;

	if (dereference) {
		if (stat(path, &st) == -1) {
			perror("zulu> error");
			return;
		}
		printf("File: %s\n", fname);
		
	} else {
		char target[MAX_PATH];
		ssize_t len = readlink(path, target, sizeof(target) - 1);
	
		if (lstat(path, &st) == -1) {
		    perror("zulu> error");
			return;
		}
		if (len != -1) {
			printf("File: %s -> %s\n", fname, target);
		}
	}

    printf("Type: ");
    
    switch (st.st_mode & S_IFMT) {
        case S_IFBLK:
            printf("block device\n");
            break;
            
        case S_IFCHR:
            printf("character device\n");
            break;
            
        case S_IFDIR:
            printf("directory\n");
            break;
            
        case S_IFIFO:
            printf("FIFO/pipe\n");
            break;
            
        case S_IFLNK:
            printf("symbolic link\n");
            break;
            
        case S_IFREG:
            printf("regular file\n");
            break;
            
        case S_IFSOCK:
            printf("socket\n");
            break;
            
        default:
            printf("unknown?\n");
            break;
    }

    printf("\nDevice ID: [%llu,%llu]\n",
        (unsigned long long)major(st.st_dev), (unsigned long long)minor(st.st_dev));
    
    printf("\nLast access:        %s", ctime(&st.st_atime));
    printf("Last modification:  %s", ctime(&st.st_mtime));
    printf("Last status change: %s\n", ctime(&st.st_ctime));

    printf("Ownership:   UID=%ju   GID=%ju\n",
        (uintmax_t)st.st_uid, (uintmax_t)st.st_gid);

    printf("\nI-node: %ju\n", (uintmax_t)st.st_ino);
    printf("Mode:   %jo (octal)\n", (uintmax_t)st.st_mode);
    printf("Links:  %ju\n", (uintmax_t)st.st_nlink);

    printf("\nFile size:        %jd bytes\n",
        (intmax_t)st.st_size);
    printf("Blocks allocated: %jd\n",
        (intmax_t)st.st_blocks);
    printf("I/O block size:   %jd bytes\n",
        (intmax_t)st.st_blksize);
}

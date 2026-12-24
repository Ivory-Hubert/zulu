#include "zulu.h"
#include "colored.h"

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

void fileAudit(const char *path, int dereference) {
	struct stat st;
	const char *slash = strrchr(path, '/');
	const char *fname = slash != NULL ? slash + 1 : path;

	if (dereference) {
		if (stat(path, &st) == -1) {
			perror("zulu> error");
			return;
		}
		printf("File: %s%s%s\n", BOLD, (strcmp(fname, "") == 0) ? "/" : fname, RESET);
		
	} else {
		char target[MAX_PATH];
		ssize_t len = readlink(path, target, sizeof(target) - 1);
	
		if (lstat(path, &st) == -1) {
			perror("zulu> error");
			return;
		}
		if (len != -1) {
			target[len] = '\0';
			printf("File: %s%s%s -> %s%s%s\n", BOLD, fname, RESET, ITALIC, target, RESET);
		} else {
			printf("File: %s%s%s\n", BOLD, (strcmp(fname, "") == 0) ? "/" : fname, RESET);
		}
	}

	printf("Type: %s", ITALIC);
	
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

	printf("%s", RESET);

	printf("\nFile size:        %s%jd%s bytes\n",
		BOLD, (intmax_t)st.st_size, RESET);
	printf("Blocks allocated: %s%jd%s\n",
		BOLD, (intmax_t)st.st_blocks, RESET);
	printf("I/O block size:   %s%jd%s bytes\n",
		BOLD, (intmax_t)st.st_blksize, RESET);	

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
}

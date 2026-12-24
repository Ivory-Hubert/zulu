/* Zulu - fast & lightweight CLI for directory stats
 * Copyright (C) 2026 Ivori Huobolainen
 * Licensed under the GNU GPL v3 or later
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */

#include "zulu.h"
#include "colored.h"

volatile int no_colors   = 0;
volatile int is_piped	 = 0;
volatile int lite_mode   = 0;
volatile int list_files  = 0;
volatile int byte_list   = 0;
volatile int list_broken = 0;
volatile int show_blocks = 0;
volatile int human_sizes = 0;
volatile int si_units	 = 0;

clock_t beginning = { 0 };


int main(int argc, char **argv) {
	beginning = clock();
	char *cwd = NULL;

	if (argc < 2) {
		message(MSG_PLAIN, "'zulu --help' for usage");

		lite_mode = 1;

		cwd = getcwd(NULL, 0);
		searchDir(cwd, 0);

		free(cwd);
		return 0;
	}
	else if (strcmp(argv[1], "-H") == 0 ||
			 strcmp(argv[1], "--help") == 0) {

		stdoutUI(NULL, SHOW_HELP);
		return 0;
	}
	else if (strcmp(argv[1], "-V") == 0 ||
			 strcmp(argv[1], "--version") == 0) {

		stdoutUI(NULL, SHOW_VER);
		return 0;	
	}


	cwd = getcwd(NULL, 0);
	const char *flag = NULL;

	char *arguments[argc + 1];
	int arg_count = 0;

	
	const char *zulu_env = getenv("ZULU_NO_COLOR");
	if (zulu_env != NULL && zulu_env[0] != '\0')
		no_colors = 1;
	
	const char *color_env = getenv("NO_COLOR");
	if (color_env != NULL && color_env[0] != '\0')
		no_colors = 1;
		
	if (!isatty(STDOUT_FILENO)) {
		is_piped  = 1;
		no_colors = 1;
	}

	
	// Get global flags and then filter them out
	for (int i = 0; i < argc; i++) {
		if (strcmp(argv[i], "--color") == 0) {
			no_colors = no_colors ? 0 : 1;
		}
		else if (strcmp(argv[i], "--si") == 0) {
			si_units = 1;
			
		} else {
			arguments[arg_count] = argv[i];
			arg_count++;
		}
	}

	arguments[arg_count] = NULL;
	
	if (arg_count > 1) {
		flag = arguments[1];
	} else {
		free(cwd);
		return 0;
	}

	
	if (strcmp(flag, "-a") == 0) {
		message(MSG_PLAIN, "'%s'", cwd);
		
		lite_mode   = 1;
		show_blocks = 1;
		
		searchDir(cwd,0);
	}
	else if (strcmp(flag, "-l") == 0 ||
			 strcmp(flag, "-lh") == 0) {

		listBytes(arg_count, arguments, cwd);
	}
	else if (strcmp(flag, "-s") == 0 ||
			 strcmp(flag, "-sa") == 0) {

		summary(arg_count, arguments, cwd);
	}
	else if (strcmp(flag, "-c") == 0) {
		convert(arg_count, arguments);
	}
	else if (strcmp(flag, "-f") == 0 ||
			 strcmp(flag, "-fL") == 0) {
		auditFile(arg_count, arguments, cwd);
		
	} else {
		message(MSG_ERR, "Unknown option '%s'\nTry 'zulu --help' for usage", flag);
	}

	free(cwd);
	return 0;
}

void listBytes(int argc, char **argv, const char *cwd) {
	// zulu -l(h) [PATH]
	byte_list = 1;
	const char *path = cwd;

	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-l") == 0) {
			continue;
		}
		else if (strcmp(argv[i], "-lh") == 0 ||
				 strcmp(argv[i], "-h") == 0) {
			human_sizes = 1;
			
		} else {
			path = argv[i];
		}
	}

	searchDir(path, SHOW_LIST_UI);
}

void summary(int argc, char **argv, const char *cwd) {
	// zulu -s(a) [opts] [PATH]
	const char *path = cwd;
	int ui_mode = SHOW_SUM_UI;

	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-s") == 0) {
			continue;
		}
		else if (strcmp(argv[i], "-sa") == 0 ||
				 strcmp(argv[i], "-a") == 0) {
			show_blocks = 1;
		}
		else if (strcmp(argv[i], "--ls") == 0) {
			list_files  = 1;
			list_broken = 0;
			ui_mode = SHOW_SUM_UI;
		}
		else if (strcmp(argv[i], "--lsu") == 0) {
			list_files  = 1;
			list_broken = 0;
			human_sizes = 1;
			ui_mode = SHOW_SUM_UI;
		}
		else if (strcmp(argv[i], "--broken") == 0) {
			list_broken = 1;
			list_files  = 0;
			ui_mode = 0;
			
		} else {
			path = argv[i];
		}
	}

	if (path == NULL || strlen(path) == 0) {
		message(MSG_ERR, "No directory provided and CWD is unavailable");
		return;
	}
	
	searchDir(path, ui_mode);
}

void convert(int argc, char **argv) {
	// zulu -c <bytes>

	if (argc < 3) {
		message(MSG_ERR, "No bytes provided");
		return;
	}

	byteMath(argv[2]);
}

void auditFile(int argc, char **argv, const char *cwd) {
	// zulu -f(L) <PATH>
	char file_path[MAX_PATH] = { 0 };
	char file_name[1024]     = { 0 };
	int dereference = 0;

	for (int i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-f") == 0) {
			continue;
		}
		else if (argv[i][0] == '/') {
			if (snprintf(file_path, sizeof(file_path), "%s", argv[i])
				>= (int)sizeof(file_path)) {
			   	message(MSG_ERR, "File path too long, terminated");
				return;
			}			
		}
		else if (strcmp(argv[i], "-L") == 0 ||
				 strcmp(argv[i], "-fL") == 0) {
			dereference = 1;
			
		} else {
			snprintf(file_name, sizeof(file_name), "%s", argv[i]);
		}
	}

	if (file_path[0] == '\0' && file_name[0] == '\0') {
		message(MSG_ERR, "No file or path provided\nTry <NAME> for a file in the CWD");
		return;
	}
	
	if (file_name[0] != '\0') {
		if (snprintf(file_path, sizeof(file_path), "%s/%s", cwd, file_name)
			>= (int)sizeof(file_path)) {				
			message(MSG_ERR, "File path too long, terminated");
			return;
		}
	}
	
	fileAudit(file_path, dereference);
}

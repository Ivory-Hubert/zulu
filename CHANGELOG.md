# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)

[DA](https://github.com/Ivory-Hubert/Developer-Assistant) assures the format stays consistent.

## [0.2.2] - 2026-12-22

### Changed
- **Minor UI updates**

Changed the wording in some places and updated the help text.

- **Build process**

Made the build process more user friendly and updated the instructions in the README.

### Fixed
- **String formatting fix**

After testing on illumos it became apparent that the formatting specifiers had to be made more universal, now Zulu should compile on more Unix-like systems without errors (*and now does on illumos*).

- **Segmentation fault**

Fixed a bug where passing just `--si` or `--color` caused a seg fault, because of a missing argument count check after filtering out global switches.


## [0.2.0] - 2026-06-14

### Added
- **SI units**

Added support for SI units, for every mode that deals with units. Now the new `--si` and `--color` flags are both global, so they could be added to anything. 

- **No color**

Added a `--color` flag that overrides the env. variable color state. Also on top of bold, now there's italic styling in the colorless mode, of course not when piped.

### Changed
- **New tables**

The byte list is now the `-l` flag, and with `-lh` it will add converted units to the table. Otherwise it's still machine friendly when piped.

- **Minor changes**

The byte converter now only shows useful units together and only KiB if needed. As mentioned before supports the `--si` and `--color` flags too. Made the usage message more informative and structured. Also optimised the logic paths for reaching the usage and version messages, and the default minimal mode too.


## [0.1.2] - 2026-05-09

### Added
- **Allocated sizes**

Now there are allocated size alt. flags for every output mode. The UI also adapts accordingly.

- **No color mode**

Now Zulu checks for `NO_COLOR` and `ZULU_NO_COLOR` environment variables, so if you just hate colors or simply Zulu's colors you'll get your will. Also now the whole output is pipe/redirection friendly, in simple no color mode there's still bold text,
but when piped the text is fully ANSI code free.

### Changed
- **Unit math & display**

Changed the math engine a bit, so now for every size category (*total, biggest, smallest*) two units are always displayed. So: `GiB | MiB`, `MiB | KiB`, `KiB & bytes`, or just bytes. Also the basic no colour output will now show the second unit aswell. 

- **UI updates**

Yet again some more UI tweaking going on. I also now count the subfolders that Zulu finds and display that count along side the file count too. So now you get a good picture of a folders contents without the overhead of recursion. Also made the summary display more structured. 

### Fixed
- **Biggest/smallest**

That logic was flawed, the bug only showed up in two file directories, but luckly I found it. Code wise that fix made the whole readdir() loop cleaner too. 


## [0.1.1] - 2026-04-24

### Added
- **Byte converter**

This one is simple and effective, takes a raw byte count and converts it to KiB, MiB & GiB. Can be used with the byte list effectively too.

- **File stats**

Drop a file name from your CWD or a file path to Zulu with the `-f` flag and you get similar output to simple `stat`, Zulu just follows symlinks automatically and formats the output (*no colors*).

### Changed
- **For the machines**

Added a terminal check for byte list (`-b`) mode. If output is piped Zulu will skip any colours and formatting to provide a parser-friendly output. The header shows what directory is listed and footer shows the file count, so those can be used to seperate multiple folder lists in one file, for example.

- **List subfolders**

Now the list flag won't just list the files Zulu counts, also displays the found subdirectories, albeit greyed out to not confuse the eye. Copy that folder and dump another summary if you want.

- **UI style**

Removed the header from standard `-s`/`-p` output, it just crowds the screen. But of course if the `--ls` flag is present then the list and data are still seperated and marked with headers. Also tweaked the whitespaces a bit to make the data easier to scan, in my eyes atleast.
Also added more colors to the summary mode to eliminate the wall of cyan & white text. Then tweaked the element placement a bit.


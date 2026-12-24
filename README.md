# Zulu CLI

* **Requirements:** C compiler and an Unix-like system.

* **Versions:** in [releases](https://github.com/Ivory-Hubert/zulu/releases)

Provides quick summaries of one directory:
* biggest/smallest file
* total size of all files
* total count of files, subdirectories and symlinks
* count of broken symlinks when applicable

Allows choosing between allocated/apparent sizes and 1000 or 1024 based units.

Can make a machine friendly listing of a directory, with raw byte sizes for usage in pipelines.

Due to the lack of recursion or complex sorting/filtering does its intended job rather quickly.
There are also other quality of life features sprinkled on top, see below.


## Appearance

That's the basic output and summary in action:

![Nice CLI](docs/pics/basic_output.png)


## Features

* Lists only useful units together, depending on sizes: `GiB & MiB` | `MiB & KiB` | `KiB & bytes` | `just bytes`, *also supports SI units (powers of 1000) and allocated sizes*.
* Can list the files & subdirectories found, *always lists the biggest & smallest file*.
* Simple output mode that skips some logic, to display only total size & count, and only in the largest units needed.
* Table listing mode, optionally with converted units, *outputs in a parser-friendly format when piped*.
* Built-in byte converter, displays provided bytes in chosen units.
* Displays detailed file stats for CWD files or full paths, *can dereference symlinks with the -L flag*.
* Uses colors by default but drops them when piped, see below for more details.

**See also**:
* Some more output [screenshots](./docs/pics/README.md)
* Integration [examples](./docs/EXAMPLES.md) using piped output

> [!NOTE]
> Zulu does not report any metadata other than file size, *outside of file stat view*. Does not dive into subdirectories. Ignores non-files entirely, *still lists subdirs/symlinks*.

> [!NOTE]
> Zulu checks for `NO_COLOR` and `ZULU_NO_COLOR` environment variables on startup. Whether you don't want any colors or just no Zulu colors, you're covered. There's still some bold/italic text when not piped.


## Installation

There is a pre-built Linux binary in GitHub releases for comfort, but compliation should be trivial.

I have the `compile.sh` & `Makefile` in repo root for GCC users.

* Running `make` in repo root will try to place the binary into `~/.local/bin`, if you don't have that it will fall back to the CWD.
* Running `./compile.sh` in repo root places the binary there, then drop it into your desired directory on your system path for easy access.

---
Feedback, suggestions and complaints are always welcome.
Licensed under the terms of the GNU [General Public License version 3](https://www.gnu.org/licenses/gpl-3.0.html)

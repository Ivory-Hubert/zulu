#pragma once

#define ANSI_BOLD   "\x1b[1m"
#define ANSI_ITALIC "\x1b[3m"
#define ANSI_RESET  "\x1b[m"
#define ANSI_YELLOW "\x1b[38;5;222m"
#define ANSI_GREEN  "\x1b[38;5;78m"
#define ANSI_CYAN   "\x1b[38;5;14m"
#define ANSI_GREY   "\x1b[38;5;242m"
#define ANSI_RED    "\x1b[38;5;160m"

#define BOLD   (is_piped ? "" : ANSI_BOLD)
#define ITALIC (is_piped ? "" : ANSI_ITALIC)
#define RESET  (is_piped ? "" : ANSI_RESET)
#define YELLOW (is_piped ? "" : no_colors ? ANSI_BOLD   : ANSI_YELLOW)
#define GREEN  (is_piped ? "" : no_colors ? ANSI_BOLD   : ANSI_GREEN)
#define CYAN   (is_piped ? "" : no_colors ? ANSI_ITALIC : ANSI_CYAN)
#define GREY   (is_piped ? "" : no_colors ? ANSI_ITALIC : ANSI_GREY)
#define RED    (is_piped ? "" : no_colors ? ANSI_BOLD   : ANSI_RED)

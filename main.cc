#include <stdio.h>
#include <stdlib.h>

#include <readline/readline.h>
#include <readline/history.h>

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include "main.h"
#include <sys/ioctl.h>
#include <ncurses.h>

struct cmdmgr_t {
    std::vector<std::string> contains;
    cmdmgr_t() {
        std::string hispath;
        char const* home = std::getenv("HOME");
        if (home) {
            hispath = std::string(home) + "/.bash_history";
        } else {
            hispath = ".bash_history";
        }
        std::ifstream his_file {hispath};
        if (his_file) {
            std::string ln;
            while(std::getline(his_file, ln)) {
                DEBUG("ln=%s", ln.c_str());
                contains.push_back(ln);
            }
        } else {
            DEBUG("failed to open %s", hispath.c_str());
        }
    }
};

using fd_t = int;
size_t send2tty(char const *cmd, fd_t tty) {
    DEBUGLINE;
    for (size_t i = 0; cmd[i]; i++) {
        if (ioctl(tty, TIOCSTI, &cmd[i]) < 0) {
            ERROR("ioctl tty");
            return i;
        }
    }
    return 0;
}

fd_t get_ttyfd(char const* name) {
    if (name == NULL) {
        name = ttyname(0);
    }
    if (name == NULL) {
        ERROR("ttyname");
        return -1;
    }
    DEBUG("name = %s", name);
    fd_t ret = open(name, O_CREAT| O_RDWR, 666);
    DEBUG("ret = %d", ret);
    if (!isatty(ret)) {
        ERROR("not a tty");
        return -1;
    }
    return ret;
}

int ncurses_main_loop(cmdmgr_t& cmds) {
    int ret = 0;
    initscr();
    start_color();
    noecho();
    cbreak();

    int cmd_sz = cmds.contains.size();

    int scrLine, scrCol;
    getmaxyx(stdscr, scrLine, scrCol);
    ret = scrLine;

    for (int i =0; i < scrLine; i++) {
        mvprintw(scrLine-i, 0, "%s", cmds.contains[cmd_sz-1-i].c_str());
    }

    while(true) {
        refresh();

        int inc = 0;
        int ipt = getch();
        switch(ipt) {
        case 115:
            inc = +1;
            goto END_SWITCH;
        case 119:
            inc = -1;
            goto END_SWITCH;
        case '\n':
        goto END;
        }
END_SWITCH:
        // DEBUG("%d %d %d",0,(ret + inc), scrLine);
        if ((ret + inc) >= 0
                && (ret + inc) <= scrLine) {
            attron(A_NORMAL);
            mvprintw(ret, 0, "%s", cmds.contains[cmd_sz-1 - scrLine + ret].c_str());
            attroff(A_NORMAL);
            ret = ret + inc;
            attron(A_REVERSE);
            mvprintw(ret, 0, "%s", cmds.contains[cmd_sz-1 - scrLine + ret].c_str());
            attroff(A_REVERSE);
        }
    }
END:
    endwin();
    return cmd_sz -1 - scrLine + ret;
}

int main() {
    fd_t i = get_ttyfd(NULL);
    cmdmgr_t cmds;
    int flush = ncurses_main_loop(cmds);
    DEBUG("flush=%d", flush);
    send2tty(cmds.contains[flush].c_str(), i);
}


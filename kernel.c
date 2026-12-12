#include <stdint.h>
static int boot_ticks = 0;
static uint32_t total_ram_mb = 0;
#include <stdint.h>
#include <stddef.h>

static volatile uint16_t *const VGA = (uint16_t *)0xB8000;
static const int COLS = 80, ROWS = 25;
static int row = 0, col = 0, shift = 0;
static uint8_t color = 0x0A, prompt_col = 0x0A, text_col = 0x07;
static int k_minor = 3, pkg_ver = 10;

struct File { char name[16]; char data[128]; int used; };
static struct File fs[16];

static inline uint8_t inb(uint16_t p) { uint8_t r; __asm__ __volatile__("inb %1, %0" : "=a"(r) : "Nd"(p)); return r; }
static inline void outb(uint16_t p, uint8_t v) { __asm__ __volatile__("outb %0, %1" : : "a"(v), "Nd"(p)); }

static void update_cursor(void) {
    uint16_t pos = row * COLS + col;
    outb(0x3D4, 0x0F); outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E); outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

static void clear_screen(void) {
    for (int i = 0; i < COLS * ROWS; i++) VGA[i] = ((uint16_t)text_col << 8) | ' ';
    row = 0; col = 0; update_cursor();
}

static void scroll(void) {
    if (row < ROWS) return;
    for (int r = 1; r < ROWS; r++)
        for (int c = 0; c < COLS; c++) VGA[(r - 1) * COLS + c] = VGA[r * COLS + c];
    for (int c = 0; c < COLS; c++) VGA[(ROWS - 1) * COLS + c] = ((uint16_t)text_col << 8) | ' ';
    row = ROWS - 1;
}

static void putchar(char c) {
    if (c == '\n') { col = 0; row++; scroll(); }
    else if (c == '\b') { if (col > 0) { col--; VGA[row * COLS + col] = ((uint16_t)color << 8) | ' '; } }
    else {
        VGA[row * COLS + col] = ((uint16_t)color << 8) | (uint8_t)c;
        if (++col >= COLS) { col = 0; row++; scroll(); }
    }
    update_cursor();
}

static void print(const char *s) { for (size_t i = 0; s[i]; i++) putchar(s[i]); }
static void print_int(int n) {
    if (n == 0) { putchar('0'); return; }
    char b[16]; int i = 0;
    while (n > 0) { b[i++] = '0' + (n % 10); n /= 10; }
    while (i--) putchar(b[i]);
}

static int strcmp(const char *a, const char *b) {
    while (*a && (*a == *b)) { a++; b++; }
    return *(const unsigned char *)a - *(const unsigned char *)b;
}

static int strncmp(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i] || !a[i]) return (unsigned char)a[i] - (unsigned char)b[i];
    }
    return 0;
}

static void strcpy_s(char *dst, const char *src, int max) {
    int i = 0;
    while (src[i] && i < max - 1) { dst[i] = src[i]; i++; }
    dst[i] = '\0';
}

static void delay(int ticks) {
    for (volatile int i = 0; i < ticks * 8000000; i++) __asm__ __volatile__("nop");
}

static const char map_low[128] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0,'a','s','d','f','g','h','j','k','l',';','\'','`',
    0,'\\','z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',0
};

static const char map_high[128] = {
    0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',
    0,'A','S','D','F','G','H','J','K','L',':','"','~',
    0,'|','Z','X','C','V','B','N','M','<','>','?',0,'*',0,' ',0
};

static char get_key(void) {
    while (1) {
        boot_ticks++; if (inb(0x64) & 1) {
            uint8_t sc = inb(0x60);
            if (sc == 0x2A || sc == 0x36) { shift = 1; continue; }
            if (sc == 0xAA || sc == 0xB6) { shift = 0; continue; }
            if (sc < 128) {
                char c = shift ? map_high[sc] : map_low[sc];
                if (c) return c;
            }
        }
    }
}

static int find_file(const char *name) {
    for (int i = 0; i < 16; i++) if (fs[i].used && strcmp(fs[i].name, name) == 0) return i;
    return -1;
}

static void run_update(void) {
    color = 0x0B;
    print("[nyxpkg] Checking NyxOS repositories...\n"); delay(2);
    print("[nyxpkg] Downloading nyx-kernel-0."); print_int(k_minor + 1); print(".nyxa...\n"); delay(3);
    print("[nyxpkg] Unpacking nyx-base-utils v1."); print_int(pkg_ver + 1); print(".nyxa...\n"); delay(2);
    print("[nyxpkg] Patching kernel symbols & reloading shell...\n"); delay(2);
    k_minor++; pkg_ver++;
    color = 0x0A;
    print("Update complete! NyxKernel is now v0."); print_int(k_minor);
    print(" | NyxPkg v1."); print_int(pkg_ver); print("\n");
}

#include "neo.h"
#include "bsod.h"
static void run_cmd(const char *cmd) {
    if (strcmp(cmd, "neofetch") == 0) { run_neofetch(); return; }
    if (!cmd[0]) return;
    if (strcmp(cmd, "help") == 0) {
        print("System : help, about, sysinfo, update, color <green|cyan|amber>, clear, reboot\n");
        print("Files  : ls, touch <file>, write <file> <text>, cat <file>, rm <file>\n");
        print("Apps   : echo <text>, nyxpkg list\n");
    } else if (strcmp(cmd, "about") == 0) {
        print("NyxOS (nyx kernel v0."); print_int(k_minor); print(") - Bare-Metal x86 OS\n");
    } else if (strcmp(cmd, "sysinfo") == 0) {
        print("OS      : NyxOS v0."); print_int(k_minor); print("\n");
        print("Pkg Mgr : NyxPkg v1."); print_int(pkg_ver); print(" (.nyxa format)\n");
        print("RAM     : "); print_int(total_ram_mb); print(" MB Detected\n");
        print("Arch    : x86 32-bit Protected Mode (VGA 80x25)\n");
    } else if (strcmp(cmd, "update") == 0) {
        run_update();
    } else if (strcmp(cmd, "nyxpkg list") == 0) {
        print("Installed .nyxa packages:\n");
        print("  - nyx-kernel (v0."); print_int(k_minor); print(")\n");
        print("  - nyx-shell  (v1."); print_int(pkg_ver); print(")\n");
        print("  - nyx-ramfs  (v1.0)\n");
    } else if (strncmp(cmd, "color ", 6) == 0) {
        const char *c = cmd + 6;
        if (strcmp(c, "green") == 0) { prompt_col = 0x0A; text_col = 0x07; }
        else if (strcmp(c, "cyan") == 0) { prompt_col = 0x0B; text_col = 0x0F; }
        else if (strcmp(c, "amber") == 0) { prompt_col = 0x0E; text_col = 0x06; }
        else { print("Themes: green, cyan, amber\n"); return; }
        print("Theme updated.\n");
    } else if (strcmp(cmd, "clear") == 0) {
        clear_screen();
    } else if (strncmp(cmd, "echo ", 5) == 0) {
        print(cmd + 5); putchar('\n');
    } else if (strcmp(cmd, "ls") == 0) {
        int count = 0;
        for (int i = 0; i < 16; i++) {
            if (fs[i].used) { print(fs[i].name); print("  "); count++; }
        }
        if (!count) print("(empty directory)");
        putchar('\n');
    } else if (strncmp(cmd, "touch ", 6) == 0) {
        const char *fn = cmd + 6;
        if (!fn[0]) { print("Usage: touch <filename>\n"); return; }
        if (find_file(fn) != -1) { print("File already exists.\n"); return; }
        for (int i = 0; i < 16; i++) {
            if (!fs[i].used) {
                fs[i].used = 1; strcpy_s(fs[i].name, fn, 16); fs[i].data[0] = '\0';
                print("Created "); print(fn); putchar('\n'); return;
            }
        }
        print("Disk full (max 16 files).\n");
    } else if (strncmp(cmd, "write ", 6) == 0) {
        const char *p = cmd + 6;
        char fn[16]; int i = 0;
        while (p[i] && p[i] != ' ' && i < 15) { fn[i] = p[i]; i++; }
        fn[i] = '\0';
        if (p[i] != ' ') { print("Usage: write <file> <text>\n"); return; }
        int idx = find_file(fn);
        if (idx == -1) { print("File not found. Use 'touch <file>' first.\n"); return; }
        strcpy_s(fs[idx].data, p + i + 1, 128);
        print("Wrote to "); print(fn); putchar('\n');
    } else if (strncmp(cmd, "cat ", 4) == 0) {
        int idx = find_file(cmd + 4);
        if (idx == -1) { print("File not found.\n"); return; }
        print(fs[idx].data); putchar('\n');
    } else if (strcmp(cmd, "rm system32") == 0 || strcmp(cmd, "del system32") == 0) {
        trigger_bsod("CRITICAL_SYSTEM32_DELETED (0x00000032)", "nyx-kernel.bin -> C:\\Windows\\System32", "(Datastream would be proud.)");
    } else if (strncmp(cmd, "rm ", 3) == 0) {
        int idx = find_file(cmd + 3);
        if (idx == -1) { print("File not found.\n"); return; }
        fs[idx].used = 0; print("Deleted "); print(cmd + 3); putchar('\n');
    } else if (strcmp(cmd, "reboot") == 0) {
        outb(0x64, 0xFE);
    } else {
        print("Bad command or file name: "); print(cmd); putchar('\n');
    }
}

void kmain(uint32_t *mbi) {
    uint32_t mem_kb = mbi[1] + mbi[2];
    total_ram_mb = (mem_kb + 1024) / 1024;
    if (total_ram_mb < 8) { trigger_bsod("INSUFFICIENT_RAM_PANIC (0x00000004)", "nyx-mm.sys -> Physical Memory < 8 MB", "Minimum 8 MB RAM required to boot NyxOS!"); }
    fs[0].used = 1; strcpy_s(fs[0].name, "readme.txt", 16);
    fs[1].used = 1; strcpy_s(fs[1].name, "system32", 16); strcpy_s(fs[1].data, "[CRITICAL OS CORE] Do NOT delete this!", 128);
    strcpy_s(fs[0].data, "Welcome to NyxOS! Type 'update' to upgrade NyxPkg & Kernel.", 128);
    clear_screen();
    color = 0x0B;
    print("====================================================\n");
    print("   NyxOS v0.3 (nyx kernel) - Bare-Metal x86 Shell   \n");
    print("====================================================\n\n");
    color = text_col;
    print("Type 'help' for commands or 'update' to upgrade NyxOS.\n\n");

    char buf[128];
    while (1) {
        color = prompt_col; print("nyx@nyxos:~$ ");
        color = 0x0F;
        int len = 0;
        while (1) {
            char c = get_key();
            if (c == '\n') { putchar('\n'); buf[len] = '\0'; break; }
            else if (c == '\b') { if (len > 0) { len--; putchar('\b'); } }
            else if (len < 127) { buf[len++] = c; putchar(c); }
        }
        color = text_col;
        run_cmd(buf);
    }
}


static void run_neofetch(void) {
    color = 0x0B;
    print("                    ___   ____  \n");
    print(" _ __  _   ___  __ / _ \\ / ___| \n");
    print("| '_ \\| | | \\ \\/ /| | | |\\___ \\ \n");
    print("| | | | |_| |>  < | |_| | ___) |\n");
    print("|_| |_|\\__, /_/\\_\\ \\___/ |____/ \n");
    print("       |___/                    \n\n");
    color = 0x0A; print("nyx@nyxos\n");
    color = 0x07; print("---------\n");
    color = 0x0B; print("OS      : "); color = 0x0F; print("NyxOS v0."); print_int(k_minor); print(" (x86 Bare-Metal)\n");
    color = 0x0B; print("Kernel  : "); color = 0x0F; print("nyx-0."); print_int(k_minor); print("-generic\n");
    color = 0x0B; print("Host    : "); color = 0x0F; print("QEMU x86 Protected Mode\n");
    color = 0x0B; print("Uptime  : "); color = 0x0F; print_int((boot_ticks / 500000) + 1); print(" secs\n");
    color = 0x0B; print("Packages: "); color = 0x0F; print("3 (nyxpkg v1."); print_int(pkg_ver); print(" .nyxa)\n");
    color = 0x0B; print("Shell   : "); color = 0x0F; print("nyxsh 0."); print_int(k_minor); print("\n");
    color = 0x0B; print("Display : "); color = 0x0F; print("80x25 VGA Text Mode (16-color)\n");
    color = 0x0B; print("CPU     : "); color = 0x0F; print("i386 / x86 Freestanding\n");
    color = 0x0B; print("Memory  : "); color = 0x0F; print_int(total_ram_mb); print(" MB Physical RAM (16 KiB Kernel Stack)\n\n");
    for (uint8_t c = 0x01; c <= 0x0F; c++) { color = c; print("## "); }
    putchar('\n'); color = text_col;
}

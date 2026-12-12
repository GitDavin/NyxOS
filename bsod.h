static void trigger_bsod(const char *code, const char *mod, const char *note) {
    text_col = 0x1F;
    clear_screen();
    color = 0x1F;
    print("\n\n   :(   Your NyxOS PC ran into a problem and needs to restart.\n\n");
    print("   We're just collecting some error info, and then you can restart.\n");
    print("   "); print(note); print("\n\n");
    color = 0x1B;
    print("   Stop code: "); print(code); print("\n");
    print("   Failed module: "); print(mod); print("\n\n");
    color = 0x1E;
    print("   Press [R] to reboot NyxOS or [H] to halt the CPU...");
    while (1) {
        char k = get_key();
        if (k == 'r' || k == 'R') outb(0x64, 0xFE);
        if (k == 'h' || k == 'H') { __asm__ __volatile__("cli; hlt"); }
    }
}

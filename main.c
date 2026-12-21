#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>

PSP_MODULE_INFO("BerserkHomebrew", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define printf pspDebugScreenPrintf

int main() {
    pspDebugScreenInit();
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_ANALOG);

    const char *menu[] = {"Mulai", "Wallpaper", "Keluar"};
    const char *wallpaper[] = {
        "Malenia Fase 1",
        "Malenia Fase 2",
        "Berserk Eclipse"
    };
    int pilih = 0, jalan = 1, mode = 0, wp = 2;
    SceCtrlData pad, lama = {0};

    while (jalan) {
        sceCtrlReadBufferPositive(&pad, 1);
        int tekan = pad.Buttons & ~lama.Buttons;
        lama = pad;

        if (mode == 0) {
            if (tekan & PSP_CTRL_UP)   pilih = (pilih + 2) % 3;
            if (tekan & PSP_CTRL_DOWN) pilih = (pilih + 1) % 3;
            if (tekan & PSP_CTRL_CROSS) {
                if (pilih == 0) { mode = 1; wp = 2; }
                if (pilih == 1) { mode = 1; }
                if (pilih == 2) jalan = 0;
            }
        } else {
            if (tekan & PSP_CTRL_LEFT)  wp = (wp + 2) % 3;
            if (tekan & PSP_CTRL_RIGHT) wp = (wp + 1) % 3;
            if (tekan & PSP_CTRL_CIRCLE) mode = 0;
        }

        pspDebugScreenSetXY(0, 0);
        if (mode == 0) {
            printf("=== BERSERK HOMEBREW ===\n\n");
            for (int i = 0; i < 3; i++)
                printf("%s %s\n", i == pilih ? ">" : " ", menu[i]);
            printf("\nAtas/Bawah: pilih   Silang: OK");
        } else {
            printf("=== WALLPAPER ===\n\n");
            printf("<  %s  >\n", wallpaper[wp]);
            printf("\nKiri/Kanan: ganti   Lingkaran: balik");
        }

        sceDisplayWaitVblankStart();
    }
    sceKernelExitGame();
    return 0;
}

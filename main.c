#include <pspkernel.h>
#include <pspdebug.h>
#include <pspctrl.h>
#include <pspdisplay.h>
#include <stdlib.h>

PSP_MODULE_INFO("GameBola", 0, 1, 0);

#define print pspDebugScreenPrintf

static int px, py, cx, cy, bx, by, vx, vy, power;
static int skorKamu = 0, skorCom = 0;

static void gambar(int x, int y, const char *s) {
    pspDebugScreenSetXY(x, y);
    print("%s", s);
}

static int diGawang(int y) { return y >= 13 && y <= 20; }
static int batas(int v, int a, int b) { return v < a ? a : (v > b ? b : v); }
static int arah(int v) { return (v > 0) - (v < 0); }
static int dekat(int x, int y) { return abs(x - bx) <= 1 && abs(y - by) <= 1; }

static void lapangan(void) {
    int x, y;
    pspDebugScreenClear();
    for (x = 0; x < 68; x++) { gambar(x, 1, "-"); gambar(x, 32, "-"); }
    for (y = 2; y < 32; y++) {
        gambar(0, y, diGawang(y) ? "=" : "|");
        gambar(67, y, diGawang(y) ? "=" : "|");
    }
}

static void kickOff(void) {
    px = 20; py = 16;
    cx = 47; cy = 16;
    bx = 33; by = 16;
    vx = vy = power = 0;
    lapangan();
}

int main(void) {
    SceCtrlData pad;
    int fx = 1, fy = 0, frame = 0;

    pspDebugScreenInit();
    kickOff();

    while (1) {
        int dx = 0, dy = 0;
        sceCtrlReadBufferPositive(&pad, 1);

        /* hapus posisi lama */
        gambar(px, py, " ");
        gambar(cx, cy, " ");
        gambar(bx, by, " ");

        /* pemain */
        if (pad.Buttons & PSP_CTRL_LEFT) dx = -1;
        if (pad.Buttons & PSP_CTRL_RIGHT) dx = 1;
        if (pad.Buttons & PSP_CTRL_UP) dy = -1;
        if (pad.Buttons & PSP_CTRL_DOWN) dy = 1;
        if (dx || dy) { fx = dx; fy = dy; }
        px = batas(px + dx, 1, 66);
        py = batas(py + dy, 2, 31);

        /* komputer (lebih lambat dari pemain) */
        if (++frame % 2 == 0) {
            cx = batas(cx + arah(bx - cx), 1, 66);
            cy = batas(cy + arah(by - cy), 2, 31);
        }

        /* tendangan: tahan X untuk tendangan keras */
        if (dekat(px, py)) {
            vx = fx; vy = fy;
            power = (pad.Buttons & PSP_CTRL_CROSS) ? 30 : 6;
        } else if (dekat(cx, cy)) {
            vx = -1; vy = arah(16 - by);
            power = 8;
        }

        /* gerak bola */
        if (power > 0) {
            power--;
            if (by + vy < 2 || by + vy > 31) vy = -vy;
            if (bx + vx < 1 || bx + vx > 66) {
                if (diGawang(by)) {
                    if (vx > 0) skorKamu++; else skorCom++;
                    gambar(30, 16, "GOOOL!");
                    sceKernelDelayThread(1500000);
                    kickOff();
                    continue;
                }
                vx = -vx;
            }
            bx += vx;
            by += vy;
        }

        sceDisplayWaitVblankStart();
        gambar(px, py, "P");
        gambar(cx, cy, "C");
        gambar(bx, by, "o");
        pspDebugScreenSetXY(22, 0);
        print("KAMU %d - %d KOMPUTER", skorKamu, skorCom);
        sceKernelDelayThread(60000);
    }
    return 0;
}

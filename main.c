/*
 * PS5 AIO - first interactive menu shell.
 *
 * Uses the SDL2 payload path documented by Rufidj/ps5link-sdk.
 * This is a UI prototype only: no kernel patching, kstuff loading,
 * account activation, PSN token handling, or profile modification.
 *
 * Runtime support of the third-party SDL2 helper layer on firmware 14.42
 * has NOT been verified. See README before testing on hardware.
 */
#include "ps5sdk.h"
#include <stdio.h>
#include <string.h>

#define C_BG       PS5SDK_RGB(7, 12, 24)
#define C_PANEL    PS5SDK_RGB(14, 25, 45)
#define C_PANEL2   PS5SDK_RGB(20, 39, 67)
#define C_BLUE     PS5SDK_RGB(54, 153, 255)
#define C_CYAN     PS5SDK_RGB(93, 204, 255)
#define C_WHITE    PS5SDK_RGB(240, 246, 255)
#define C_MUTED    PS5SDK_RGB(143, 166, 195)
#define C_AMBER    PS5SDK_RGB(255, 190, 74)

static const char *menu_items[] = {
    "Dashboard",
    "Account Manager",
    "Local Profiles",
    "Official PSN Login",
    "Settings"
};
#define MENU_COUNT ((int)(sizeof(menu_items) / sizeof(menu_items[0])))

static void rect(PS5SDKVideo *v, int x, int y, int w, int h, u32 c) {
    SDL_SetRenderDrawColor(v->renderer, PS5SDK_R(c), PS5SDK_G(c), PS5SDK_B(c), 255);
    SDL_Rect r = {x, y, w, h};
    SDL_RenderFillRect(v->renderer, &r);
}

static void label(PS5SDKVideo *v, int x, int y, const char *s, u32 c) {
    ps5sdk_fb_text(v, x, y, s, c);
}

static void draw_dashboard(PS5SDKVideo *v) {
    label(v, 760, 330, "SYSTEM STATUS", C_CYAN);
    label(v, 600, 410, "AIO menu loaded", C_WHITE);
    label(v, 600, 465, "kstuff-ng: NOT CHECKED", C_AMBER);
    label(v, 600, 520, "PSN: official Sony sign-in only", C_MUTED);
    label(v, 600, 575, "No automatic kstuff loading is performed.", C_MUTED);
}

static void draw_page(PS5SDKVideo *v, int page) {
    switch (page) {
        case 0:
            draw_dashboard(v);
            break;
        case 1:
            label(v, 600, 390, "ACCOUNT MANAGER", C_CYAN);
            label(v, 600, 455, "Local account tools are not implemented yet.", C_WHITE);
            label(v, 600, 510, "No credentials or PSN tokens are read or stored.", C_MUTED);
            break;
        case 2:
            label(v, 600, 390, "LOCAL PROFILES", C_CYAN);
            label(v, 600, 455, "Profile listing and management are planned.", C_WHITE);
            label(v, 600, 510, "This build does not modify user profiles.", C_MUTED);
            break;
        case 3:
            label(v, 600, 390, "OFFICIAL PSN LOGIN", C_CYAN);
            label(v, 600, 455, "Use Settings > Users and Accounts on the PS5.", C_WHITE);
            label(v, 600, 510, "Sign in directly with Sony; this payload stores nothing.", C_MUTED);
            break;
        case 4:
            label(v, 600, 390, "SETTINGS", C_CYAN);
            label(v, 600, 455, "Firmware target: 14.42 (runtime unverified)", C_WHITE);
            label(v, 600, 510, "X: select    O: back    OPTIONS: exit", C_MUTED);
            break;
    }
}

static void draw_ui(PS5SDKVideo *v, int selected, int page, int pad_ok) {
    ps5sdk_video_clear(v, C_BG);

    /* Header */
    rect(v, 0, 0, 1920, 118, C_PANEL);
    rect(v, 0, 114, 1920, 4, C_BLUE);
    label(v, 76, 35, "PS5 AIO", C_CYAN);
    label(v, 76, 76, "PAYLOAD CONTROL CENTER", C_MUTED);
    label(v, 1610, 50, "FIRMWARE 14.42", C_WHITE);

    /* Sidebar */
    rect(v, 48, 160, 440, 820, C_PANEL);
    label(v, 82, 195, "MAIN MENU", C_MUTED);

    for (int i = 0; i < MENU_COUNT; i++) {
        int y = 250 + i * 112;
        if (i == selected) {
            rect(v, 68, y - 16, 400, 82, C_PANEL2);
            rect(v, 68, y - 16, 6, 82, C_BLUE);
        }
        label(v, 104, y + 8, menu_items[i], i == selected ? C_WHITE : C_MUTED);
    }

    /* Main content panel */
    rect(v, 530, 160, 1342, 820, C_PANEL);
    draw_page(v, page);

    /* Footer */
    rect(v, 48, 1000, 1824, 48, C_PANEL);
    label(v, 76, 1012, "D-PAD: NAVIGATE     X: SELECT     O: BACK     OPTIONS: EXIT", C_MUTED);
    label(v, 1490, 1012, pad_ok ? "DUALSENSE: CONNECTED" : "DUALSENSE: NOT DETECTED", pad_ok ? C_CYAN : C_AMBER);

    ps5sdk_video_flip(v);
}

int SDL_main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    PS5SDKVideo video;
    if (ps5sdk_video_init(&video, 0) != 0) {
        ps5sdk_notify("PS5 AIO: video initialization failed");
        return 1;
    }

    PS5SDKPad pad = ps5sdk_pad_create();
    int selected = 0;
    int page = 0;
    int running = 1;
    int prev_up = 0, prev_down = 0, prev_cross = 0, prev_circle = 0, prev_options = 0;

    while (running) {
        SDL_PumpEvents();
        ps5sdk_pad_update(&pad);

        int up = ps5sdk_pad_pressed(&pad, PS5SDK_BTN_UP);
        int down = ps5sdk_pad_pressed(&pad, PS5SDK_BTN_DOWN);
        int cross = ps5sdk_pad_pressed(&pad, PS5SDK_BTN_CROSS);
        int circle = ps5sdk_pad_pressed(&pad, PS5SDK_BTN_CIRCLE);
        int options = ps5sdk_pad_pressed(&pad, PS5SDK_BTN_OPTIONS);

        if (up && !prev_up) selected = (selected + MENU_COUNT - 1) % MENU_COUNT;
        if (down && !prev_down) selected = (selected + 1) % MENU_COUNT;
        if (cross && !prev_cross) page = selected;
        if (circle && !prev_circle) page = 0;
        if (options && !prev_options) running = 0;

        prev_up = up;
        prev_down = down;
        prev_cross = cross;
        prev_circle = circle;
        prev_options = options;

        draw_ui(&video, selected, page, pad.ctrl != NULL);
        ps5sdk_sleep_ms(16);
    }

    ps5sdk_pad_close(&pad);
    ps5sdk_video_close(&video);
    return 0;
}

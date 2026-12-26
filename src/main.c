/*
 * PS5-AIO-Activator starter payload.
 *
 * This is only a build/loader smoke test. It displays a console notification;
 * it is NOT the finished AIO interface and does not load kstuff or modify
 * PSN/account authentication.
 *
 * Notification structure and syscall declaration follow the public
 * ps5-payload-dev/sdk hello_world sample (GPL-3.0).
 */
#include <stdio.h>
#include <string.h>
#include <stddef.h>

typedef struct notify_request {
    char useless1[45];
    char message[3075];
} notify_request_t;

int sceKernelSendNotificationRequest(int, notify_request_t *, size_t, int);

int main(void) {
    notify_request_t req;
    memset(&req, 0, sizeof(req));
    strncpy(req.message,
            "PS5 AIO Activator starter: ELF loaded successfully.",
            sizeof(req.message) - 1);

    return sceKernelSendNotificationRequest(0, &req, sizeof(req), 0);
}

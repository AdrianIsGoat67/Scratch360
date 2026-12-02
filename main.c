// Scratch360 - stage 0: build pipeline test
// Proves that GitHub can build this project and that it runs on the console.
// Shows a text screen and reacts to controller buttons.

#include <stdio.h>
#include <stdlib.h>
#include <xenos/xenos.h>
#include <console/console.h>
#include <usb/usbmain.h>
#include <input/input.h>
#include <xenon_smc/xenon_smc.h>

int main(void)
{
    struct controller_data_s ctrl;
    struct controller_data_s old;
    int frames = 0;

    xenos_init(VIDEO_MODE_AUTO);
    console_init();
    usb_init();
    usb_do_poll();

    printf("Scratch360 - stage 0 (build test)\n");
    printf("---------------------------------\n");
    printf("If you can read this, the build works.\n\n");
    printf("Press buttons on controller 1:\n");
    printf("  A / B / X / Y, D-pad, Start, Back, LB, RB\n\n");

    old = ctrl = (struct controller_data_s){0};

    while (1) {
        usb_do_poll();
        get_controller_data(&ctrl, 0);

        if (ctrl.a && !old.a) printf("A pressed\n");
        if (ctrl.b && !old.b) printf("B pressed\n");
        if (ctrl.x && !old.x) printf("X pressed\n");
        if (ctrl.y && !old.y) printf("Y pressed\n");
        if (ctrl.up && !old.up) printf("D-pad up\n");
        if (ctrl.down && !old.down) printf("D-pad down\n");
        if (ctrl.left && !old.left) printf("D-pad left\n");
        if (ctrl.right && !old.right) printf("D-pad right\n");
        if (ctrl.start && !old.start) printf("Start pressed\n");
        if (ctrl.back && !old.back) printf("Back pressed\n");
        if (ctrl.lb && !old.lb) printf("LB pressed\n");
        if (ctrl.rb && !old.rb) printf("RB pressed\n");

        old = ctrl;
        frames++;
    }

    return 0;
}

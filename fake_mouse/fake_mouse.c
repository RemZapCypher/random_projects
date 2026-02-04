#include <linux/input-event-codes.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include <libevdev-1.0/libevdev/libevdev.h>
#include <libevdev-1.0/libevdev/libevdev-uinput.h>

int main()
{
    // Create a fake mouse device
    struct libevdev *dev = libevdev_new();
    struct libevdev_uinput *uidev = NULL;
    libevdev_set_name(dev, "USB HirschDaniel Fake Mouse");

    // Define what the mouse is capable of
    libevdev_enable_event_type(dev, EV_REL);
    libevdev_enable_event_code(dev, EV_REL, REL_X, NULL);
    libevdev_enable_event_code(dev, EV_REL, REL_Y, NULL);

    libevdev_enable_event_type(dev, EV_KEY);
    libevdev_enable_event_code(dev, EV_KEY, BTN_LEFT, NULL);

    libevdev_enable_event_type(dev, EV_SYN);
    libevdev_enable_event_code(dev, EV_SYN, SYN_REPORT, NULL);

    int code = libevdev_uinput_create_from_device(dev, LIBEVDEV_UINPUT_OPEN_MANAGED, &uidev);

    if(code != 0){
        perror("Error");
        return -1;
    }

    srand(time(NULL));
    // Fire fake mouse events
    while(1)
    {
        usleep(50000);
        int amplitude = rand() % 41 - 20; // Number between -20 and 20
        int direction = rand() % 2 == 0? REL_X: REL_Y;
        printf("Wiggle a=%d, d=%d\n", amplitude, direction);
        libevdev_uinput_write_event(uidev, EV_REL, direction, amplitude);
        libevdev_uinput_write_event(uidev, EV_SYN, SYN_REPORT, 0);
    }

}

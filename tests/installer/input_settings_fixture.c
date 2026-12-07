#include "input_settings.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>

int __wrap_SDL_ShowMessageBox(const SDL_MessageBoxData *box, int *button)
{
    static unsigned step;
    static const int clicks[] = {0, 1, 4};
    if (getenv("JA2N_TEST_CANCEL_INPUT")) {
        *button = -1;
        return 0;
    }
    if (step >= sizeof(clicks) / sizeof(clicks[0]) || box->numbuttons != 6 ||
        strcmp(box->buttons[0].text, step ? "pad [on]" : "pad [off]") ||
        strcmp(box->buttons[1].text, step == 2 ? "touch [on]" : "touch [off]") ||
        strcmp(box->buttons[2].text, "mouse [off]") ||
        strcmp(box->buttons[3].text, "keyboard [on]")) {
        SDL_SetError("unexpected input device selection");
        return -1;
    }
    *button = clicks[step++];
    return 0;
}

int main(int argc, char **argv)
{
    return ja2n_input_settings("Ja2.ini", argc - 1, argv + 1);
}

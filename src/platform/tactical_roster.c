#include "tactical_roster.h"

#include <string.h>

bool ja2_tactical_compose_roster(const uint16_t *source, int source_width, int source_height,
                                 int source_slots, uint16_t *wide, size_t stride, int width, int slots)
{
    const bool compact = source_width == JA2_COMPACT_ROSTER_WIDTH;
    if (!source || !wide || (width != 800 && width != 1024) ||
        (slots != 6 && slots != 8 && slots != 10) || (width == 800 && slots == 10) ||
        (source_slots != 6 && source_slots != 8) || source_slots > slots ||
        (source_width != width && !compact) || (compact && source_slots != 6) ||
        (source_height != JA2_WIDE_ROSTER_HEIGHT && (!compact || source_height != JA2_SHORT_ROSTER_HEIGHT)) ||
        stride < (size_t)width || stride > SIZE_MAX / JA2_WIDE_ROSTER_HEIGHT)
        return false;

    enum { slot_pitch = JA2_ROSTER_SLOT_PITCH, original_slots_end = JA2_ROSTER_LEFT_EDGE + 6 * slot_pitch,
        donor_slot_x = original_slots_end - 5 * slot_pitch };
    const int source_slots_end = original_slots_end + (source_slots - 6) * slot_pitch;
    const int slots_end = original_slots_end + (slots - 6) * slot_pitch;
    // At 800 pixels, the eighth column replaces five border pixels at the
    // console's left edge. The console controls start seven pixels into it.
    const int console_start = width - JA2_ROSTER_CONTROL_WIDTH;
    const int console_destination = slots_end > console_start ? slots_end : console_start;
    for (int y = 0; y < JA2_WIDE_ROSTER_HEIGHT; ++y) {
        uint16_t *row = wide + (size_t)y * stride;
        if (y >= source_height) {
            memset(row, 0, (size_t)width * sizeof(*row));
            continue;
        }
        const uint16_t *original = source + y * source_width;
        if (compact) {
            memset(row, 0, (size_t)width * sizeof(*row));
            memcpy(row, original, (size_t)source_slots_end * sizeof(*row));
            memcpy(row + console_destination, original + (console_destination - width + source_width),
                   (size_t)(width - console_destination) * sizeof(*row));
        } else {
            memcpy(row, original, (size_t)width * sizeof(*row));
        }
        for (int x = source_slots_end; x < slots_end; x += slot_pitch)
            memcpy(row + x, original + donor_slot_x, slot_pitch * sizeof(*row));
    }
    return true;
}

void ja2_tactical_clear_roster_button_key(uint16_t *raster, int width, uint16_t color)
{
    const int left = width - 133;
    enum { button_size = 27, button_pitch = 36 };
    for (int top = 9; top <= 81; top += button_pitch) {
        int matching = 0;
        for (int y = top; y < top + button_size; ++y)
            for (int x = left; x < left + button_size; ++x)
                matching += raster[y * width + x] == color;
        if (matching != button_size * button_size)
            continue;
        // A solid key-color rectangle is a button placeholder. Its left
        // edge extends two pixels outside the live button's hit rectangle.
        for (int y = top; y < top + button_size; ++y) {
            uint16_t *row = raster + y * width;
            for (int x = left; x < left + button_size; ++x)
                row[x] = row[left - 1];
        }
    }
}

#include <pksm.h>
/*
*   Invisible Marley fix
*   Small fix for Victory Road Marley flag if your game crashes trying to get to Shaymin in Platinum
*/

int main(int argc, char **argv)
{
    unsigned char version = *argv[0];
    int gbo, flag_base, work_base;
    int hide_byte, hide_bit, done_byte, done_bit;

    if (version != 12)
    {
        gui_warn("This script only works\non Pokemon Platinum.");
        return 1;
    }

    gbo = sav_gbo();
    flag_base = 0xFEC; // Flag field start
    work_base = 0xDAC; // Event variables start

    hide_byte = flag_base + (486 >> 3); // Byte at 0x1028 holding Flag 486
    hide_bit = 486 & 7; // Bit 6 (Flag 486)
    done_byte = flag_base + (230 >> 3); // Marley escort completed holding Flag 230
    done_bit = 230 & 7; // Bit 6 (Flag 230)

    // Marley isn't hidden or Victory Road escort is already completed.
    if (!sav_get_bit(gbo, hide_byte, hide_bit) || sav_get_bit(gbo, done_byte, done_bit)) return 0;
    
    if (!gui_choice("Make Marley visible in\nVictory Road again?")) return 0;
    
    sav_set_bit(0, gbo, hide_byte, hide_bit); // Unhides Marley
    sav_set_short(0, gbo, work_base + (144 * 2)); // Sets escort var to Not Activated


    return 0;
}

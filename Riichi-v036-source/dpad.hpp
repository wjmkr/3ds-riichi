#pragma once
// Wii_U_+Control_Pad.svg rendered at 288 px and downsampled to 18 px.
extern "C" const unsigned char directionPad[18*18*4];
asm(".pushsection .rodata\n.balign 4\n.global directionPad\ndirectionPad:\n"
    ".incbin \"dpad.rgba\"\n.popsection\n");

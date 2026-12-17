#include "sdkconfig.h"
.section .rodata.lab4,"a"
.balign 4
.global _binary_screens_bin_start, _binary_screens_bin_end
_binary_screens_bin_start:
#ifdef LAB4_OLED
.incbin "src/oled.bin"
#else
.incbin "src/screens.bin"
#endif
_binary_screens_bin_end:
.balign 4
.global _binary_sounds_bin_start, _binary_sounds_bin_end
_binary_sounds_bin_start:
.incbin "src/sounds.bin"
_binary_sounds_bin_end:

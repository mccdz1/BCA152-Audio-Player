.section .rodata.lab4,"a"
.balign 4
.global _binary_sounds_bin_start, _binary_sounds_bin_end
_binary_sounds_bin_start:
.incbin "src/sounds.bin"
_binary_sounds_bin_end:

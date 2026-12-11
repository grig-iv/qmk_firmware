kb := "crkbd"
km := "grig-iv"

# Build and flash one half; put that half in bootloader mode when prompted.
flash:
    qmk flash -kb {{kb}} -km {{km}}

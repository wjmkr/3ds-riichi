DK := $(DEVKITPRO)/devkitARM
CT := $(DEVKITPRO)/libctru
Riichi.3dsx: main.cpp desk.hpp paint.hpp gamefont.hpp table.hpp wireless.hpp score.hpp localize.hpp latin.h v037_art.h tiles.hpp tiles.rgba buttons.hpp buttons.rgba art.h sound.hpp voices.h
	$(DK)/bin/arm-none-eabi-g++ -std=c++17 -O2 -D__3DS__ -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -fno-exceptions -fno-rtti -I$(CT)/include -specs=3dsx.specs main.cpp -L$(CT)/lib -lctru -lm -o Riichi.elf
	$(DEVKITPRO)/tools/bin/3dsxtool Riichi.elf $@


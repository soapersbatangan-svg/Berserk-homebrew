TARGET = BerserkHomebrew
OBJS = main.o
PSP_EBOOT_TITLE = Berserk Homebrew
PSP_EBOOT_ICON = ICON0.png
PSP_EBOOT_PIC1 = PIC1.png
BUILD_PRX = 1
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak

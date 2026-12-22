TITLE       := SALAYTA PS4 TOOLKIT
VERSION     := 01.00
TITLE_ID    := SLAY00001
CONTENT_ID  := IV0000-SLAY00001_00-SALAYTATOOLKIT00

TOOLCHAIN   := $(OO_PS4_TOOLCHAIN)
PKGDIR      := $(TOOLCHAIN)/bin/linux
CC          := clang
CXX         := clang++
LD          := ld.lld
SRC         := src
BUILD       := build
CFILES      := $(wildcard $(SRC)/*.c)
CPPFILES    := $(wildcard $(SRC)/*.cpp)
OBJS        := $(patsubst $(SRC)/%.c,$(BUILD)/%.o,$(CFILES)) $(patsubst $(SRC)/%.cpp,$(BUILD)/%.o,$(CPPFILES))
LIBS        := -lc -lkernel -lc++ -lSceUserService -lSceVideoOut -lSceAudioOut -lScePad -lSceSysmodule -lSDL2
CFLAGS      := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -c -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include
CXXFLAGS    := $(CFLAGS) -isystem $(TOOLCHAIN)/include/c++/v1
LDFLAGS     := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x --eh-frame-hdr -L$(TOOLCHAIN)/lib $(LIBS) $(TOOLCHAIN)/lib/crt1.o

all: $(CONTENT_ID).pkg
$(BUILD):
	mkdir -p $(BUILD)
$(BUILD)/%.o: $(SRC)/%.c | $(BUILD)
	$(CC) $(CFLAGS) -o $@ $<
$(BUILD)/%.o: $(SRC)/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -o $@ $<
eboot.bin: $(OBJS)
	$(LD) $(OBJS) -o $(BUILD)/salayta.elf $(LDFLAGS)
	$(PKGDIR)/create-fself -in=$(BUILD)/salayta.elf -out=$(BUILD)/salayta.oelf --eboot "eboot.bin" --paid 0x3800000000000011
sce_sys/param.sfo: Makefile
	$(PKGDIR)/PkgTool.Core sfo_new $@
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ APP_TYPE --type Integer --maxsize 4 --value 1
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ APP_VER --type Utf8 --maxsize 8 --value '$(VERSION)'
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ ATTRIBUTE --type Integer --maxsize 4 --value 0
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ CATEGORY --type Utf8 --maxsize 4 --value 'gd'
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ CONTENT_ID --type Utf8 --maxsize 48 --value '$(CONTENT_ID)'
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ DOWNLOAD_DATA_SIZE --type Integer --maxsize 4 --value 0
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ SYSTEM_VER --type Integer --maxsize 4 --value 0
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ TITLE --type Utf8 --maxsize 128 --value '$(TITLE)'
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ TITLE_ID --type Utf8 --maxsize 12 --value '$(TITLE_ID)'
	$(PKGDIR)/PkgTool.Core sfo_setentry $@ VERSION --type Utf8 --maxsize 8 --value '$(VERSION)'
pkg.gp4: eboot.bin sce_sys/param.sfo sce_sys/icon0.png sce_sys/about/right.sprx
	$(PKGDIR)/create-gp4 -out $@ --content-id=$(CONTENT_ID) --files "$^"
$(CONTENT_ID).pkg: pkg.gp4
	$(PKGDIR)/PkgTool.Core pkg_build $< .
clean:
	rm -rf $(BUILD) eboot.bin pkg.gp4 sce_sys/param.sfo *.pkg
.PHONY: all clean

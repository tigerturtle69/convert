# NumPlay for 3DS: builds NumPlay as ONE app with every game in it (numplay.cia / .3dsx), and each of NumPlay's big
# games again as an app of its own (<game>.cia / .3dsx): either the one, or just the ones you want.
#
# Needs: devkitPro with devkitARM + libctru (pacman -S 3ds-dev), plus python3, Pillow and node (npx, for the
# official eadk.h), and for the CIAs: makerom and bannertool on your PATH.
#
#   make NUMPLAY=../NumPlay-main all           everything
#   make NUMPLAY=../NumPlay-main 3dsx          just NumPlay's .3dsx (quickest to iterate on)
#   make NUMPLAY=../NumPlay-main celeste       one big game (hollowknight celeste championisland finalearth2 numpowder)
#   make dist BASE_URL=https://host/path       gather every .cia/.3dsx into dist/ and make a QR code per .cia
#   make host                                  headless PC build of the launcher (no 3DS tools needed)

ifeq ($(strip $(DEVKITPRO)),)
DEVKITPRO := /opt/devkitpro
endif
DEVKITARM ?= $(DEVKITPRO)/devkitARM
export PATH := $(DEVKITARM)/bin:$(DEVKITPRO)/tools/bin:$(PATH)

NUMPLAY ?= ../NumPlay-main
B       := build
OUT     := $(B)/3ds
NAME    := numplay
LITE    := numplay-lite
TITLE   := NumPlay
DESC    := NumWorks games on 3DS
AUTHOR  := NumPlay (port)
DIST    ?= dist

ARCH    := -march=armv6k -mtune=mpcore -mfpu=vfp -mfloat-abi=hard -mtp=soft
LIBCTRU := $(DEVKITPRO)/libctru

# NumPlay's big standalone games: each is an app of its own on a calculator. Add one: a line here, an entry in
# tools/build_big.py, and its folder in 3ds/ (tools/make_assets.py, tools/make_rsf.py).
BIG := hollowknight celeste championisland finalearth2 numpowder \
  undertale subway fnaf doom isaac hillclimb pvz sonic cookieclicker leveldevil jetpackjoyride stickmanhook \
  donkeykong dune monkeymart tombofthemask uno fnf polytrack \
  mahjong paperclips badtime rider snowrider templerun fnaf2 famidash \
  deltarune fnaf3 fnaf4 fnafworld clashroyale catninja kingdomrush mrbullet motox3m amongus imposter fourplayer circloo \
  doodlejump flappydunk
TITLE_hollowknight   := Hollow Knight
DESC_hollowknight    := Hollow Knight for NumWorks, on 3DS
TITLE_celeste        := Celeste
DESC_celeste         := Celeste for NumWorks, on 3DS
TITLE_championisland := Champion Island Games
DESC_championisland  := Champion Island Games for NumWorks, on 3DS
TITLE_finalearth2    := The Final Earth 2
DESC_finalearth2     := The Final Earth 2 for NumWorks, on 3DS
TITLE_numpowder      := NumPowder
DESC_numpowder       := NumPowder for NumWorks, on 3DS
TITLE_undertale       := Undertale
DESC_undertale        := Undertale for NumWorks, on 3DS
TITLE_subway          := Subway Surfers
DESC_subway           := Subway Surfers for NumWorks, on 3DS
TITLE_fnaf            := Five Nights at Freddy's
DESC_fnaf             := Five Nights at Freddy's for NumWorks, on 3DS
TITLE_doom            := Doom
DESC_doom             := Doom for NumWorks, on 3DS
TITLE_isaac           := The Binding of Isaac
DESC_isaac            := The Binding of Isaac for NumWorks, on 3DS
TITLE_hillclimb       := Hill Climb Racing
DESC_hillclimb        := Hill Climb Racing for NumWorks, on 3DS
TITLE_pvz             := Plants vs. Zombies
DESC_pvz              := Plants vs. Zombies for NumWorks, on 3DS
TITLE_sonic           := Sonic the Hedgehog
DESC_sonic            := Sonic the Hedgehog for NumWorks, on 3DS
TITLE_cookieclicker   := Cookie Clicker
DESC_cookieclicker    := Cookie Clicker for NumWorks, on 3DS
TITLE_leveldevil      := Level Devil
DESC_leveldevil       := Level Devil for NumWorks, on 3DS
TITLE_jetpackjoyride  := Jetpack Joyride
DESC_jetpackjoyride   := Jetpack Joyride for NumWorks, on 3DS
TITLE_stickmanhook    := Stickman Hook
DESC_stickmanhook     := Stickman Hook for NumWorks, on 3DS
TITLE_donkeykong      := Donkey Kong
DESC_donkeykong       := Donkey Kong for NumWorks, on 3DS
TITLE_dune            := Dune
DESC_dune             := Dune for NumWorks, on 3DS
TITLE_monkeymart      := Monkey Mart
DESC_monkeymart       := Monkey Mart for NumWorks, on 3DS
TITLE_tombofthemask   := Tomb of the Mask
DESC_tombofthemask    := Tomb of the Mask for NumWorks, on 3DS
TITLE_uno             := Uno
DESC_uno              := Uno for NumWorks, on 3DS
TITLE_fnf             := Friday Night Funkin'
DESC_fnf              := Friday Night Funkin' for NumWorks, on 3DS
TITLE_polytrack       := Poly Track
DESC_polytrack        := Poly Track for NumWorks, on 3DS
TITLE_mahjong         := Mahjong
DESC_mahjong          := Mahjong for NumWorks, on 3DS
TITLE_paperclips      := Paperclips
DESC_paperclips       := Paperclips for NumWorks, on 3DS
TITLE_badtime         := Bad Time
DESC_badtime          := Bad Time for NumWorks, on 3DS
TITLE_rider           := Rider
DESC_rider            := Rider for NumWorks, on 3DS
TITLE_snowrider       := Snow Rider
DESC_snowrider        := Snow Rider for NumWorks, on 3DS
TITLE_templerun       := Temple Run
DESC_templerun        := Temple Run for NumWorks, on 3DS
TITLE_fnaf2           := Five Nights at Freddy's 2
DESC_fnaf2            := Five Nights at Freddy's 2 for NumWorks, on 3DS
TITLE_famidash        := Famidash
DESC_famidash         := Famidash for NumWorks, on 3DS
TITLE_deltarune       := Deltarune
DESC_deltarune        := Deltarune for NumWorks, on 3DS
TITLE_fnaf3           := Five Nights at Freddy's 3
DESC_fnaf3            := Five Nights at Freddy's 3 for NumWorks, on 3DS
TITLE_fnaf4           := Five Nights at Freddy's 4
DESC_fnaf4            := Five Nights at Freddy's 4 for NumWorks, on 3DS
TITLE_fnafworld       := FNaF World
DESC_fnafworld        := FNaF World for NumWorks, on 3DS
TITLE_clashroyale     := Clash Royale
DESC_clashroyale      := Clash Royale for NumWorks, on 3DS
TITLE_catninja        := Cat Ninja
DESC_catninja         := Cat Ninja for NumWorks, on 3DS
TITLE_kingdomrush     := Kingdom Rush
DESC_kingdomrush      := Kingdom Rush for NumWorks, on 3DS
TITLE_mrbullet        := Mr Bullet
DESC_mrbullet         := Mr Bullet for NumWorks, on 3DS
TITLE_motox3m         := Moto X3M
DESC_motox3m          := Moto X3M for NumWorks, on 3DS
TITLE_amongus         := Among Us
DESC_amongus          := Among Us for NumWorks, on 3DS
TITLE_imposter        := Imposter
DESC_imposter         := Imposter for NumWorks, on 3DS
TITLE_fourplayer      := Four Player
DESC_fourplayer       := Four Player for NumWorks, on 3DS
TITLE_circloo         := Circloo
DESC_circloo          := Circloo for NumWorks, on 3DS
TITLE_doodlejump      := Doodle Jump
DESC_doodlejump       := Doodle Jump for NumWorks, on 3DS
TITLE_flappydunk      := Flappy Dunk
DESC_flappydunk       := Flappy Dunk for NumWorks, on 3DS

.PHONY: all 3dsx cia big lite host clean assets qr dist hk
all: 3dsx cia big lite
3dsx: $(OUT)/$(NAME).3dsx
cia: $(OUT)/$(NAME).cia
lite: $(B)/lite/$(LITE).3dsx $(B)/lite/$(LITE).cia
big: $(BIG)
hk: hollowknight

# ---- the NumPlay launcher, twice (see tools/build_native.py):
#   numplay       the launcher, its small games AND every big app, as one program. The big apps are built on their own
#                 first (below): each is also an app of its own, and the objects of that build are the ones that go in
#                 here, as modules (tools/np_modules.py). Very big (about 58 MB): a New 3DS.
#   numplay-lite  the launcher and its small games only: a few MB, like NumPlay was before the big apps joined it.
# $(1) name, $(2) output folder, $(3) folder of its icon, banner, audio and RSF, $(4) title, $(5) description,
# $(6) arguments for build_native.py, $(7) what must be built first
define LAUNCHER
$(2)/numplay_objs.txt: $$(wildcard port/*.c port/*.h tools/build_native.py tools/np_patches.py tools/np_modules.py) $(7)
	NP_CPPFLAGS="-I$(LIBCTRU)/include" CROSS=arm-none-eabi- \
	  python3 tools/build_native.py --numplay $(NUMPLAY) --target 3ds --out $(2) --opt "-O2 -g" $(6)
$(2)/$(1).elf: $(2)/numplay_objs.txt
	$$(shell if [ -s $(2)/link_cxx ]; then echo arm-none-eabi-g++; else echo arm-none-eabi-gcc; fi) $(ARCH) -specs=3dsx.specs -Wl,--gc-sections -g \
	  -o $$@ @$(2)/numplay_objs.txt -L$(LIBCTRU)/lib -lctru -lm
$(2)/$(1).smdh: $(3)/icon.png
	mkdir -p $(2)
	smdhtool --create "$(4)" "$(5)" "$(AUTHOR)" $(3)/icon.png $$@
$(2)/$(1).3dsx: $(2)/$(1).elf $(2)/$(1).smdh
	3dsxtool $$< $$@ --smdh=$(2)/$(1).smdh
$(2)/banner.bnr: $(3)/banner.png $(3)/audio.wav
	mkdir -p $(2)
	bannertool makebanner -i $(3)/banner.png -a $(3)/audio.wav -o $$@
$(2)/icon.icn: $(3)/icon.png
	mkdir -p $(2)
	bannertool makesmdh -i $(3)/icon.png -s "$(4)" -l "$(5)" -p "$(AUTHOR)" -o $$@
$(2)/$(1).cia: $(2)/$(1).elf $(2)/banner.bnr $(2)/icon.icn $(3)/app.rsf
	makerom -f cia -o $$@ -elf $(2)/$(1).elf -rsf $(3)/app.rsf \
	  -icon $(2)/icon.icn -banner $(2)/banner.bnr -exefslogo -target t
endef
$(eval $(call LAUNCHER,$(NAME),$(OUT),3ds,$(TITLE),$(DESC),--big "$(BIG)" --bigdir $(B),$(foreach g,$(BIG),$(B)/$(g)/numplay_objs.txt)))
$(eval $(call LAUNCHER,$(LITE),$(B)/lite,3ds/lite,NumPlay Lite,NumPlay's small games on 3DS,,))

# ---- the big games: the same rules for each one in $(BIG) (tools/build_big.py)
define BIGGAME
.PHONY: $(1)
$(1): $(B)/$(1)/$(1).3dsx $(B)/$(1)/$(1).cia
$(B)/$(1)/numplay_objs.txt: $$(wildcard port/*.c port/*.h tools/build_big.py tools/np_patches.py)
	NP_CPPFLAGS="-I$(LIBCTRU)/include" CROSS=arm-none-eabi- \
	  python3 tools/build_big.py --game $(1) --numplay $(NUMPLAY) --target 3ds --out $(B)/$(1) --opt=-O2
$(B)/$(1)/$(1).elf: $(B)/$(1)/numplay_objs.txt
	$$(shell if [ -s $(B)/$(1)/link_cxx ]; then echo arm-none-eabi-g++; else echo arm-none-eabi-gcc; fi) $(ARCH) -specs=3dsx.specs -Wl,--gc-sections -g \
	  -o $$@ @$(B)/$(1)/numplay_objs.txt -L$(LIBCTRU)/lib -lctru -lm
$(B)/$(1)/$(1).smdh: 3ds/$(1)/icon.png
	mkdir -p $(B)/$(1)
	smdhtool --create "$(TITLE_$(1))" "$(DESC_$(1))" "$(AUTHOR)" 3ds/$(1)/icon.png $$@
$(B)/$(1)/$(1).3dsx: $(B)/$(1)/$(1).elf $(B)/$(1)/$(1).smdh
	3dsxtool $$< $$@ --smdh=$(B)/$(1)/$(1).smdh
$(B)/$(1)/banner.bnr: 3ds/$(1)/banner.png 3ds/$(1)/audio.wav
	mkdir -p $(B)/$(1)
	bannertool makebanner -i 3ds/$(1)/banner.png -a 3ds/$(1)/audio.wav -o $$@
$(B)/$(1)/icon.icn: 3ds/$(1)/icon.png
	mkdir -p $(B)/$(1)
	bannertool makesmdh -i 3ds/$(1)/icon.png -s "$(TITLE_$(1))" -l "$(DESC_$(1))" -p "$(AUTHOR)" -o $$@
$(B)/$(1)/$(1).cia: $(B)/$(1)/$(1).elf $(B)/$(1)/banner.bnr $(B)/$(1)/icon.icn 3ds/$(1)/app.rsf
	makerom -f cia -o $$@ -elf $(B)/$(1)/$(1).elf -rsf 3ds/$(1)/app.rsf \
	  -icon $(B)/$(1)/icon.icn -banner $(B)/$(1)/banner.bnr -exefslogo -target t
endef
$(foreach g,$(BIG),$(eval $(call BIGGAME,$(g))))

# ---- whatever was built, in one folder, with a QR code that installs each .cia through FBI (skips what failed)
#   make dist BASE_URL=https://github.com/<user>/<repo>/releases/download/latest [DIST=dir]
dist:
	mkdir -p "$(DIST)"
	for g in $(NAME) $(LITE) $(BIG); do \
	  d=$(B)/$$g; if [ "$$g" = "$(NAME)" ]; then d=$(OUT); fi; if [ "$$g" = "$(LITE)" ]; then d=$(B)/lite; fi; \
	  for e in cia 3dsx; do if [ -f "$$d/$$g.$$e" ]; then cp "$$d/$$g.$$e" "$(DIST)/"; fi; done; \
	  if [ -f "$$d/$$g.cia" ] && [ -n "$(BASE_URL)" ]; then \
	    python3 tools/make_qr.py "$(BASE_URL)/$$g.cia" "$(DIST)/$$g-qr.png"; fi; \
	  if [ ! -f "$$d/$$g.cia" ]; then echo "dist: $$g was not built, skipped"; fi; \
	done

#   make qr URL=https://host/numplay.cia OUT=numplay-qr.png     (one QR code)
qr:
	python3 tools/make_qr.py "$(URL)" "$(OUT)"

assets:
	python3 tools/make_assets.py $(NUMPLAY)/launcher/assets/icon.png 3ds

host:
	python3 tools/build_native.py --numplay $(NUMPLAY) --target host --out $(B)/host
	@echo "run:  NP_SCRIPT=... NP_SHOTS=... ./build/host/numplay   (see port/port_host.c)"

clean:
	rm -rf $(B)

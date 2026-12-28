
#------------------------------------------------------------------------------

# Build: devel, release
BUILD := $(shell cat neverball-build.txt 2> /dev/null || echo release)

VERSION := $(shell sh scripts/version.sh)

$(info Will make a "$(BUILD)" build of Neverball $(VERSION).)

#------------------------------------------------------------------------------
# Provide a target system hint for the Makefile.
# Recognized PLATFORM values: darwin, mingw, haiku.

ifeq ($(shell uname), Darwin)
	PLATFORM := darwin
endif

ifeq ($(shell uname), FreeBSD)
	PLATFORM := freebsd
endif

ifeq ($(shell uname -o 2> /dev/null),Msys)
	PLATFORM := mingw
endif

ifeq ($(shell uname), Haiku)
	PLATFORM := haiku
endif

#------------------------------------------------------------------------------
# Paths (packagers might want to set DATADIR and LOCALEDIR)

USERDIR   := .neverball
DATADIR   := ./data
LOCALEDIR := ./locale

ifeq ($(PLATFORM),mingw)
	USERDIR := Neverball
endif

ifeq ($(PLATFORM),haiku)
	USERDIR := /config/settings/neverball
endif

ifneq ($(BUILD),release)
	USERDIR := $(USERDIR)-dev
endif

#------------------------------------------------------------------------------
# Optional flags (CFLAGS, CPPFLAGS, ...)

ifeq ($(DEBUG),1)
	CFLAGS   := -g
	CXXFLAGS := -g
	CPPFLAGS :=
else
	CFLAGS   := -O2
	CXXFLAGS := -O2
	CPPFLAGS := -DNDEBUG
endif

#------------------------------------------------------------------------------
# Mandatory flags

# Compiler...

ifeq ($(ENABLE_TILT),wii)
	# -std=c99 because we need isnormal and -fms-extensions because
	# libwiimote headers make heavy use of the "unnamed fields" GCC
	# extension.

	ALL_CFLAGS := -Wall -Wshadow -std=c99 -pedantic -fms-extensions $(CFLAGS)
else
	ALL_CFLAGS := -Wall -Wshadow -std=c99 -pedantic $(CFLAGS)
endif

ALL_CXXFLAGS := -fno-rtti -fno-exceptions $(CXXFLAGS)

# Preprocessor...

ifneq ($(FRAMEWORK_DIR),)
	SDL_CPPFLAGS := -F$(FRAMEWORK_DIR) \
	                -I$(FRAMEWORK_DIR)/SDL2.framework/Headers \
	                -I$(FRAMEWORK_DIR)/SDL2_ttf.framework/Headers
else
	SDL_CPPFLAGS := $(shell sdl2-config --cflags)
endif
PNG_CPPFLAGS := $(shell libpng-config --cflags)
JPEG_CPPFLAGS := $(shell pkg-config --cflags libjpeg)

ALL_CPPFLAGS := $(SDL_CPPFLAGS) $(JPEG_CPPFLAGS) $(PNG_CPPFLAGS) -Ishare

ALL_CPPFLAGS += \
	-DCONFIG_USER=\"$(USERDIR)\" \
	-DCONFIG_DATA=\"$(DATADIR)\" \
	-DCONFIG_LOCALE=\"$(LOCALEDIR)\"

ifeq ($(ENABLE_OPENGLES),1)
	ALL_CPPFLAGS += -DENABLE_OPENGLES=1
endif

ifeq ($(ENABLE_NLS),0)
	ALL_CPPFLAGS += -DENABLE_NLS=0
else
	ALL_CPPFLAGS += -DENABLE_NLS=1
endif

ifeq ($(ENABLE_HMD),openhmd)
	ALL_CPPFLAGS += -DENABLE_HMD=1
endif
ifeq ($(ENABLE_HMD),libovr)
	ALL_CPPFLAGS += -DENABLE_HMD=1
endif

ifeq ($(ENABLE_RADIANT_CONSOLE),1)
	ALL_CPPFLAGS += -DENABLE_RADIANT_CONSOLE=1
endif

ifneq ($(BUILD),release)
	ALL_CPPFLAGS += -DENABLE_VERSION=1
endif

# Enable libcurl by default, disable w/ ENABLE_FETCH=0.
ENABLE_FETCH := curl

ifeq ($(ENABLE_FETCH),curl)
	ALL_CPPFLAGS += $(shell curl-config --cflags) -DENABLE_FETCH=1
else
	ALL_CPPFLAGS += -DENABLE_FETCH=0
endif

ifeq ($(PLATFORM),darwin)
    ALL_CFLAGS += -Wno-newline-eof
    ALL_CPPFLAGS += \
        -DGL_SILENCE_DEPRECATION=1 \
        $(patsubst %, -I%, $(wildcard /opt/local/include \
                                      /usr/local/include \
                                      /opt/homebrew/include))
endif

ALL_CPPFLAGS += $(CPPFLAGS)

#------------------------------------------------------------------------------
# HMD handling is a complicated with 6 platform-backend combinations.

ifeq ($(ENABLE_HMD),openhmd)
	HMD_LIBS := -lopenhmd
endif

ifeq ($(ENABLE_HMD),libovr)
	HMD_LIBS     := -L/usr/local/OculusSDK/LibOVR/Lib/Linux/Release/x86_64 -lovr -ludev -lX11 -lXinerama
	HMD_CPPFLAGS := -I/usr/local/OculusSDK/LibOVR/Include

	ifeq ($(PLATFORM),mingw)
		HMD_LIBS     := -L/usr/local/OculusSDK/LibOVR/Lib/MinGW/Release/w32 -lovr -lsetupapi -lwinmm
		HMD_CPPFLAGS := -I/usr/local/OculusSDK/LibOVR/Include
	endif
	ifeq ($(PLATFORM),darwin)
		HMD_LIBS     := -L/usr/local/OculusSDK/LibOVR/Lib/MacOS/Release -lovr -framework IOKit -framework CoreFoundation -framework ApplicationServices
		HMD_CPPFLAGS := -I/usr/local/OculusSDK/LibOVR/Include
	endif
endif

ALL_CPPFLAGS += $(HMD_CPPFLAGS)

#------------------------------------------------------------------------------
# Libraries

SDL_LIBS := $(shell sdl2-config --libs)
PNG_LIBS := $(shell libpng-config --ldflags)
JPEG_LIBS := $(shell pkg-config --libs libjpeg)

ENABLE_FS := stdio
ifeq ($(ENABLE_FS),stdio)
FS_LIBS :=
endif

# The  non-conditionalised values  below  are specific  to the  native
# system. The native system of this Makefile is Linux (or GNU+Linux if
# you prefer). Please be sure to  override ALL of them for each target
# system in the conditional parts below.

INTL_LIBS :=

ifeq ($(ENABLE_TILT),wii)
	TILT_LIBS := -lcwiimote -lbluetooth
else
ifeq ($(ENABLE_TILT),wiiuse)
	TILT_LIBS := -lwiiuse -lbluetooth
else
ifeq ($(ENABLE_TILT),loop)
	TILT_LIBS := -lusb-1.0 -lfreespace
else
ifeq ($(ENABLE_TILT),leapmotion)
	TILT_LIBS := /usr/lib/Leap/libLeap.so -Wl,-rpath,/usr/lib/Leap
endif
endif
endif
endif

ifeq ($(ENABLE_OPENGLES),1)
	OGL_LIBS := -lGLESv1_CM
else
	OGL_LIBS := -lGL
endif

ifeq ($(PLATFORM),mingw)
	ifneq ($(ENABLE_NLS),0)
		INTL_LIBS := -lintl
	endif

	OGL_LIBS  := -lopengl32
endif

ifeq ($(PLATFORM),darwin)
	ifneq ($(ENABLE_NLS),0)
		INTL_LIBS := -lintl
	endif

	OGL_LIBS  := -framework OpenGL
endif

ifeq ($(PLATFORM),freebsd)
	ifneq ($(ENABLE_NLS),0)
		INTL_LIBS := -lintl
	endif
endif

ifeq ($(PLATFORM),haiku)
	ifneq ($(ENABLE_NLS),0)
		INTL_LIBS := -lintl
	endif
endif

BASE_LIBS := $(JPEG_LIBS) $(PNG_LIBS) $(FS_LIBS) -lm

ifeq ($(PLATFORM),darwin)
	BASE_LIBS += $(patsubst %, -L%, $(wildcard /opt/local/lib \
                                                   /usr/local/lib \
                                                   /opt/homebrew/lib))
endif

OGG_LIBS := -lvorbisfile
TTF_LIBS := -lSDL2_ttf

ifeq ($(PLATFORM),haiku)
	TTF_LIBS := -lSDL2_ttf -lfreetype
endif

ifeq ($(ENABLE_FETCH),curl)
	CURL_LIBS := $(shell curl-config --libs)
endif

ALL_LIBS := $(HMD_LIBS) $(TILT_LIBS) $(INTL_LIBS) $(TTF_LIBS) \
	$(CURL_LIBS) $(OGG_LIBS) $(SDL_LIBS) $(OGL_LIBS) $(BASE_LIBS)

MAPC_LIBS := $(BASE_LIBS)

ifeq ($(ENABLE_RADIANT_CONSOLE),1)
	MAPC_LIBS += -lSDL2_net
endif

ifeq ($(PLATFORM),darwin)
ifeq ($(STATIC),1)
	BREW_PREFIX ?= $(shell brew --prefix 2> /dev/null || echo /opt/homebrew)

	PNG_LIBS  := $(BREW_PREFIX)/opt/libpng/lib/libpng.a -lz
	JPEG_LIBS := $(BREW_PREFIX)/opt/jpeg-turbo/lib/libjpeg.a
	OGG_LIBS  := $(BREW_PREFIX)/opt/libvorbis/lib/libvorbisfile.a \
	             $(BREW_PREFIX)/opt/libvorbis/lib/libvorbis.a \
	             $(BREW_PREFIX)/opt/libogg/lib/libogg.a

	ifneq ($(ENABLE_NLS),0)
		INTL_LIBS := $(BREW_PREFIX)/opt/gettext/lib/libintl.a -liconv -Wl,-framework,CoreFoundation
	endif

ifneq ($(FRAMEWORK_DIR),)
	SDL_LIBS := -F$(FRAMEWORK_DIR) -framework SDL2 -Wl,-rpath,@executable_path/../Frameworks
	TTF_LIBS := -framework SDL2_ttf
	LDFLAGS  += -F$(FRAMEWORK_DIR) -Wl,-rpath,@executable_path/../Frameworks
else
	SDL_STATIC_LIB ?= $(BREW_PREFIX)/opt/sdl2/lib/libSDL2.a

	SDL_LIBS := $(SDL_STATIC_LIB) \
	            -Wl,-framework,Cocoa \
	            -Wl,-framework,IOKit \
	            -Wl,-framework,CoreAudio \
	            -Wl,-framework,AudioToolbox \
	            -Wl,-framework,ForceFeedback \
	            -Wl,-framework,CoreVideo \
	            -Wl,-framework,Carbon \
	            -Wl,-framework,GameController \
	            -Wl,-framework,CoreHaptics \
	            -Wl,-framework,Metal \
	            -Wl,-framework,QuartzCore \
	            -lobjc

	TTF_STATIC_LIB      ?= $(BREW_PREFIX)/opt/sdl2_ttf/lib/libSDL2_ttf.a
	FREETYPE_STATIC_LIB ?= $(BREW_PREFIX)/opt/freetype/lib/libfreetype.a
	BROTLI_STATIC_LIBS  := $(wildcard $(BREW_PREFIX)/opt/brotli/lib/libbrotlidec.a $(BREW_PREFIX)/opt/brotli/lib/libbrotlicommon.a)

	TTF_LIBS  := $(TTF_STATIC_LIB) $(FREETYPE_STATIC_LIB) -lbz2 $(BROTLI_STATIC_LIBS)
endif
	BASE_LIBS := $(JPEG_LIBS) $(PNG_LIBS) $(FS_LIBS) -lm
	ALL_LIBS  := $(HMD_LIBS) $(TILT_LIBS) $(INTL_LIBS) $(TTF_LIBS) \
	             $(CURL_LIBS) $(OGG_LIBS) $(SDL_LIBS) $(OGL_LIBS) $(BASE_LIBS)
	MAPC_LIBS := $(BASE_LIBS)

	ALL_CFLAGS += -Wno-newline-eof
	LDFLAGS    += -Wl,-dead_strip
endif
endif

#------------------------------------------------------------------------------

ifeq ($(PLATFORM),mingw)
X := .exe
endif

MAPC_TARG := mapc$(X)
BALL_TARG := neverball$(X)
PUTT_TARG := neverputt$(X)

ifeq ($(PLATFORM),mingw)
	MAPC := $(WINE) ./$(MAPC_TARG)
else
	MAPC := ./$(MAPC_TARG)
endif

#------------------------------------------------------------------------------

MAPC_OBJS := \
	share/vec3.o        \
	share/base_image.o  \
	share/solid_base.o  \
	share/binary.o      \
	share/log.o         \
	share/base_config.o \
	share/common.o      \
	share/fs_common.o   \
	share/fs_png.o      \
	share/fs_jpg.o      \
	share/dir.o         \
	share/array.o       \
	share/list.o        \
	share/mapclib.o     \
	share/mapc.o
BALL_OBJS := \
	share/lang.o        \
	share/st_common.o   \
	share/vec3.o        \
	share/base_image.o  \
	share/image.o       \
	share/solid_base.o  \
	share/solid_vary.o  \
	share/solid_draw.o  \
	share/solid_all.o   \
	share/mtrl.o        \
	share/part.o        \
	share/geom.o        \
	share/ball.o        \
	share/ease.o        \
	share/transition.o  \
	share/gui.o         \
	share/font.o        \
	share/theme.o       \
	share/base_config.o \
	share/config.o      \
	share/video.o       \
	share/glext.o       \
	share/binary.o      \
	share/state.o       \
	share/audio.o       \
	share/text.o        \
	share/common.o      \
	share/list.o        \
	share/queue.o       \
	share/cmd.o         \
	share/array.o       \
	share/dir.o         \
	share/fbo.o         \
	share/glsl.o        \
	share/fs_common.o   \
	share/fs_png.o      \
	share/fs_jpg.o      \
	share/fs_ov.o       \
	share/log.o         \
	share/joy.o         \
	share/package.o     \
	share/st_package.o  \
	share/mapclib.o     \
	ball/hud.o          \
	ball/game_common.o  \
	ball/game_client.o  \
	ball/game_server.o  \
	ball/game_proxy.o   \
	ball/game_draw.o    \
	ball/score.o        \
	ball/level.o        \
	ball/progress.o     \
	ball/set.o          \
	ball/demo.o         \
	ball/demo_dir.o     \
	ball/util.o         \
	ball/st_conf.o      \
	ball/st_demo.o      \
	ball/st_save.o      \
	ball/st_goal.o      \
	ball/st_fail.o      \
	ball/st_done.o      \
	ball/st_level.o     \
	ball/st_over.o      \
	ball/st_play.o      \
	ball/st_set.o       \
	ball/st_start.o     \
	ball/st_title.o     \
	ball/st_help.o      \
	ball/st_name.o      \
	ball/st_shared.o    \
	ball/st_pause.o     \
	ball/st_ball.o      \
	ball/st_game_link.o \
	putt/hud.o          \
	putt/game.o         \
	putt/hole.o         \
	putt/course.o       \
	putt/st_all.o       \
	ball/main.o

BALL_OBJS += share/solid_sim_sol.o

ifeq ($(ENABLE_FS),stdio)
BALL_OBJS += share/fs_stdio.o share/zip.o
MAPC_OBJS += share/fs_stdio.o share/zip.o
endif

ifeq ($(ENABLE_TILT),wii)
BALL_OBJS += share/tilt_wii.o
else
ifeq ($(ENABLE_TILT),wiiuse)
BALL_OBJS += share/tilt_wiiuse.o
else
ifeq ($(ENABLE_TILT),loop)
BALL_OBJS += share/tilt_loop.o
else
ifeq ($(ENABLE_TILT),leapmotion)
BALL_OBJS += share/tilt_leapmotion.o
else
BALL_OBJS += share/tilt_null.o
endif
endif
endif
endif

ifeq ($(ENABLE_HMD),openhmd)
BALL_OBJS += share/hmd_openhmd.o share/hmd_common.o
else
ifeq ($(ENABLE_HMD),libovr)
BALL_OBJS += share/hmd_libovr.o share/hmd_common.o
else
BALL_OBJS += share/hmd_null.o
endif
endif

ifeq ($(PLATFORM),mingw)
BALL_OBJS += neverball.ico.o
PUTT_OBJS += neverputt.ico.o
endif

FETCH_OBJS := share/fetch_null.o
ifeq ($(ENABLE_FETCH),curl)
FETCH_OBJS := share/fetch_curl.o
endif

BALL_OBJS += $(FETCH_OBJS)

# Putt is just Ball in disguise.
PUTT_OBJS := $(BALL_OBJS:ball/main.o=putt/main.o)
ifeq ($(PLATFORM),mingw)
PUTT_OBJS := $(PUTT_OBJS:neverball.ico.o=neverputt.ico.o)
endif


BALL_DEPS := $(BALL_OBJS:.o=.d)
PUTT_DEPS := $(PUTT_OBJS:.o=.d)
MAPC_DEPS := $(MAPC_OBJS:.o=.d)

MAPS := $(shell find data -name "*.map" \! -name "*.autosave.map")
SOLS := $(MAPS:%.map=%.sol)

DESKTOPS := $(basename $(wildcard dist/*.desktop.in))

# The build environment defines this (or should).
# This is a fallback that likely only works on a Windows host.
WINDRES ?= windres

#------------------------------------------------------------------------------

%.o : %.c
	$(CC) $(ALL_CFLAGS) $(ALL_CPPFLAGS) -MM -MP -MF $*.d -MT "$@" $<
	$(CC) $(ALL_CFLAGS) $(ALL_CPPFLAGS) -o $@ -c $<

%.o : %.cpp
	$(CXX) $(ALL_CXXFLAGS) $(ALL_CPPFLAGS) -MM -MP -MF $*.d -MT "$@" $<
	$(CXX) $(ALL_CXXFLAGS) $(ALL_CPPFLAGS) -o $@ -c $<

%.sol : %.map $(MAPC_TARG)
	$(MAPC) $< data

%.desktop : %.desktop.in
	sh scripts/translate-desktop.sh < $< > $@

%.ico.o: dist/ico/%.ico
	echo "1 ICON \"$<\"" | $(WINDRES) -o $@

#------------------------------------------------------------------------------

all : $(BALL_TARG) $(PUTT_TARG) $(MAPC_TARG) sols locales desktops

ifeq ($(ENABLE_HMD),libovr)
LINK := $(CXX) $(ALL_CXXFLAGS)
else
ifeq ($(ENABLE_TILT),leapmotion)
LINK := $(CXX) $(ALL_CXXFLAGS)
else
LINK := $(CC) $(ALL_CFLAGS)
endif
endif

$(BALL_TARG) : $(BALL_OBJS)
	$(LINK) -o $(BALL_TARG) $(BALL_OBJS) $(LDFLAGS) $(ALL_LIBS)

$(PUTT_TARG) : $(PUTT_OBJS)
	$(LINK) -o $(PUTT_TARG) $(PUTT_OBJS) $(LDFLAGS) $(ALL_LIBS)

$(MAPC_TARG) : $(MAPC_OBJS)
	$(CC) $(ALL_CFLAGS) -o $(MAPC_TARG) $(MAPC_OBJS) $(LDFLAGS) $(MAPC_LIBS)

# Work around some extremely helpful sdl-config scripts.

ifeq ($(PLATFORM),mingw)
$(MAPC_TARG) : ALL_CPPFLAGS := $(ALL_CPPFLAGS) -Umain
endif

sols : $(SOLS)

locales :
ifneq ($(ENABLE_NLS),0)
	$(MAKE) -C po
endif

desktops : $(DESKTOPS)

#------------------------------------------------------------------------------

TEST_TARG := tests/test$(X)

# Exclude mapc's main() and objects already compiled directly in TEST_SRCS.
TEST_MAPC_OBJS := $(filter-out share/mapc.o share/array.o share/common.o share/list.o share/vec3.o,$(MAPC_OBJS))

TEST_SRCS := \
	tests/test_main.c \
	tests/test_array.c \
	tests/test_list.c \
	tests/test_queue.c \
	tests/test_common.c \
	tests/test_fs.c \
	tests/test_level.c \
	tests/test_solid.c \
	tests/test_mapc.c \
	tests/test_vec3.c \
	share/array.c \
	share/common.c \
	share/queue.c \
	share/list.c \
	share/vec3.c \
	share/solid_all.c \
	share/solid_vary.c \
	ball/level.c

$(TEST_TARG) : $(TEST_SRCS) $(TEST_MAPC_OBJS)
	$(CC) $(ALL_CFLAGS) -Ishare -Iball -UNDEBUG -o $@ $^ $(LDFLAGS) $(MAPC_LIBS)

test : $(TEST_TARG)
	./$(TEST_TARG)

check-entities :
	python3 scripts/check-entities.py

clean-src :
	$(RM) $(BALL_TARG) $(PUTT_TARG) $(MAPC_TARG) $(TEST_TARG)
	find ball share putt tests \( -name '*.o' -o -name '*.d' \) -delete
	$(RM) neverball.ico.o neverputt.ico.o

clean : clean-src
	$(RM) $(SOLS)
	$(RM) $(DESKTOPS)
	$(MAKE) -C po clean

#------------------------------------------------------------------------------

DOCKER_BUILD_ARGS :=
DOCKER_RUN_ARGS   :=

# Match container UID/GID to host user on Linux; macOS Docker Desktop handles mapping.
ifeq ($(shell uname), Linux)
	DOCKER_BUILD_ARGS += --build-arg USER_UID=$$(id -u) --build-arg USER_GID=$$(id -g)
endif

# Forward host CA bundle when set so git and Emscripten ports trust custom proxies.
ifneq ($(strip $(SSL_CERT_FILE)),)
	DOCKER_BUILD_ARGS += --secret id=ca_bundle,src="$(SSL_CERT_FILE)"
	DOCKER_RUN_ARGS   += -v "$(SSL_CERT_FILE):/etc/ssl/certs/ca-certificates.crt:ro" -e SSL_CERT_FILE=/etc/ssl/certs/ca-certificates.crt
endif

web : sols
	docker build $(DOCKER_BUILD_ARGS) -t neverball-emscripten emscripten
	docker run --rm $(DOCKER_RUN_ARGS) -v "$(CURDIR):/src" -w /src neverball-emscripten make -j$$(nproc) -f emscripten/ball.mk BUILD=$(BUILD) $(if $(PACKAGE_BASE_URL),PACKAGE_BASE_URL=$(PACKAGE_BASE_URL))

BG_MAPS := data/geom/back/back.map $(wildcard data/map-back/*.map)
BG_SOLS := $(BG_MAPS:%.map=%.sol)

bg-data : $(BG_SOLS)
	$(MAKE) -f mk/package-bg-data.mk bg-data

bg-web : bg-data
	docker build $(DOCKER_BUILD_ARGS) -t neverball-emscripten emscripten
	docker run --rm $(DOCKER_RUN_ARGS) -v "$(CURDIR):/src" -w /src neverball-emscripten make -j$$(nproc) -f emscripten/bg.mk BUILD=$(BUILD)

WEBSITE_DIR ?= ../neverball-website

bg-install : bg-web
	$(MAKE) -f emscripten/bg.mk install WEBSITE_DIR="$(WEBSITE_DIR)"

HOST ?= 0.0.0.0
PORT ?= 0

web-serve : web
	python3 -m http.server $(PORT) -d js -b $(HOST)

#------------------------------------------------------------------------------

.PHONY : all sols locales desktops clean-src clean test check-entities web web-serve bg-data bg-web bg-install

-include $(BALL_DEPS) $(PUTT_DEPS) $(MAPC_DEPS) $(wildcard tests/*.d)

#------------------------------------------------------------------------------

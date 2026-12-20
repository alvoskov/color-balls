CC      = wcc386
LINK    = wcl386
LIBTOOL = wlib

OPENBGI_DIR = openbgi\library
BUILD_WIN   = build\win32
BUILD_DOS   = build\dos32

OPENBGI_LIB = $(BUILD_WIN)\openbgi.lib
TARGET_WIN  = cb32.exe
TARGET_DOS  = cb_dos.exe

OPENBGI_OBJS = $(BUILD_WIN)\bgi.obj $(BUILD_WIN)\client.obj &
               $(BUILD_WIN)\graphics.obj $(BUILD_WIN)\ipc.obj &
               $(BUILD_WIN)\server.obj

GAME_WIN_OBJS = $(BUILD_WIN)\engine.obj $(BUILD_WIN)\gamedata.obj &
                $(BUILD_WIN)\osintf.obj $(BUILD_WIN)\render.obj &
                $(BUILD_WIN)\bgi_nt.obj

GAME_DOS_OBJS = $(BUILD_DOS)\engine.obj $(BUILD_DOS)\gamedata.obj &
                $(BUILD_DOS)\osintf.obj $(BUILD_DOS)\render.obj &
                $(BUILD_DOS)\bgi_wat.obj

CFLAGS_WIN_LIB = -bt=nt -ad -q -I$(OPENBGI_DIR) -I$(%WATCOM)\h -I$(%WATCOM)\h\nt
CFLAGS_WIN     = -bt=nt -ad -za99 -q &
                 -I$(OPENBGI_DIR) -I$(%WATCOM)\h -I$(%WATCOM)\h\nt
CFLAGS_DOS     = -bt=dos -ad -za99 -q -u_WIN32 -u__NT__ -I$(%WATCOM)\h

# ============================================================================
# Rules for automatic resolving of dependencies (.AUTODEPEND)
# ============================================================================

{$(OPENBGI_DIR)}.c{$(BUILD_WIN)}.obj: .AUTODEPEND
	$(CC) $(CFLAGS_WIN_LIB) -fo=$@ $[@

{$(OPENBGI_DIR)}.C{$(BUILD_WIN)}.obj: .AUTODEPEND
	$(CC) $(CFLAGS_WIN_LIB) -fo=$@ $[@

{.}.c{$(BUILD_WIN)}.obj: .AUTODEPEND
	$(CC) $(CFLAGS_WIN) -fo=$@ $[@

{.}.c{$(BUILD_DOS)}.obj: .AUTODEPEND
	$(CC) $(CFLAGS_DOS) -fo=$@ $[@

# ============================================================================
# The main targets
# ============================================================================

all: win32 dos32 .SYMBOLIC

win32: $(BUILD_WIN) $(TARGET_WIN) .SYMBOLIC

dos32: $(BUILD_DOS) $(TARGET_DOS) .SYMBOLIC

$(BUILD_WIN):
	@if not exist build mkdir build
	@if not exist $(BUILD_WIN) mkdir $(BUILD_WIN)

$(BUILD_DOS):
	@if not exist build mkdir build
	@if not exist $(BUILD_DOS) mkdir $(BUILD_DOS)

$(OPENBGI_LIB): $(OPENBGI_OBJS)
	$(LIBTOOL) -q -b -n $@ +$(BUILD_WIN)\bgi.obj +$(BUILD_WIN)\client.obj &
		+$(BUILD_WIN)\graphics.obj +$(BUILD_WIN)\ipc.obj +$(BUILD_WIN)\server.obj

$(TARGET_WIN): $(GAME_WIN_OBJS) $(OPENBGI_LIB)
	$(LINK) -l=nt -q $(GAME_WIN_OBJS) $(OPENBGI_LIB) -fe=$@

$(TARGET_DOS): $(GAME_DOS_OBJS)
	$(LINK) -l=causeway -q $(GAME_DOS_OBJS) graph.lib -fe=$@

clean: .SYMBOLIC
	@if exist $(BUILD_WIN)\*.obj del /q $(BUILD_WIN)\*.obj
	@if exist $(BUILD_WIN)\*.lib del /q $(BUILD_WIN)\*.lib
	@if exist $(BUILD_DOS)\*.obj del /q $(BUILD_DOS)\*.obj
	@if exist $(TARGET_WIN) del /q $(TARGET_WIN)
	@if exist $(TARGET_DOS) del /q $(TARGET_DOS)

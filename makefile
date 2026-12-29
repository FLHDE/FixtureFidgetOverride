# VC6 makefile

PLUGIN_NAME = FixtureFidgetOverride

CPP_FLAGS = /c /O2 /GX /nologo /W3 /WX /LD /MD /DNDEBUG
LD_FLAGS = /DLL /FILEALIGN:512 /NOLOGO /RELEASE
LIB_FLAGS = /NOLOGO /MACHINE:X86

$(PLUGIN_NAME).dll: main.obj utils.obj main.res Common.lib
    link main.obj utils.obj Common.lib main.res $(LD_FLAGS) /OUT:$(PLUGIN_NAME).dll

.cpp.obj::
    cl $(CPP_FLAGS) $<

main.res: main.rc
    rc /fo main.res main.rc

Common.lib: Common.def Common.h
    lib $(LIB_FLAGS) /def:Common.def /name:COMMON

clean:
    del *.dll *.obj *.RES *.lib *.exp

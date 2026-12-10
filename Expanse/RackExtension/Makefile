# Set paths
JUKEBOX_SDK_DIR = ../../SDK4
INTERMEDIATE_DIR = Intermediate-llvm/Deployment/64
USERNAME := abest

# Set project info
TARGET := Expanse
PRODUCT_ID := se.propellerheads.$(TARGET)

# Add directories here
SOURCE_DIRS := .
SOURCE_DIRS += $(JUKEBOX_SDK_DIR)/Tools/Libs/Jukebox/ShimABI
INCLUDE_DIRS := -I../Oversampler -I../../PolyCV/ReferenceImplementation

# Parse directories
SOURCES := $(wildcard $(addsuffix /*.c*,$(SOURCE_DIRS)))
SOURCES += ../Oversampler/circular.cpp
SOURCES += ../../PolyCV/ReferenceImplementation/PolyCV.cpp
OBJECTS := $(SOURCES:%.c=%.o.bc)
OBJECTS := $(addprefix $(INTERMEDIATE_DIR)/,$(notdir $(OBJECTS)))

# Create intermediate directory
MKDIR_INTERMEDIATE_DIR := $(shell mkdir -p $(INTERMEDIATE_DIR))

# Define clang command
CLANG := $(JUKEBOX_SDK_DIR)/Tools/LLVM/Win/bin/clang.exe
CLANG_FLAGS := -ccdsp -fno-builtin -fdiagnostics-format msvc -fcxx-exceptions -ffreestanding -target-cpu phdsp64 -O2 -std=c++17
CLANG_DEFINES := -DJUKEBOX_SDK=1 -DNDEBUG=1
CLANG_INCLUDES := $(INCLUDE_DIRS) -I$(JUKEBOX_SDK_DIR)/Tools/Libs/Jukebox/ShimABI -I$(JUKEBOX_SDK_DIR)/API -I$(JUKEBOX_SDK_DIR)/Tools/LLVM/Jukebox/libc/include -I$(JUKEBOX_SDK_DIR)/Tools/LLVM/Jukebox/libcxx/include
CLANG_WARNINGS := -Wall -Wuninitialized -Werror=uninitialized

# Define opt command
OPT := $(JUKEBOX_SDK_DIR)/Tools/LLVM/Win/bin/opt.exe
OPT_FLAGS_1 := -ph-disable-globals
OPT_FLAGS_2 := -disable-simplify-libcalls -insert-timeout-checks -ph-timeout-ch=1000 -ph-timeout-cll=100 -strip

# Define llvm-link command
LLVM-LINK := $(JUKEBOX_SDK_DIR)/Tools/LLVM/Win/bin/llvm-link.exe

# Define llc command
LLC := $(JUKEBOX_SDK_DIR)/Tools/LLVM/Win/bin/llc.exe
LLC_FLAGS := -mtriple=x86_64-pc-win32-jbcrt-march=x86-64 -march=x86-64 -mcpu=x86-64 -mattr=+sse3 -O2 -filetype=obj

# Define an object file to source file mapping target
define MAKE_OBJECT_TARGET
$2: $1
	$(CLANG) $(CLANG_FLAGS) $(CLANG_DEFINES) $(CLANG_INCLUDES) $(CLANG_WARNINGS) $1 -o $2
	$(OPT) $(OPT_FLAGS_1) $2 -o=$2.disable-globals
endef

# Define the library target
$(INTERMEDIATE_DIR)/$(TARGET).dylib: $(OBJECTS)
	$(LLVM-LINK) -o=$(INTERMEDIATE_DIR)/$(TARGET)_static_library.bc $(addprefix $(INTERMEDIATE_DIR)/,$(notdir $(OBJECTS))) $(JUKEBOX_SDK_DIR)/Tools/LLVM/Jukebox/libcxx/lib/phdsp64/libcpp.bc $(JUKEBOX_SDK_DIR)/Tools/LLVM/Jukebox/libc/lib/phdsp64/libc.bc
	$(OPT) $(OPT_FLAGS_2) $(INTERMEDIATE_DIR)/$(TARGET)_static_library.bc -o=$(INTERMEDIATE_DIR)/$(TARGET)_static_libraryInst.bc
	$(LLC) $(LLC_FLAGS) $(INTERMEDIATE_DIR)/$(TARGET)_static_libraryInst.bc -o $(INTERMEDIATE_DIR)/$(TARGET)_static_libraryInst.obj
#	$(CLANG) $(CLANG_FLAGS) -std=c11 $(CLANG_DEFINES) -D_INTRINSICSTEST -D_64BIT $(CLANG_INCLUDES) $(CLANG_WARNINGS) $(JUKEBOX_SDK_DIR)/Tools/Libs/VisualStudio/picolibc.c -o $(INTERMEDIATE_DIR)\picolibc.o.bc
#	$(LLC) $(LLC_FLAGS) $(INTERMEDIATE_DIR)\picolibc.o.bc -o $(INTERMEDIATE_DIR)/dummylibc.obj
	$(CLANG) $(CLANG_FLAGS) -std=c11 $(CLANG_DEFINES) -D_WRAPPER -D_64BIT $(CLANG_INCLUDES) $(CLANG_WARNINGS) $(JUKEBOX_SDK_DIR)/Tools/Libs/VisualStudio/picolibc.c -o $(INTERMEDIATE_DIR)\picolibc.o.bc
	$(LLC) $(LLC_FLAGS) $(INTERMEDIATE_DIR)\picolibc.o.bc -o $(INTERMEDIATE_DIR)/wrapperlibc.obj
#	cmd.exe /c "call C:/progra~2/micros~1/2019/Community/Common7/Tools/vsdevcmd.bat -arch=amd64 && link.exe /NOLOGO /DLL /ENTRY:DSPMain /LIBPATH:..\..\SDK4\Tools\Libs\VisualStudio\x64\Deployment /INCREMENTAL:NO /DEBUG @..\..\SDK4\Tools\Libs\RackExtensionWrapper\x64\WinDLLExports.txt /OPT:REF /OPT:ICF /NODEFAULTLIB /OUT:Intermediate-llvm\Deployment\64\dependencytest.dll Intermediate-llvm\Deployment\64\$(TARGET)_static_libraryInst.obj ..\..\SDK4\Tools\Libs\RackExtensionWrapper\x64\Deployment\RackExtWrapperLib.lib ..\..\SDK4\Tools\LLVM\Win\lib\clang_rt.builtins-x86_64.lib Intermediate-llvm\Deployment\64\dummylibc.obj"
	cmd.exe /c "call C:/progra~2/micros~1/2019/Community/Common7/Tools/vsdevcmd.bat -arch=amd64 && link.exe /NOLOGO /DLL /ENTRY:DSPMain /LIBPATH:..\..\SDK4\Tools\Libs\VisualStudio\x64\Deployment /INCREMENTAL:NO /DEBUG @..\..\SDK4\Tools\Libs\RackExtensionWrapper\x64\WinDLLExports.txt /OPT:REF /OPT:ICF /NODEFAULTLIB:libucrtd /NODEFAULTLIB:ucrt /NODEFAULTLIB:ucrtd /NODEFAULTLIB:libvcruntimed /NODEFAULTLIB:vcruntime /NODEFAULTLIB:vcruntimed /NODEFAULTLIB:libcmtd /NODEFAULTLIB:msvcrt /NODEFAULTLIB:msvcrtd /NODEFAULTLIB:msvcmrt /NODEFAULTLIB:msvcmrtd /NODEFAULTLIB:msvcurt /NODEFAULTLIB:msvcurtd /NODEFAULTLIB:libcpmt /NODEFAULTLIB:msvcprt /NODEFAULTLIB:libcpmtd /NODEFAULTLIB:msvcprtd kernel32.lib /OUT:Intermediate-llvm\Deployment\64\$(TARGET)64.dll Intermediate-llvm\Deployment\64\$(TARGET)_static_libraryInst.obj ..\..\SDK4\Tools\Libs\RackExtensionWrapper\x64\Deployment\RackExtWrapperLib.lib ..\..\SDK4\Tools\LLVM\Win\lib\clang_rt.builtins-x86_64.lib Intermediate-llvm\Deployment\64\wrapperlibc.obj"
	mkdir -p /mnt/c/Users/abest/AppData/Roaming/Propellerhead\ Software/RackExtensions_Dev/$(TARGET)
	cp -ru $(JUKEBOX_SDK_DIR)/version.txt /mnt/c/Users/$(USERNAME)/AppData/Roaming/Propellerhead\ Software/RackExtensions_Dev/$(TARGET)/version.txt
	cp -ru Resources/* /mnt/c/Users/$(USERNAME)/AppData/Roaming/Propellerhead\ Software/RackExtensions_Dev/$(TARGET)
	cp -ru GUI/Output/* /mnt/c/Users/$(USERNAME)/AppData/Roaming/Propellerhead\ Software/RackExtensions_Dev/$(TARGET)
	cp -ru *.lua /mnt/c/Users/$(USERNAME)/AppData/Roaming/Propellerhead\ Software/RackExtensions_Dev/$(TARGET)
	cp -ru $(INTERMEDIATE_DIR)/$(TARGET)64.dll /mnt/c/Users/abest/AppData/Roaming/Propellerhead\ Software/RackExtensions_Dev/$(TARGET)/$(TARGET)64.dll

# Create the file targets
$(foreach FILE,$(SOURCES),$(eval $(call MAKE_OBJECT_TARGET,$(FILE),$(addprefix $(INTERMEDIATE_DIR)/,$(notdir $(FILE:%.c=%.o.bc))))))

# Define the main target
all: $(INTERMEDIATE_DIR)/$(TARGET).dylib

# Delete the intermediate files and installation
clean:
	rm -rf Intermediate-llvm
	rm -rf /mnt/c/Users/$(USERNAME)/AppData/Roaming/Propellerhead\ Software/RackExtensions_Dev/$(TARGET)

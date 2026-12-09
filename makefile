# +=============================================+
# |                                             |
# |          The __    ____  ____  __           |
# |             / /   / __ \/ __ \/ /           |
# |            / /   / / / / /_/ / /            |
# |           / /___/ /_/ / ____/ /___          |
# |          /_____/_____/_/   /_____/          |
# |               Programming Language          |
# |          http://www.ldpl-lang.org/          |
# |                                             |
# +=============================================+

# +----------+
# | MAKEFILE |
# +----------+
# Usage:
# make [x86=true] [version='"<version>"']
# make install

# --- Version Information ---
VERSION = '"5.2.0"'  #LDPL Version
VERSIONNAME = '"Happy Harpymimus"' #LDPL Version Name

# --- Options ---
# Alternative version name (make version="<version>")
ifdef version
VERSION = '"$(version)"'
endif
# x86 cross compilation options (make x86=true)
ifdef x86
CROSS = -m32
VERSION = '"$(version) (i386)"'
endif
#Flags for static compilation on Windows and Linux (not Android)
ifneq ($(shell uname -s),Darwin)
ifneq ($(shell uname -o),Android)
LFLAGS = -static-libgcc -static-libstdc++
endif
endif
#PREFIX is environment variable, but if it is not set, then set default value
ifeq ($(PREFIX),)
PREFIX := /usr/local
endif

# --- Makefile Data ---
SOURCE = ldpl.cpp
OUT = ldpl
LPMLOCATION = ~/ldpl/lpm/
LDPLLIBLOCATION = /lib/ldpl

# --- Compilation Flags ---
FLAGS = -Wall -std=gnu++11 -fpermissive -DVERSION=$(VERSION) -DVERSIONNAME=$(VERSIONNAME) -DCOMPILEDATE='"$(shell date +%Y-%m-%d)"' -DCOMPILEHOUR='"$(shell date +%H:%M:%S)"' -DLPMLOCATION='"$(DESTDIR)$(PREFIX)$(LPMLOCATION)"' -DLDPLLIBLOCATION='"$(DESTDIR)$(PREFIX)$(LDPLLIBLOCATION)"'
TEST_FLAGS = -Wall -std=gnu++11 -fpermissive -DVERSION=$(VERSION) -DVERSIONNAME=$(VERSIONNAME) -DCOMPILEDATE='"$(shell date +%Y-%m-%d)"' -DCOMPILEHOUR='"$(shell date +%H:%M:%S)"' -DLPMLOCATION='"/tmp"' -DLDPLLIBLOCATION='"$(CURDIR)/src/ldpl_lib"'

# --- Build Rules ---
# Build LDPL
all:
	cd src && $(CXX) $(FLAGS) $(CROSS) $(SOURCE) -o $(OUT) $(LFLAGS)
	mkdir -p build
	mv src/$(OUT) build

.PHONY: test-compiler test-structures test-features test-expressions test

test-compiler:
	mkdir -p build
	cd src && $(CXX) $(TEST_FLAGS) $(SOURCE) -o ../build/ldpl-test

test-structures: test-compiler
	sh tests/structures/run.sh ./build/ldpl-test

test-features: test-compiler
	sh tests/features/run.sh ./build/ldpl-test

test-expressions: test-compiler
	sh tests/expressions/run.sh ./build/ldpl-test

test: test-structures test-features test-expressions

# Delete built file
clean:
	rm -rf build

install: build/ldpl
	install -d $(DESTDIR)$(PREFIX)/bin/
	install -m 755 build/ldpl $(DESTDIR)$(PREFIX)/bin/
	install -d $(DESTDIR)$(PREFIX)/lib/ldpl
	install src/ldpl_lib/ldpl_lib.cpp $(DESTDIR)$(PREFIX)$(LDPLLIBLOCATION)
	install src/ldpl_lib/BigInt.hpp $(DESTDIR)$(PREFIX)$(LDPLLIBLOCATION)
	
uninstall:
	rm $(DESTDIR)$(PREFIX)/bin/ldpl
	rm -rf $(DESTDIR)$(PREFIX)$(LDPLLIBLOCATION)

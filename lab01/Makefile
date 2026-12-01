# ЛР2: автоматизация ЛР1. Среда: Windows x64, GNU Make и Git Bash.
# Запуск из корня dev: mingw32-make run-all
# Пути можно переопределить: mingw32-make TOOLS=C:/tools RUNTIME=C:/runtime
TOOLS ?= $(abspath ../../../work/tools)
RUNTIME ?= C:/Users/Daniil/.cache/codex-runtimes/codex-primary-runtime/dependencies
SHELL := C:/Program Files/Git/bin/bash.exe
.SHELLFLAGS := -eu -o pipefail -c

GCC := $(TOOLS)/gcc/mingw64/bin/gcc.exe
GXX := $(TOOLS)/gcc/mingw64/bin/g++.exe
AS := $(TOOLS)/gcc/mingw64/bin/as.exe
PYTHON := $(RUNTIME)/python/python.exe
NODE := $(RUNTIME)/node/bin/node.exe
TSC := $(TOOLS)/typescript/package/bin/tsc
JAVAC := $(TOOLS)/jdk/jdk-25.0.5+8/bin/javac.exe
JAVA := $(TOOLS)/jdk/jdk-25.0.5+8/bin/java.exe
DOTNET := $(TOOLS)/dotnet/dotnet.exe
GO := $(TOOLS)/go/go/bin/go.exe
RUSTC := $(TOOLS)/rust/bin/rustc.exe
SWIPL := $(TOOLS)/swipl/bin/swipl.exe

# mingw32-make - нативная Windows-программа: PATH разделяется точкой с запятой.
# Bash при запуске преобразует его в свой формат. GCC/bin нужен и DLL готовых exe.
export PATH := $(TOOLS)/gcc/mingw64/bin;C:/Program Files/Git/usr/bin;$(or $(PATH),$(Path))
export DOTNET_CLI_HOME := $(TOOLS)/dotnet-home
export NUGET_PACKAGES := $(TOOLS)/nuget
export GOCACHE := $(TOOLS)/go-cache
export SWI_HOME_DIR := $(TOOLS)/swipl
export PYTHONIOENCODING := utf-8
export DOTNET_NOLOGO := 1
export DOTNET_SKIP_FIRST_TIME_EXPERIENCE := 1

.DEFAULT_GOAL := run-all
# Даже при -j языки запускаются последовательно, вывод не перемешивается.
.NOTPARALLEL:
.PHONY: run-all all prepare c cpp python js ts java csharp fsharp go rust bash prolog asm clean

all: run-all

run-all: c cpp python js ts java csharp fsharp go rust bash prolog asm
	@printf '\nAll 13 language targets completed successfully.\n'

prepare:
	@mkdir -p .build/java

c: | prepare
	@printf '\n===== C =====\n'
	"$(GCC)" -Wall -Wextra -pedantic c/main.c -o .build/c.exe
	./.build/c.exe

cpp: | prepare
	@printf '\n===== C++ =====\n'
	"$(GXX)" -Wall -Wextra -pedantic cpp/main.cpp -o .build/cpp.exe
	./.build/cpp.exe

python:
	@printf '\n===== Python =====\n'
	"$(PYTHON)" python/main.py

js:
	@printf '\n===== JavaScript =====\n'
	"$(NODE)" javascript/main.js

ts: | prepare
	@printf '\n===== TypeScript =====\n'
	"$(NODE)" "$(TSC)" -p typescript/tsconfig.json
	"$(NODE)" .build/typescript/main.js

java: | prepare
	@printf '\n===== Java =====\n'
	"$(JAVAC)" -encoding UTF-8 -d .build/java java/Main.java
	"$(JAVA)" -Dstdout.encoding=UTF-8 -cp .build/java Main

csharp:
	@printf '\n===== C# =====\n'
	"$(DOTNET)" build csharp/Lab.csproj --ignore-failed-sources -p:NuGetAudit=false
	"$(DOTNET)" csharp/bin/Debug/net10.0/Lab.dll

fsharp:
	@printf '\n===== F# =====\n'
	"$(DOTNET)" build fsharp/Lab.fsproj --ignore-failed-sources -p:NuGetAudit=false
	"$(DOTNET)" fsharp/bin/Debug/net10.0/Lab.dll

go: | prepare
	@printf '\n===== Go =====\n'
	"$(GO)" build -o .build/go.exe go/main.go
	./.build/go.exe

rust: | prepare
	@printf '\n===== Rust =====\n'
	"$(RUSTC)" rust/main.rs -C "linker=$(GCC)" -o .build/rust.exe
	./.build/rust.exe

bash:
	@printf '\n===== Bash =====\n'
	"$(SHELL)" bash/main.sh

prolog:
	@printf '\n===== Prolog =====\n'
	"$(SWIPL)" -q -s prolog/main.pl -g main -t halt

asm: | prepare
	@printf '\n===== Assembler =====\n'
	"$(AS)" asm/assembler.s -o .build/assembler.o
	"$(GCC)" .build/assembler.o -o .build/assembler.exe
	./.build/assembler.exe

# Удаляем только фиксированные каталоги воспроизводимых результатов этого проекта.
clean:
	rm -rf -- ./.build ./csharp/bin ./csharp/obj ./fsharp/bin ./fsharp/obj
	@printf 'Build outputs removed; sources and logs preserved.\n'

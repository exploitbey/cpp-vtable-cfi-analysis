# Makefile — C/C++ Bellek Mimarisi, Vtable ve Clang CFI Analiz Labı
# Yazar: expo

CXX      = g++
CLANG    = clang
CLANGXX  = clang++

CFI_FLAGS = -O1 -g -flto -fvisibility=hidden -fsanitize=cfi -fno-sanitize-trap=cfi -fno-stack-protector -no-pie -fno-pie -Wall -Wno-unused

all: uaf_type_confusion vtable_hijack cfi_rop_demo cfi_dop_vm cfi_coop_demo cfi_chop_demo cfi_cfop_coroutine

uaf_type_confusion: uaf_type_confusion.cpp
	$(CXX) -O0 -g -o uaf_type_confusion uaf_type_confusion.cpp

vtable_hijack: vtable_hijack.cpp
	$(CXX) -O0 -g -fno-stack-protector -no-pie -fno-pie -o vtable_hijack vtable_hijack.cpp

cfi_rop_demo: cfi_rop_demo.c
	$(CLANG) $(CFI_FLAGS) -o cfi_rop_demo cfi_rop_demo.c

cfi_dop_vm: cfi_dop_vm.c
	$(CLANG) $(CFI_FLAGS) -o cfi_dop_vm cfi_dop_vm.c

cfi_coop_demo: cfi_coop_demo.cpp
	$(CLANGXX) -std=c++17 $(CFI_FLAGS) -o cfi_coop_demo cfi_coop_demo.cpp

cfi_chop_demo: cfi_chop_demo.cpp
	$(CLANGXX) -std=c++17 $(CFI_FLAGS) -Wno-invalid-offsetof -o cfi_chop_demo cfi_chop_demo.cpp

cfi_cfop_coroutine: cfi_cfop_coroutine.cpp
	$(CLANGXX) -std=c++20 $(CFI_FLAGS) -o cfi_cfop_coroutine cfi_cfop_coroutine.cpp

clean:
	rm -f uaf_type_confusion vtable_hijack cfi_rop_demo cfi_dop_vm cfi_coop_demo cfi_chop_demo cfi_cfop_coroutine

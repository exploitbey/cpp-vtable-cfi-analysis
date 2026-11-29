/*
 * cfi_dop_vm.c — Data-Oriented Programming (DOP) Analiz Labı
 * Yazar: expo
 *
 * Kontrol akışını (fonksiyon işaretçilerini) hiç değiştirmeden ve CFI
 * kurallarını ihlal etmeden, yalnızca veri işaretçilerini (data pointers)
 * manipüle ederek bellekteki hedef verilere nasıl erişilebileceğini gösterir.
 *
 * Derleme:
 *   clang -O1 -g -flto -fvisibility=hidden -fsanitize=cfi -fno-sanitize-trap=cfi \
 *         -fno-stack-protector -no-pie -fno-pie -o cfi_dop_vm cfi_dop_vm.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>

static char gizli_veri[64] = "DOP_VERI_ISARETCISI_MANIPULASYONU_BASARILI";

typedef void (*goruntuleyici_t)(const char *etiket);

static void duz_yazdir(const char *etiket)   { printf("[vm] etiket = \"%s\"\n", etiket); }
static void buyuk_yazdir(const char *etiket) { printf("[VM] ETIKET = \"%s\"!!\n", etiket); }

static goruntuleyici_t goruntuleyiciler[2] = { duz_yazdir, buyuk_yazdir };

struct sanal_makine {
    char            etiket[32];
    uint64_t       *veri_ptr;
    goruntuleyici_t yazdir_fn;
    uint64_t        sayac;
    uint64_t        hucreler[8];
};

static void komut_etiket(struct sanal_makine *vm) {
    printf("[name] Etiket icin veri girin (32 byte sonrasi veri_ptr uzerine yazar):\n> ");
    fflush(stdout);
    read(0, vm->etiket, 256);
}

static void komut_yukle(struct sanal_makine *vm, long i) {
    if (i < 0 || i > 7) {
        puts("[-] Hucre indeksi aralik disinda (0..7)");
        return;
    }
    vm->veri_ptr = &vm->hucreler[i];
    printf("[load] veri_ptr -> hucreler[%ld]\n", i);
}

static void komut_oku(struct sanal_makine *vm) {
    printf("[peek] *veri_ptr = 0x%016lx\n", *vm->veri_ptr);
}

static void komut_ilerle(struct sanal_makine *vm) {
    vm->veri_ptr++;
}

static void komut_yazdir(struct sanal_makine *vm) {
    puts("[render] vm.yazdir_fn(etiket) dolayli cagrisi yapiliyor (CFI kontrolu):");
    fflush(stdout);
    vm->yazdir_fn(vm->etiket); /* Clang CFI burada fonksiyon işaretçisinin tipini doğrular */
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("[i] gizli_veri adresi : %p\n", (void *)gizli_veri);
    printf("[i] duz_yazdir adresi : %p\n", (void *)duz_yazdir);

    struct sanal_makine vm;
    memset(&vm, 0, sizeof(vm));
    vm.veri_ptr  = &vm.hucreler[0];
    vm.yazdir_fn = goruntuleyiciler[0];

    puts("\nKomutlar: name | load <0..7> | peek | next | render | quit");

    char satir[64];
    for (;;) {
        printf("\nvm> ");
        fflush(stdout);
        if (!fgets(satir, sizeof(satir), stdin)) break;

        if (!strncmp(satir, "name", 4))        komut_etiket(&vm);
        else if (!strncmp(satir, "load", 4))   komut_yukle(&vm, strtol(satir + 4, NULL, 0));
        else if (!strncmp(satir, "peek", 4))   komut_oku(&vm);
        else if (!strncmp(satir, "next", 4))   komut_ilerle(&vm);
        else if (!strncmp(satir, "render", 6)) komut_yazdir(&vm);
        else if (!strncmp(satir, "quit", 4))   break;
    }
    return 0;
}

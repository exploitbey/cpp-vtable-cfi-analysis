/*
 * cfi_rop_demo.c — Forward-Edge CFI vs Backward-Edge (ROP) Analizi
 * Yazar: expo
 *
 * Clang Control Flow Integrity (-fsanitize=cfi) mekanizmasının dolaylı
 * fonksiyon çağrılarını (Forward-Edge) nasıl yakaladığını, ancak yığın
 * üzerindeki dönüş adreslerini (Backward-Edge) kontrol etmediğini gösterir.
 *
 * Derleme:
 *   clang -O1 -g -flto -fvisibility=hidden -fsanitize=cfi -fno-sanitize-trap=cfi \
 *         -fno-stack-protector -no-pie -fno-pie -o cfi_rop_demo cfi_rop_demo.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void hedef_dogrula(unsigned long anahtar) {
    if (anahtar != 0xC0FFEE1234BEEF99UL) {
        printf("[-] [hedef_dogrula] Gecersiz anahtar: 0x%lx\n", anahtar);
        return;
    }

    puts("\n=================================================");
    puts(" [+] Forward-Edge CFI aktif olmasina ragmen");
    puts("     Backward-Edge uzerinden hedefe ulasildi!");
    puts("=================================================\n");
    fflush(stdout);
    _exit(0);
}

typedef void (*isleyici_t)(void); /* Argümansız, dönüşsüz fonksiyon tipi */

static void merhaba_de(void) { puts("[isleyici] merhaba_de() calisti"); }
static void vedalas(void)    { puts("[isleyici] vedalas() calisti"); }

static isleyici_t isleyiciler[2] = { merhaba_de, vedalas };

static void forward_edge_testi(void) {
    isleyici_t fp = isleyiciler[0];

    puts("\n[Mod 1] Forward-Edge (Dolayli Fonksiyon Isaretcisi) Testi");
    puts("[*] Fonksiyon isaretcisi farkli imzaya sahip hedef_dogrula() adresine esitleniyor...");
    fp = (isleyici_t)(void *)hedef_dogrula; /* Tip uyuşmazlığı (Type Confusion) */

    puts("[*] Dolayli cagri (fp()) yapiliyor (Clang CFI burada devreye girer):");
    fflush(stdout);
    fp();
    puts("[-] Bu satir gorunuyorsa CFI derlemede aktif degildir.");
}

static void backward_edge_testi(void) {
    char tampon[64];

    puts("\n[Mod 2] Backward-Edge (Donus Adresi / Stack) Testi");
    printf("[?] Girdi bekleniyor (64 byte tampon): ");
    fflush(stdout);

    read(0, tampon, 512);

    puts("[*] Fonksiyondan cikiliyor (ret)...");
    fflush(stdout);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("[i] hedef_dogrula() adresi : %p\n", (void *)hedef_dogrula);

    char secim[16];
    for (;;) {
        puts("\n--- Clang CFI (Forward-Edge vs Backward-Edge) Lab ---");
        puts(" 1) Forward-Edge Testi  (CFI tarafindan engellenir)");
        puts(" 2) Backward-Edge Testi (Forward-Edge CFI denetlemez)");
        puts(" q) Cikis");
        printf("Secim > ");
        fflush(stdout);

        if (!fgets(secim, sizeof(secim), stdin)) break;
        switch (secim[0]) {
            case '1': forward_edge_testi();  break;
            case '2': backward_edge_testi(); return 0;
            case 'q': return 0;
            default:  puts("[-]"); break;
        }
    }
    return 0;
}

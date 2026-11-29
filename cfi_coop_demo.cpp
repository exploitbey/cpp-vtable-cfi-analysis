/*
 * cfi_coop_demo.cpp — Counterfeit Object-Oriented Programming (COOP) Labı
 * Yazar: expo
 *
 * Clang'in Forward-Edge CFI mekanizması, bir sanal çağrıda nesnenin vptr
 * işaretçisinin aynı sınıf hiyerarşisindeki geçerli bir vtable'a işaret edip
 * etmediğini bit vektörüyle kontrol eder. COOP tekniğinde saldırgan yeni kod
 * üretmek yerine aynı temel sınıftan türeyen mevcut sınıfların gerçek vtable
 * adresleriyle bellekte sahte nesneler (fake objects) inşa eder.
 *
 * Derleme:
 *   clang++ -std=c++17 -O1 -g -flto -fvisibility=hidden -fsanitize=cfi \
 *           -fno-sanitize-trap=cfi -fno-stack-protector -no-pie -fno-pie \
 *           -o cfi_coop_demo cfi_coop_demo.cpp
 */

#include <cstdio>
#include <cstdint>
#include <unistd.h>

static long g_kilit = 0;

struct Bilesen {
    virtual void calistir() { puts("[Bilesen] Varsayilan bilesen."); }
};

struct StandartBilesen : Bilesen {
    void calistir() override { puts("[StandartBilesen] Normal islem tamamlandi."); }
};

struct KilitAciciBilesen : Bilesen {
    void calistir() override {
        g_kilit = 0xC0FFEE;
        puts("[KilitAciciBilesen] Durum kilidi acildi (g_kilit = 0xC0FFEE)!");
    }
};

struct DogrulayiciBilesen : Bilesen {
    void calistir() override {
        if (g_kilit != 0xC0FFEE) {
            puts("[-] [DogrulayiciBilesen] Kilit hala kapali!");
            return;
        }
        puts("[+] [DogrulayiciBilesen] COOP zinciri basariyla calisti (CFI onayli)!");
    }
};

alignas(16) static unsigned char g_nesne_havuzu[256];

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);

    KilitAciciBilesen  k_ornek;
    DogrulayiciBilesen d_ornek;

    printf("[i] g_nesne_havuzu adresi           : %p\n", (void*)g_nesne_havuzu);
    printf("[i] KilitAciciBilesen  vtable adresi : %p\n", *(void**)&k_ornek);
    printf("[i] DogrulayiciBilesen vtable adresi : %p\n", *(void**)&d_ornek);
    printf("[i] Her nesne 8 byte'lik bir vptr isaretcisinden olusur.\n\n");

    unsigned char adet = 0;
    printf("[?] Kac adet bilesen islenecek (1..32): ");
    if (read(0, &adet, 1) != 1) return 0;
    if (adet > 32) adet = 32;

    printf("[?] %u adet nesne verisini (%u byte) gonderin:\n", adet, adet * 8);
    read(0, g_nesne_havuzu, (size_t)adet * 8);

    for (unsigned i = 0; i < adet; i++) {
        Bilesen *nesne = reinterpret_cast<Bilesen *>(g_nesne_havuzu + i * 8);
        printf("[Cagri %u] vptr=%p -> ", i, *(void**)nesne);
        fflush(stdout);
        nesne->calistir(); /* CFI: vptr aynı Bilesen hiyerarşisinde olduğu için geçerlidir */
    }
    return 0;
}

/*
 * cfi_chop_demo.cpp — Catch Handler Oriented Programming (CHOP) Labı
 * Yazar: expo
 *
 * C++ istisna (exception) mekanizmasında "throw" çağrısı yapıldığında,
 * çalışma zamanı (libstdc++ unwinder) hangi "catch" bloğunun çalışacağına
 * __cxa_throw fonksiyonuna verilen std::type_info* işaretçisini karşılaştırarak
 * karar verir. Clang CFI bu unwinder geçişini denetlemez.
 *
 * Derleme:
 *   clang++ -std=c++17 -O1 -g -flto -fvisibility=hidden -fsanitize=cfi \
 *           -fno-sanitize-trap=cfi -fno-stack-protector -no-pie -fno-pie \
 *           -Wno-invalid-offsetof -o cfi_chop_demo cfi_chop_demo.cpp
 */

#include <cstdio>
#include <cstring>
#include <cstddef>
#include <typeinfo>
#include <unistd.h>

static long g_kilit = 0;

struct NormalHata {};
struct KilitAcmaHatasi {};
struct YetkiOnayHatasi {};

extern "C" {
    void* __cxa_allocate_exception(unsigned long);
    void  __cxa_throw(void*, std::type_info*, void(*)(void*));
}

struct IstekPaketi {
    char             tampon[24];
    std::type_info  *hata_tipi;
};

static void istegi_isle(IstekPaketi *r) {
    if (r->tampon[0] == 'O' && r->tampon[1] == 'K') {
        puts("  [istegi_isle] Paket gecerli (OK).");
        return;
    }
    puts("  [istegi_isle] Gecersiz paket -> Istisna firlatiliyor (__cxa_throw)...");
    void *exc = __cxa_allocate_exception(8);
    __cxa_throw(exc, r->hata_tipi, nullptr);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);

    printf("[i] typeid(NormalHata)      adresi : %p\n", (void*)&typeid(NormalHata));
    printf("[i] typeid(KilitAcmaHatasi) adresi : %p\n", (void*)&typeid(KilitAcmaHatasi));
    printf("[i] typeid(YetkiOnayHatasi) adresi : %p\n", (void*)&typeid(YetkiOnayHatasi));
    printf("[i] sizeof(IstekPaketi)=%zu, hata_tipi offset=%zu\n\n",
           sizeof(IstekPaketi), offsetof(IstekPaketi, hata_tipi));

    unsigned char n = 0;
    printf("[?] Istek sayisi: ");
    if (read(0, &n, 1) != 1) return 0;
    if (n > 16) n = 16;

    IstekPaketi kuyruk[16];
    for (unsigned i = 0; i < n; i++)
        read(0, &kuyruk[i], sizeof(IstekPaketi));

    for (unsigned i = 0; i < n; i++) {
        printf("[Istek %u]\n", i);
        try {
            istegi_isle(&kuyruk[i]);
        }
        catch (NormalHata&) {
            puts("  [catch NormalHata] Standart hata kaydedildi.");
        }
        catch (KilitAcmaHatasi&) {
            g_kilit = 0xC0FFEE;
            puts("  [catch KilitAcmaHatasi] Kilit acildi (g_kilit = 0xC0FFEE)!");
        }
        catch (YetkiOnayHatasi&) {
            if (g_kilit == 0xC0FFEE) {
                puts("  [+] [catch YetkiOnayHatasi] CHOP istisna zinciri basariyla tamamlandi!");
            } else {
                puts("  [-] [catch YetkiOnayHatasi] Kilit hala kapali.");
            }
        }
    }
    return 0;
}

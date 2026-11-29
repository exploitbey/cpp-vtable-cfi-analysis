/*
 * cfi_cfop_coroutine.cpp — C++20 Coroutine Frame-Oriented Programming (CFOP) Labı
 * Yazar: expo
 *
 * C++20 coroutine'leri bellekte oluşturulduğunda, coroutine çerçevesinin (frame)
 * ilk iki 8-byte'lık alanı "resume" ve "destroy" fonksiyon işaretçilerini tutar.
 * handle.resume() çağrısı derleyici intrinsik'i üzerinden doğrudan frame[0]
 * adresini çağırdığı için standart Clang cfi-icall kontrolüne takılmaz.
 *
 * Derleme:
 *   clang++ -std=c++20 -O1 -g -flto -fvisibility=hidden -fsanitize=cfi \
 *           -fno-sanitize-trap=cfi -fno-stack-protector -no-pie -fno-pie \
 *           -o cfi_cfop_coroutine cfi_cfop_coroutine.cpp
 */

#include <cstdio>
#include <cstdint>
#include <coroutine>
#include <unistd.h>

static long g_kilit = 0;

static void kilit_ac_gadget(void*) {
    g_kilit = 0xC0FFEE;
    puts("  [kilit_ac_gadget] Coroutine frame[0] uzerinden kilit acildi!");
}

static void onayla_gadget(void*) {
    if (g_kilit == 0xC0FFEE) {
        puts("  [+] [onayla_gadget] CFOP Coroutine zinciri basariyla calisti!");
    } else {
        puts("  [-] [onayla_gadget] Kilit hala kapali.");
    }
}

struct Gorev {
    struct promise_type {
        Gorev get_return_object() {
            return Gorev{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend()   noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() {}
    };
    std::coroutine_handle<promise_type> h;
};

static Gorev normal_gorev() {
    puts("  [normal_gorev] Coroutine basladi...");
    co_await std::suspend_always{};
    puts("  [normal_gorev] Coroutine tamamlandi.");
}

static void zamanlayici_devam_et(std::coroutine_handle<> h) {
    asm volatile("" :: "r"(&h) : "memory");
    h.resume(); /* frame[0] adresini yükler ve doğrudan çağırır */
}

alignas(16) static uint64_t g_frame_havuzu[256];

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);

    Gorev g = normal_gorev();
    uint64_t *frame = (uint64_t*)g.h.address();
    printf("[i] Gercek coroutine frame adresi : %p\n", (void*)frame);
    printf("[i]   frame[0] (resume ptr)       : %p\n", (void*)frame[0]);
    printf("[i]   frame[1] (destroy ptr)      : %p\n", (void*)frame[1]);
    printf("[i] g_frame_havuzu adresi         : %p\n", (void*)g_frame_havuzu);
    printf("[i] kilit_ac_gadget adresi        : %p\n", (void*)kilit_ac_gadget);
    printf("[i] onayla_gadget   adresi        : %p\n\n", (void*)onayla_gadget);
    g.h.destroy();

    unsigned char n = 0;
    printf("[?] Kac adet coroutine frame calistirilacak: ");
    if (read(0, &n, 1) != 1) return 0;
    if (n > 16) n = 16;

    printf("[?] %u adet frame verisini (%u byte, her biri [resume_ptr][destroy_ptr]) gonderin:\n", n, n * 16u);
    read(0, g_frame_havuzu, (size_t)n * 16);

    for (unsigned i = 0; i < n; i++) {
        void *frame_adresi = (void*)(g_frame_havuzu + i * 2);
        printf("[Zamanlayici %u] frame=%p resume_ptr=%p ->\n",
               i, frame_adresi, (void*)g_frame_havuzu[i * 2]);
        fflush(stdout);
        auto handle = std::coroutine_handle<>::from_address(frame_adresi);
        zamanlayici_devam_et(handle);
    }
    return 0;
}

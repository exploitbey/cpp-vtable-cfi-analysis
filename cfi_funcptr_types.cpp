#include <cstdio>
#include <typeinfo>
#include <type_traits>

static long topla(int a, int b) { return static_cast<long>(a) + b; }
static long topla_uzun(long a, long b) { return a + b; }
static int  topla_dar(int a, int b) { return a + b; }
static long topla_bir(int a) { return a; }
static long topla_noexcept(int a, int b) noexcept { return static_cast<long>(a) + b; }

using IkiInt = long (*)(int, int);
using IkiLong = long (*)(long, long);
using IkiIntDar = int (*)(int, int);
using TekInt = long (*)(int);
using IkiIntNoexcept = long (*)(int, int) noexcept;

template <typename A, typename B>
static const char *ayni_mi() {
    return std::is_same<A, B>::value ? "evet" : "hayir";
}

int main() {
    IkiInt f_int = &topla;
    IkiLong f_long = &topla_uzun;
    IkiIntDar f_dar = &topla_dar;
    TekInt f_tek = &topla_bir;
    IkiIntNoexcept f_noexcept = &topla_noexcept;

    printf("IkiInt         : %s -> %p\n", typeid(IkiInt).name(), reinterpret_cast<void *>(f_int));
    printf("IkiLong        : %s -> %p\n", typeid(IkiLong).name(), reinterpret_cast<void *>(f_long));
    printf("IkiIntDar      : %s -> %p\n", typeid(IkiIntDar).name(), reinterpret_cast<void *>(f_dar));
    printf("TekInt         : %s -> %p\n", typeid(TekInt).name(), reinterpret_cast<void *>(f_tek));
    printf("IkiIntNoexcept : %s -> %p\n\n", typeid(IkiIntNoexcept).name(),
           reinterpret_cast<void *>(f_noexcept));

    printf("IkiInt ile IkiLong ayni tip mi          : %s\n", ayni_mi<IkiInt, IkiLong>());
    printf("IkiInt ile IkiIntDar ayni tip mi        : %s\n", ayni_mi<IkiInt, IkiIntDar>());
    printf("IkiInt ile TekInt ayni tip mi           : %s\n", ayni_mi<IkiInt, TekInt>());
    printf("IkiInt ile IkiIntNoexcept ayni tip mi   : %s\n", ayni_mi<IkiInt, IkiIntNoexcept>());

    void (*genel)(void) = reinterpret_cast<void (*)(void)>(f_int);
    IkiInt geri = reinterpret_cast<IkiInt>(genel);
    printf("\nvoid(*)(void) uzerinden geri donus : %ld\n", geri(20, 22));
    printf("geri == f_int                      : %s\n", geri == f_int ? "evet" : "hayir");

    IkiInt ikinci = &topla;
    printf("ayni fonksiyonun iki adresi esit mi: %s\n", f_int == ikinci ? "evet" : "hayir");
    printf("f_int(3, 4)=%ld, f_long(3, 4)=%ld, f_dar(3, 4)=%d, f_tek(3)=%ld, f_noexcept(3, 4)=%ld\n",
           f_int(3, 4), f_long(3, 4), f_dar(3, 4), f_tek(3), f_noexcept(3, 4));
    return 0;
}

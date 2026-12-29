#include <cstdio>
#include <cstdint>
#include <cstring>
#include <type_traits>

struct Hesap {
    int katsayi;
    explicit Hesap(int k) : katsayi(k) {}
    int puanla(int x) const { return x * katsayi; }
    virtual int surum() const { return 1; }
};

struct Sahte {
    long fazlalik;
    long puanla(long x) const { return x + fazlalik; }
};

struct UyeIsaretci {
    uintptr_t ptr;
    intptr_t adj;
};

template <typename T>
static UyeIsaretci ham_olarak(T pmf) {
    static_assert(sizeof(T) == sizeof(UyeIsaretci), "beklenmeyen PMF boyutu");
    UyeIsaretci ham{};
    std::memcpy(&ham, &pmf, sizeof(ham));
    return ham;
}

int main() {
    Hesap hesap(7);
    auto normal_pmf = &Hesap::puanla;
    auto sanal_pmf = &Hesap::surum;

    UyeIsaretci normal = ham_olarak(normal_pmf);
    UyeIsaretci sanal = ham_olarak(sanal_pmf);

    printf("sizeof(int (Hesap::*)(int) const) = %zu\n", sizeof(normal_pmf));
    printf("sizeof(int (Hesap::*)() const)    = %zu\n", sizeof(sanal_pmf));
    printf("sizeof(long (Sahte::*)(long) const) = %zu\n",
           sizeof(long (Sahte::*)(long) const));

    printf("puanla kelime[0]=%p kelime[1]=%td\n",
           reinterpret_cast<void *>(normal.ptr), static_cast<ptrdiff_t>(normal.adj));
    printf("surum  kelime[0]=%p kelime[1]=%td\n",
           reinterpret_cast<void *>(sanal.ptr), static_cast<ptrdiff_t>(sanal.adj));

    printf("normal pmf cagrisi : (hesap.*normal_pmf)(6) = %d\n", (hesap.*normal_pmf)(6));
    printf("sanal pmf cagrisi  : (hesap.*sanal_pmf)()   = %d\n", (hesap.*sanal_pmf)());

    printf("int (Hesap::*)(int) const ile int (Hesap::*)() const ayni tip mi: %s\n",
           std::is_same<decltype(normal_pmf), decltype(sanal_pmf)>::value ? "evet" : "hayir");
    printf("Hesap ve Sahte uye isaretcisi ayni tip mi: %s\n",
           std::is_same<decltype(normal_pmf), long (Sahte::*)(long) const>::value ? "evet" : "hayir");

    printf("normal.ptr dogrudan fonksiyon adresi mi (adj=0): %s\n",
           normal.adj == 0 ? "evet" : "hayir");
    printf("sanal.ptr cift mi (vtable slot ofseti + 1): %s\n",
           (sanal.ptr & 1u) ? "evet" : "hayir");
    return 0;
}

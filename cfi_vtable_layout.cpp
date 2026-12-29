#include <cstdio>
#include <cstdint>

struct Yetki {
    virtual ~Yetki() = default;
    virtual int seviye() const { return 1; }
    virtual const char *etiket() const { return "Yetki"; }
};

struct Kayit {
    virtual ~Kayit() = default;
    virtual const char *kimlik() const { return "kayit"; }
};

struct Yonetici : Yetki, Kayit {
    int ozel_veri = 0x2A;
    int seviye() const override { return 9; }
    const char *etiket() const override { return "Yonetici"; }
    const char *kimlik() const override { return "yonetici"; }
};

static void *vptr_of(const void *nesne) {
    return *reinterpret_cast<void *const *>(nesne);
}

static void slotlari_yaz(const char *ad, void *vptr, int adet) {
    printf("  %s vtable (%p):\n", ad, vptr);
    for (int i = 0; i < adet; ++i) {
        void *hedef = reinterpret_cast<void *const *>(vptr)[i];
        printf("    slot[%d] = %p\n", i, hedef);
    }
}

int main() {
    Yonetici y;
    Yetki *yetki_ptr = &y;
    Kayit *kayit_ptr = &y;

    void *yetki_vptr = vptr_of(yetki_ptr);
    void *kayit_vptr = vptr_of(kayit_ptr);

    printf("Yonetici nesne adresi        : %p\n", static_cast<void *>(&y));
    printf("Yetki alt nesnesi (offset %td): %p, vptr = %p\n",
           reinterpret_cast<char *>(static_cast<Yetki *>(&y)) - reinterpret_cast<char *>(&y),
           static_cast<void *>(static_cast<Yetki *>(&y)), yetki_vptr);
    printf("Kayit alt nesnesi (offset %td): %p, vptr = %p\n\n",
           reinterpret_cast<char *>(static_cast<Kayit *>(&y)) - reinterpret_cast<char *>(&y),
           static_cast<void *>(static_cast<Kayit *>(&y)), kayit_vptr);

    slotlari_yaz("Yetki", yetki_vptr, 4);
    slotlari_yaz("Kayit", kayit_vptr, 3);

    printf("\nYetki* uzerinden : seviye=%d, etiket=%s, sizeof(Yetki*)=%zu\n",
           yetki_ptr->seviye(), yetki_ptr->etiket(), sizeof(Yetki *));
    printf("Kayit* uzerinden : kimlik=%s, sizeof(Kayit*)=%zu\n",
           kayit_ptr->kimlik(), sizeof(Kayit *));
    printf("Farkli vptr degeri  : %s\n", yetki_vptr != kayit_vptr ? "evet" : "hayir");
    printf("sizeof(Yonetici)=%zu, sizeof(int)=%zu\n", sizeof(Yonetici), sizeof(int));
    return 0;
}

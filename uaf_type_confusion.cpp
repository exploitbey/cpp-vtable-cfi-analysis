/*
 * uaf_type_confusion.cpp — Heap Use-After-Free (UAF) & Nesne Type Confusion Lab
 * Yazar: expo
 *
 * Glibc heap yöneticisinin (ptmalloc / tcache) serbest bırakılan (free/delete)
 * aynı boyuttaki bellek bloklarını (chunk) yeni nesnelere yeniden tahsis etmesi
 * sonucunda oluşan Dangling Pointer ve Type Confusion mekanizmasını gösterir.
 *
 * Derleme:
 *   g++ -O0 -g -o uaf_type_confusion uaf_type_confusion.cpp
 */

#include <iostream>
#include <string>

class HedefKullanici {
public:
    std::string veri;
    void selamla() {
        std::cout << "[HedefKullanici] Mesaj: " << veri << std::endl;
    }
};

class SahteNesne {
public:
    std::string veri;
    void ozelIslem() {
        std::cout << "[SahteNesne] Islem: " << veri << std::endl;
    }
};

int main() {
    HedefKullanici* a = new HedefKullanici();
    a->veri = "Normal kullanici oturumu aktif";

    std::cout << "[*] HedefKullanici nesne adresi (a) : " << a << std::endl;
    std::cout << "[*] a->selamla() cagriliyor..." << std::endl;
    a->selamla();

    std::cout << "\n[*] HedefKullanici bellekte serbest birakiliyor (delete a)..." << std::endl;
    delete a; // 'a' işaretçisi sıfırlanmadı (Dangling Pointer)

    // Aynı boyutta yeni bir nesne tahsis edildiğinde tcache aynı adresi verir
    SahteNesne* b = new SahteNesne();
    b->veri = "UAF ile bellek blogu ele gecirildi!";
    std::cout << "[*] SahteNesne nesne adresi (b)     : " << b << std::endl;

    std::cout << "\n[*] Eski isaretci (a->selamla()) tekrar cagriliyor..." << std::endl;
    a->selamla();

    delete b;
    return 0;
}

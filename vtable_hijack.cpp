/*
 * vtable_hijack.cpp — C++ Sanal Fonksiyon Tablosu (Vtable / Vptr) Analizi
 * Yazar: expo
 *
 * Polimorfik C++ sınıflarında derleyicinin her nesnenin ilk 8 byte'ına
 * yerleştirdiği vptr (Virtual Table Pointer) işaretçisinin stack taşmasıyla
 * nasıl başka bir sınıfın vtable adresine yönlendirilebileceğini gösterir.
 *
 * Derleme:
 *   g++ -O0 -g -fno-stack-protector -no-pie -fno-pie -o vtable_hijack vtable_hijack.cpp
 */

#include <iostream>
#include <cstdio>
#include <unistd.h>

class Kullanici {
public:
    virtual void yetkiKontrol(void) {
        std::cout << "[Kullanici] Temel kullanici fonksiyonu." << std::endl;
    }
};

class NormalKullanici : public Kullanici {
public:
    virtual void yetkiKontrol(void) {
        std::cout << "[NormalKullanici] Standart yetkili kullanici." << std::endl;
    }
};

class YoneticiKullanici : public Kullanici {
public:
    virtual void yetkiKontrol(void) {
        std::cout << "[+] [YoneticiKullanici] Vtable yonlendirmesi basarili! Yonetici metodu calisti." << std::endl;
    }
};

int main() {
    YoneticiKullanici yonetici;
    NormalKullanici   normal;
    char              tampon[16];

    // Her polimorfik nesnenin ilk 8 byte'ı kendi sınıfının vtable adresini tutar
    void *yonetici_vtable = *((void **)&yonetici);
    void *normal_vtable   = *((void **)&normal);

    printf("[*] YoneticiKullanici vtable adresi : %p\n", yonetici_vtable);
    printf("[*] NormalKullanici   vtable adresi : %p\n", normal_vtable);
    printf("[*] tampon adresi                   : %p\n", (void *)tampon);
    printf("[*] normal nesne adresi (vptr)      : %p\n\n", (void *)&normal);

    printf("[?] Tampon verisini girin: ");
    fflush(stdout);
    scanf("%s", tampon);

    // Derleyicinin statik çözümleme (devirtualization) yapmaması için
    // temel sınıf işaretçisi (Kullanici *) üzerinden sanal çağrı yapıyoruz
    Kullanici *k = &normal;
    std::cout << "\n[*] k->yetkiKontrol() sanal cagrisi yapiliyor..." << std::endl;
    k->yetkiKontrol();

    return 0;
}

# C/C++ Bellek Mimarisi: Vtable, Type Confusion ve Clang CFI Analizi (ROP, DOP, COOP, CHOP, CFOP)

**Yazar:** expo  
**Repo:** https://github.com/exploitbey/cpp-vtable-cfi-analysis

Bu çalışma; modern C ve C++ derleyicilerinin (GCC ve Clang/LLVM) çalışma zamanında nesneleri, sanal fonksiyon tablolarını (`vtable` / `vptr`), tip bilgilerini (`RTTI` / `std::type_info`) ve C++20 `coroutine` çerçevelerini bellekte nasıl konumlandırdığını, ayrıca **Control Flow Integrity (`-fsanitize=cfi`)** korumasının iç mimarisini ve sınırlarını incelemek amacıyla hazırlanmıştır.

---

## İçerik ve Laboratuvar Modülleri

### 1. Nesne Belleği, Use-After-Free (UAF) ve Type Confusion
- **Dosya:** `uaf_type_confusion.cpp`
- Glibc heap yöneticisinin (`ptmalloc` / `tcache`) serbest bırakılan (`delete`) aynı boyuttaki bellek bloklarını yeni nesnelere tahsis etmesiyle ortaya çıkan **Dangling Pointer** ve **Type Confusion** mekanizmasını gösterir.

### 2. Sanal Fonksiyon Tablosu (`vtable` & `vptr`) Mimarisi
- **Dosya:** `vtable_hijack.cpp`
- Polimorfik sınıflarda her nesnenin ilk 8 byte'ında yer alan `vptr` işaretçisinin GDB ve `nm -C` ile incelenmesini ve tablo yönlendirmesini gösterir.

### 3. Clang Forward-Edge CFI ve Bit Vektörü Doğrulaması
- **Dosya:** `cfi_rop_demo.c`
- Clang'in `ByteArrayBuilder` üzerinden oluşturduğu bit maskeleriyle dolaylı fonksiyon çağrılarını (`Forward-Edge`) nasıl denetlediğini, buna karşın yığın dönüş adreslerinin (`Backward-Edge`) neden Shadow Stack gerektirdiğini gösterir.

### 4. Data-Oriented Programming (DOP)
- **Dosya:** `cfi_dop_vm.c`
- Hiçbir fonksiyon işaretçisine dokunmadan ve CFI kurallarını ihlal etmeden, yalnızca veri işaretçilerinin (`veri_ptr`) manipülasyonuyla program durumunun nasıl değiştirilebileceğini gösterir.

### 5. Counterfeit Object-Oriented Programming (COOP)
- **Dosya:** `cfi_coop_demo.cpp`
- Aynı temel sınıftan (`Bilesen`) türeyen gerçek sınıfların geçerli `vtable` adreslerini kullanarak CFI bit vektörü kontrolünden geçen sahte nesne (fake object) zinciri kurulumunu gösterir.

### 6. Catch Handler Oriented Programming (CHOP)
- **Dosya:** `cfi_chop_demo.cpp`
- C++ istisna (`throw` / `catch`) mekanizmasında `__cxa_throw` fonksiyonuna iletilen `std::type_info*` işaretçisinin çalışma zamanı unwinder'ını (`libstdc++`) nasıl yönlendirdiğini gösterir.

### 7. Coroutine Frame-Oriented Programming (CFOP — C++20)
- **Dosya:** `cfi_cfop_coroutine.cpp`
- C++20 coroutine çerçevelerinin (`frame[0] = resume_ptr`, `frame[1] = destroy_ptr`) bellekteki yapısını ve `handle.resume()` çağrısının derleyici intrinsik davranışını inceler.

---

## Derleme

Tüm laboratuvar dosyalarını tek seferde derlemek için:

```bash
make
```

---

## Dosyalar

| Dosya | Açıklama |
| :--- | :--- |
| `uaf_type_confusion.cpp` | Heap Use-After-Free & Object Type Confusion Labı |
| `vtable_hijack.cpp` | C++ Vtable ve Vptr Bellek Düzeni Labı |
| `cfi_rop_demo.c` | Clang Forward-Edge CFI vs Backward-Edge Analizi |
| `cfi_dop_vm.c` | Data-Oriented Programming (DOP) Sanal Makine Labı |
| `cfi_coop_demo.cpp` | Counterfeit Object-Oriented Programming (COOP) Labı |
| `cfi_chop_demo.cpp` | Catch Handler Oriented Programming (CHOP) Labı |
| `cfi_cfop_coroutine.cpp` | C++20 Coroutine Frame-Oriented Programming (CFOP) Labı |
| `Makefile` | GCC ve Clang CFI derleme yapılandırması |

---

*Bu çalışma tamamen derleyici mimarisi, bellek güvenliği araştırmaları ve eğitim amacıyla hazırlanmıştır.*

# Heroes Vita – başlangıç iskeleti

Bu proje Sonic Heroes'u **çalıştırmaz**. Şu an iki şeyi sağlar:

1. Vita için VPK üreten, kendiliğinden çalışan bir derleme hattı (GitHub Actions).
2. Uygulama açılınca `ux0:data/heroes/` altındaki PC oyun dosyalarını (.one, .cl, .bin, .pac ...) tarar; sonucu ekrana ve `port_log.txt` dosyasına yazar.

.one okuyucu, model/texture yükleme ve render sonraki adımlarda bunun üstüne eklenecek.

> **Not:** Bu iskelet yazıldığı ortamda VitaSDK yoktu; Vita'ya özel kısım (`src/main.c`, `CMakeLists.txt`, workflow) derlenip cihazda denenmedi. İlk derlemede küçük bir düzeltme gerekebilir. Taşınabilir kısım (`gamedata.c`, `log.c`) bilgisayarda testten geçti.

## 1) VPK'yı bulutta derlemek (bilgisayara bir şey kurmadan)

1. github.com'da hesap aç ve yeni bir depo (repository) oluştur.
2. Bu zip'in içindekileri depoya yükle (*Add file → Upload files*). Gizli `.github` klasörünün de yüklendiğinden emin ol.
3. Depoda **Actions** sekmesini aç. "Build VPK" kendiliğinden çalışır (ilk seferde yaklaşık 5–10 dk).
4. Bitince çalıştırmanın sayfasında **Artifacts** altından `HeroesVita-vpk` dosyasını indir ve zip'ten çıkar.
5. Hata verirse hata metnini kopyalayıp gönder, birlikte düzeltiriz.

## 2) Yerelde derlemek (VitaSDK kuruluysa)

```
cmake -S . -B build
cmake --build build
```
Çıktı: `build/HeroesVita.vpk`

## 3) Vita'da kullanım

- VPK'yı VitaShell ile kur (HENkaku/Enso ile modlanmış Vita gerekir).
- PC kopyandaki `dvdroot` klasörünü `ux0:data/heroes/` içine kopyala. Sonuç: `ux0:data/heroes/dvdroot/...`
- Uygulamayı aç. **START**: çıkış, **ÜÇGEN**: yeniden tara.
- Log: `ux0:data/heroes/port_log.txt`

## Bilgisayarda test

```
gcc -std=gnu11 -Wall -Wextra -Isrc src/log.c src/gamedata.c tests/test_gamedata.c -o /tmp/t && /tmp/t
```

## Yasal not

Yalnızca kendi orijinal kopyanın dosyalarını kullan. Sega'nın kodunu veya oyun dosyalarını bu depoya koyma ve dağıtma.

# Su Deposu seviye ölçer (ESP32 + ESPHome)

HC-SR04 ultrasonik sensörle depo doluluğunu (% ve litre) ölçer. **Pompa kararını Home Assistant verir**; bu kart
yalnız ölçer, ayarları tutar ve doluluğu Tuya bulutuna raporlar.
Kimlik ve ağ bilgileri örnek değerlerle değiştirilmiştir.

## İlgili depolar
- Home Assistant yapılandırması ve otomasyonlar: [`ev-otomasyon-home-assistant`](https://github.com/metinakyel21-max/ev-otomasyon-home-assistant)
- Tesisat + ısı pompası kartı: [`tesisat-isipompasi-esp32s3`](https://github.com/metinakyel21-max/tesisat-isipompasi-esp32s3)

## Görevi
- Mesafeyi ölçer: medyan filtresi + `delta` + `heartbeat` (değişince ya da 30 sn'de bir gönderir).
- Doluluk ve su miktarını hesaplar (`seviye.h`).
- Web sayfasında kalibrasyon: depo boş/dolu mesafesi, pompa açma/kapatma yüzdesi, otomatik kontrol, azami pompa süresi.
- Wi-Fi koparsa yedek ağa geçebilir; Tuya bulutuna doluluk bildirir (Smart Life'ta görünür).

## Dosyalar
| Dosya | Görevi |
|---|---|
| `su-deposu-esp32.yaml` | ESPHome yapılandırması |
| `seviye.h` | Doluluk ve litre hesabı |
| `ha/otomasyon_taslak.yaml` | HA dolum pompası otomasyonu taslağı |
| `seri_oku.py` | Seri porttan kart çıktısını okuma yardımcısı |
| `secrets.example.yaml` | Gizli değer şablonu |

## Bağlantı (düz ESP32 WROOM)
| HC-SR04 | ESP32 |
|---|---|
| VCC | 5V (VIN) |
| GND | GND |
| Trig | GPIO25 |
| Echo | 1 kΩ → GPIO26; GPIO26 ile GND arasına 2 kΩ |

Echo 5 V verir, bölücü olmadan GPIO26 zarar görebilir. GPIO6–11 flash pinleridir, kullanmayın.

## Pompa kuralı (HA otomasyonu)
- Doluluk < açma seviyesi → röle AÇ; ≥ kapatma seviyesi → KAPAT.
- Sensör arızası ya da kart bağlantısı yok → KAPAT + bildirim.
- Pompa azami süreden uzun çalışırsa → KAPAT + bildirim.
- Pompayı açan tek yol "Otomatik Kontrol" açıkken çalışır.

## Kurulum
1. `secrets.example.yaml` dosyasını `secrets.yaml` olarak kopyalayıp doldurun.
2. `esphome run su-deposu-esp32.yaml` ile ilk yüklemeyi USB'den yapın; sonrası OTA.
3. HA'da cihaz keşfedilince `ha/otomasyon_taslak.yaml` içindeki röle ve bildirim varlık adlarını kendinizinkilerle değiştirip içe aktarın.
4. Web sayfasından (`http://su-deposu.local`) kalibrasyonu yapın.

## Güvenlik
- Web arayüzü parolasızdır; yalnızca güvenilir ağda kullanın veya `auth` ekleyin.

## Lisans
MIT, bkz. `LICENSE`.

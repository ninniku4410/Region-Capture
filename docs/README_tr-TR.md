# Region Capture · v1.0.0

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture, Windows için ücretsiz bir OBS Studio eklentisidir. Ekranda fareyle bir alan seçin; eklenti hedef pencereyi otomatik belirler ve pencere taşındığında seçilen alanı izler. Pencere kaybolursa masaüstü yakalamaya otomatik geçmez.

**Geliştirici tarafından Windows 10 64-bit ve OBS Studio 32.0.4 ile test edildi. Diğer sürümler doğrulanmadı. **

## Özellikler

Otomatik pencere algılama, hareket takibi ve seçimi temizleme. Büyük yakalama alanları ve bekleme resimleri OBS temel tuvaline oran korunarak küçültülür; küçük içerik büyütülmez.

## Kurulum (Windows 64-bit)

OBS’yi tamamen kapatın. Releases bölümünden `Region_Capture_Manual_v1.0.0.zip` dosyasını indirin, açın ve `obs-region-capture` klasörünü `C:\ProgramData\obs-studio\plugins\` dizinine kopyalayın. `bin\64bit\obs-region-capture.dll` ile `data\locale` içindeki 15 `.ini` dosyasını kontrol edip OBS’yi yeniden başlatın. Varsa `Region_Capture_Setup_v1.0.0.exe` yükleyicisi de kullanılabilir.

## Kullanım

OBS Kaynaklar bölümüne Region Capture ekleyin, Özellikler’i açın ve “Alan seçmek için ekranda sürükleyin” seçeneğine tıklayın. Alanı sürükleyin ve yeşil onayla tamamlayın. Esc, sağ tık veya iptal düğmesiyle vazgeçin. “Yakalama alanı seçimini temizle” hedef ve kırpma koordinatlarını sıfırlar.

## Bekleme resmi

Yerel PNG/JPEG dosyası seçin. Resim seçimden önce, seçim temizlendiğinde veya hedef pencere kapatıldığında görünür. Küçültme ve geçici kesintilerde çıktı şeffaftır. Boyutu ve konumu OBS’de ayarlayın; yakalamadan ayrı kaydedilir. Ayarı kaldırmak dosyayı silmez.

## Sınırlamalar

Masaüstü alanı yakalama modu yoktur. OBS’deki diğer ekran yakalama kaynakları masaüstünü gösterebilir. Pencere başlığı değişirse, pencere küçültülürse veya bazı oyunlarda yakalama durabilir. Pencere boyutu değiştiğinde kırpma alanı orantılı değişmez. Yayından önce yerel kayıtla test edin.

## Lisans

Ücretsiz ve açık kaynaklıdır; ilgili kaynak kod ve GNU GPL sürüm 2 lisans metni dâhildir. OBS Project veya XSplit’in resmî ürünü değildir. Çeviri düzeltmeleri memnuniyetle karşılanır.


## Geliştirmeyi destekleyin

Region Capture’ın tüm özellikleri, bağış yapılıp yapılmadığına bakılmaksızın ücretsizdir. Geliştirmeyi desteklemek isterseniz [gönüllü katkı seçeneklerine](../SUPPORT.md) bakın. Bağışlar ek özellik veya öncelikli destek sağlamaz.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)

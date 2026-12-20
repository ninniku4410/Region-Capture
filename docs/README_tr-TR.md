# Region Capture · v1.0.1

[English](../README.md) | [日本語](README_ja-JP.md) | [한국어](README_ko-KR.md) | [简体中文](README_zh-CN.md) | [繁體中文](README_zh-TW.md) | [Español](README_es-ES.md) | [Português (Brasil)](README_pt-BR.md) | [Русский](README_ru-RU.md) | [Deutsch](README_de-DE.md) | [Français](README_fr-FR.md) | [Polski](README_pl-PL.md) | [Türkçe](README_tr-TR.md) | [Bahasa Indonesia](README_id-ID.md) | [Italiano](README_it-IT.md) | [Tiếng Việt](README_vi-VN.md)

Region Capture, Windows için ücretsiz bir OBS Studio eklentisidir. Ekranda fareyle bir alan seçin; eklenti hedef pencereyi otomatik belirler ve pencere taşındığında seçilen alanı izler. Pencere kaybolursa masaüstü yakalamaya otomatik geçmez.

**Geliştirici tarafından Windows 10 64-bit ve OBS Studio 32.0.4 ile test edildi. Diğer sürümler doğrulanmadı. **

## Özellikler

Otomatik pencere algılama, hareket takibi ve seçimi temizleme. Büyük yakalama alanları ve bekleme resimleri OBS temel tuvaline oran korunarak küçültülür; küçük içerik büyütülmez.

## Kurulum (Windows 64-bit)

OBS’yi tamamen kapatın. Releases bölümünden `Region_Capture_Manual_v1.0.1.zip` dosyasını indirin, açın ve `obs-region-capture` klasörünü `C:\ProgramData\obs-studio\plugins\` dizinine kopyalayın. `bin\64bit\obs-region-capture.dll` ile `data\locale` içindeki 15 `.ini` dosyasını kontrol edip OBS’yi yeniden başlatın. Varsa `Region_Capture_Setup_v1.0.1.exe` yükleyicisi de kullanılabilir.

Yerel olarak derlediğiniz sürümü güncellerken DLL ile `obs-region-capture\data\locale\` içindeki 15 dil dosyasını aynı kaynak paketindeki dosyalarla birlikte değiştirin. Yalnızca DLL’yi kopyalamak yeni denetimlerin çevirilerini eksik bırakır. Birlikte verilen `Install-Windows.ps1` her ikisini de kurar.

**Gereksinimler:** OBS Studio 32 veya üzeri (64 bit). Daha eski OBS sürümleri eklentiyi yükleyemez.

**SmartScreen:** Yükleyici ve DLL kod imzalı olmadığından Windows SmartScreen uyarı gösterebilir. Dosyaları yalnızca resmî GitHub Releases sayfasından indirin ve `SHA256SUMS.txt` içindeki SHA256 değerleriyle karşılaştırın.

**Kaldırma:** Yükleyici sürümü: OBS'yi kapatın ve Windows Ayarlar > Uygulamalar bölümünden "Region Capture (OBS Plugin)" öğesini kaldırın. Manuel ZIP sürümü: OBS'yi kapatın ve `C:\ProgramData\obs-studio\plugins\obs-region-capture` klasörünü silin. Yalnızca Region Capture klasörü silinir; OBS, diğer eklentiler ve sahne koleksiyonları etkilenmez.

## Kullanım

OBS Kaynaklar bölümüne Region Capture ekleyin ve Özellikler’i açın. **Alan seçmek için ekranda sürükleyin** düğmesine basıp hedef pencere üzerinde bir dikdörtgen seçin. Yeşil ✓ veya Enter ile seçimi bitirin; iptal düğmesi, ×, sağ tık veya Esc ile vazgeçin.

**Yakalama alanını hemen uygula**, seçimin ne zaman uygulanacağını belirler.

- **Kapalı (varsayılan):** ✓ Özellikler penceresine döner. Üstteki önizlemede yeni alanı kontrol edip o penceredeki **OK** düğmesine basın. İptal, Esc veya Özellikler penceresini kapatmak uygulanmamış seçimi atar.
- **Açık:** ✓ alanı hemen uygular ve OBS’nin normal OK işlemiyle Özellikler penceresini kapatır.

Seçenek her kaynak için kaydedilir. Region Capture özelliklerinde kömür grisi arka plan, başlık ve önizleme çerçevesi bulunur; diğer kaynaklar OBS temasını korur. Uygulanana kadar aday yalnızca Özellikler içinde görülür, kaynak çıkışına gönderilmez. Ayrı onay penceresi yoktur.

Kontrol sırasında koordinatlar önizlemenin üstünde gösterilir; sayı alanları gizlenir ve varsayılanlar düğmesi devre dışı kalır. Tekrar sürükleyerek aday değiştirilir. Yakalama yöntemi, imleç ve bekleme resmi eskisi gibi değiştirilebilir, önizleme bunları yansıtır. **İptal** adayı atar ve Özellikler açıldığındaki ayarları geri yükler. **Yakalama alanı seçimini temizle** adayı, hedefi ve koordinatları temizler; bekleme resmi ayarını korur. Kontrol dışında sayı alanları doğrudan uygulanır.

## Bekleme resmi

Yerel PNG/JPEG dosyası seçin. Resim seçimden önce, seçim temizlendiğinde, özgün pencere küçültülmüşken veya kapatıldığında ya da pencerenin başlığı veya sınıfı değiştiğinde (örneğin bir tarayıcı sekmesi ayrıldığında) görünür. Geçici kesintilerde çıktı şeffaftır. Boyutu ve konumu OBS’de ayarlayın; yakalamadan ayrı kaydedilir. Ayarı kaldırmak dosyayı silmez.

## Sınırlamalar

Masaüstü alanı yakalama modu yoktur. OBS’deki diğer ekran yakalama kaynakları masaüstünü gösterebilir. Pencere başlığı değişirse, pencere küçültülürse veya bazı oyunlarda yakalama durabilir. Pencere boyutu değiştiğinde kırpma alanı orantılı değişmez. Yayından önce yerel kayıtla test edin.

- **Yeniden başlatmadan sonra:** Hedef pencere açıkken yalnızca OBS yeniden başlatılırsa yakalama devam eder. Hedef uygulama veya Windows yeniden başlatılırsa yakalama otomatik olarak geri gelmez (bekleme resmi veya saydam); bölgeyi yeniden seçin. Onun yerine asla başka bir pencere gösterilmez.
- **Aynı başlıklı pencereler:** OBS pencereleri benzersiz bir tanıtıcıyla değil başlık, sınıf ve yürütülebilir dosya adıyla bulur. Tam olarak aynı başlığa sahip başka bir pencere açıksa seçim reddedilir veya yalnızca bir pencere kalana kadar çıktı saydam olur. Çıktı gizliyken kaynak özelliklerinin en üstünde talimatlar içeren bir uyarı görünür.
- Başka sanal masaüstlerindekiler gibi gizli pencereler seçilemez.
- **Yakalama yöntemi:** Otomatik, OBS tarafından kullanılabilir olduğu bildirildiğinde WGC’yi tercih eder; aksi halde OBS’nin otomatik seçimini (genellikle BitBlt) kullanır. Siyah ekran her zaman bir hata olarak güvenilir biçimde algılanamaz. Sorun yaşarsanız BitBlt veya WGC’yi elle seçin. Bazı Windows sürümlerinde WGC sırasında sarı bir çerçeve görünebilir. Mevcut pencere/oyun yakalama kaynakları kendi ayarlarını korur.
- **Ses yakalanmaz.** Gerekirse ayrıca bir OBS ses kaynağı (ör. Uygulama Ses Yakalama) ekleyin.
- **İmleci yakala** ayarı, Region Capture'ın yeniden kullandığı mevcut oyun/pencere yakalama kaynağının imleç ayarını da değiştirir; değişiklik Region Capture kaldırıldıktan sonra da kalır.
- Tüm monitörleri kapsayan dikdörtgen 40 milyon pikseli aşarsa bölge seçilemez.

## Lisans

Ücretsiz ve açık kaynaklıdır; ilgili kaynak kod ve GNU GPL sürüm 2 lisans metni dâhildir. OBS Project'in resmî ürünü değildir. Çeviri düzeltmeleri memnuniyetle karşılanır.

Copyright (C) 2026 ninniku4410. GNU GPL sürüm 2 veya (tercihinize göre) daha sonraki herhangi bir sürüm altında, hiçbir garanti olmaksızın dağıtılır. Tüm paketler; derleme ve paketleme betikleri ile yükleyici betiği (`installer.iss`) dahil, eksiksiz karşılık gelen kaynak kodunu içerir. Üçüncü taraf bileşenler yalnızca OBS Studio'nun libobs kitaplığı (GPL-2.0-or-later), OBS ile gelen Qt 6 ve Microsoft Visual C++ çalışma zamanıdır; yükleyici Inno Setup ile oluşturulur.


## Geliştirmeyi destekleyin

Region Capture’ın tüm özellikleri, bağış yapılıp yapılmadığına bakılmaksızın ücretsizdir. Geliştirmeyi desteklemek isterseniz [gönüllü katkı seçeneklerine](../SUPPORT.md) bakın. Bağışlar ek özellik veya öncelikli destek sağlamaz.

[English reference (full documentation)](../README.md) · [LICENSE](../LICENSE)

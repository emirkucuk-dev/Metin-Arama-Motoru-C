#  Metin Arama Sistemi (Text Search Engine)

[cite_start]Bu proje, İzmir Bakırçay Üniversitesi  [cite_start]**BIL1203 – Mühendislikte Proje Yönetimi** [cite: 2] [cite_start]dersi kapsamında Grup 6 [cite: 4] tarafından geliştirilmiş modüler bir metin arama motorudur. 

[cite_start]Program, belirtilen bir dizindeki tüm metin (`.txt`) dosyalarını tarayarak, kullanıcının girdiği anahtar kelimeyi büyük/küçük harf duyarlılığı olmaksızın arar ve detaylı bir frekans/satır raporu sunar[cite: 19, 20].

## Proje Özellikleri

* **Dinamik Klasör Taraması:** Sadece tek bir dosya değil, belirtilen klasördeki tüm `.txt` uzantılı dosyalar otomatik olarak tespit edilir ve taranır.
* [cite_start]**Bellek Dostu Okuma (Memory Efficiency):** Dosyalar tamamen RAM'e yüklenmek yerine `fgets()` fonksiyonu ile **satır satır** okunur[cite: 27]. [cite_start]Bu sayede GB'larca büyüklükteki dosyalar bile bilgisayarı yormadan işlenebilir[cite: 28].
* [cite_start]**Gelişmiş String Analizi:** Arama işlemi büyük/küçük harf bağımsız (case-insensitive) olarak gerçekleştirilir (`tolower` ve pointer aritmetiği kullanılarak)[cite: 31].
* [cite_start]**Modüler Mimari:** Proje, sürdürülebilirlik ve ekip çalışmasına uygun olarak 3 ana modüle (Arayüz, Dosya İşleme, Arama Algoritması) ayrılmıştır[cite: 33].

##  Proje Dosya Yapısı

Proje, görev ayrımı prensibine (Separation of Concerns) uygun olarak tasarlanmıştır:

* `main.c`: Kullanıcı arayüzü, girdilerin alınması ve sonuçların formatlanarak ekrana basılması (Alp).
* `file_ops.c`: Klasör tarama motoru, dosyaların güvenli bir şekilde açılması ve satır satır belleğe alınması (Senin Kısmın).
* `search.c`: Gelen satırlar üzerinde string manipülasyonu ve kelime frekansının hesaplanması (Emine/Nisa).
* `proje.h`: Tüm modülleri birbirine bağlayan ortak başlık (header) dosyası.

##  Nasıl Çalıştırılır?

Projeyi kendi bilgisayarınızda derleyip çalıştırmak için sisteminizde bir C derleyicisi (örneğin GCC) kurulu olmalıdır.

**1. Depoyu Klonlayın:**
```bash
git clone [https://github.com/KULLANICI_ADIN/Metin-Arama-Motoru-C.git](https://github.com/KULLANICI_ADIN/Metin-Arama-Motoru-C.git)
cd Metin-Arama-Motoru-C

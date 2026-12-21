# GrowTech

GrowTech adalah prototipe sistem penyiraman tanaman otomatis berbasis Internet of Things (IoT). Sistem membaca kelembapan tanah, suhu, dan kelembapan udara. Pengguna dapat memantau data melalui aplikasi Blynk dan mengendalikan pompa dalam mode manual.

## Fitur

- Membaca kelembapan tanah melalui sensor analog.
- Membaca suhu menggunakan DS18B20.
- Membaca kelembapan udara menggunakan DHT11.
- Mengaktifkan atau mematikan pompa berdasarkan aturan otomatis.
- Menampilkan data dan status pompa pada LCD I2C 16x2.
- Mengirim data sensor ke dashboard Blynk.
- Mendukung mode otomatis dan manual melalui Blynk.

## Logika penyiraman otomatis

Pompa menyala ketika kedua kondisi berikut terpenuhi:

```text
Kelembapan tanah < 60%
DAN
(Suhu > 30°C ATAU kelembapan udara < 80%)
```

Ambang batas tersebut merupakan nilai awal dari prototipe. Sesuaikan dengan jenis tanaman, media tanam, dan hasil kalibrasi sensor.

## Komponen

- NodeMCU ESP8266 V3
- Sensor kelembapan tanah analog
- Sensor suhu DS18B20
- Sensor DHT11
- Modul relay 1 kanal
- Pompa air DC 5V
- LCD I2C 16x2
- Kabel jumper dan catu daya yang sesuai

## Pemetaan pin

| Komponen | Pin NodeMCU |
|---|---|
| DS18B20 data | D5 |
| DHT11 data | D3 |
| Relay pompa | D6 |
| Sensor kelembapan tanah analog | A0 |
| LCD I2C SDA/SCL | Pin I2C bawaan board (umumnya D2/D1) |

Pastikan tegangan sensor dan pompa sesuai spesifikasi komponennya. Gunakan rangkaian driver/relay yang sesuai dan jangan menghubungkan beban pompa langsung ke pin NodeMCU.

## Persiapan

1. Instal Arduino IDE.
2. Tambahkan dukungan board ESP8266 pada Arduino IDE.
3. Instal library `Blynk`, `OneWire`, `DallasTemperature`, `DHT sensor library`, dan `LiquidCrystal_I2C` melalui Library Manager.
4. Buka folder `src`.
5. Salin `secrets.example.h` menjadi `secrets.h`.
6. Isi kredensial Wi-Fi dan Blynk pada `secrets.h` milik Anda.
7. Sesuaikan `AIR_VALUE` dan `WATER_VALUE` berdasarkan hasil kalibrasi sensor.
8. Pilih board NodeMCU 1.0 (ESP-12E Module), pilih port yang benar, lalu unggah sketch `GrowTech.ino`.

## Konfigurasi Blynk

Buat template dan device pada Blynk IoT. Atur datastream virtual berikut agar sesuai dengan sketch:

| Virtual pin | Data |
|---|---|
| V1 | Suhu (°C) |
| V2 | Kelembapan tanah (%) |
| V3 | Kelembapan udara (%) |
| V4 | Mode otomatis (1) atau manual (0) |
| V5 | Kontrol pompa manual (1 = ON, 0 = OFF) |
| V6 | Status pompa (1 = ON, 0 = OFF) |

Masukkan Template ID, Template Name, Auth Token, SSID, dan password Wi-Fi ke `secrets.h`. Jangan unggah file tersebut ke GitHub.

## Kalibrasi sensor kelembapan tanah

Nilai `AIR_VALUE` dan `WATER_VALUE` pada sketch adalah contoh nilai awal. Catat nilai analog sensor pada kondisi media tanam kering dan basah, lalu masukkan hasilnya ke dalam sketch. Hasil persentase dapat berbeda bergantung pada sensor dan media tanam.

## Struktur repository

```text
GrowTech/
├── docs/
│   └── wiring.md
├── src/
│   ├── GrowTech.ino
│   └── secrets.example.h
├── .gitignore
└── README.md
```

## Kontribusi

Saran perbaikan dan pull request terbuka. Jelaskan perubahan yang diajukan dan pastikan kredensial pribadi tidak ikut terkirim.

## Lisensi

Belum ada lisensi yang ditetapkan. Hubungi pemilik repository sebelum menggunakan ulang kode untuk keperluan di luar pembelajaran atau pengembangan pribadi.

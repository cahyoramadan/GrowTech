# Wiring GrowTech

| Modul | Koneksi |
|---|---|
| Sensor kelembapan tanah | Output analog ke A0, VCC dan GND sesuai spesifikasi modul |
| DHT11 | DATA ke D3, VCC dan GND sesuai modul |
| DS18B20 | DATA ke D5, VCC dan GND. Pasang resistor pull-up 4.7 kΩ antara DATA dan VCC untuk konfigurasi sensor 3-kabel |
| Relay | IN ke D6, VCC dan GND sesuai spesifikasi modul |
| LCD I2C | SDA ke D2 dan SCL ke D1 pada pemetaan NodeMCU yang umum |
| Pompa DC | Hubungkan melalui kontak relay dan catu daya eksternal yang sesuai |

Catatan:
- Sketch mengasumsikan relay aktif-LOW.
- Periksa kembali pinout board dan modul yang digunakan.
- Jangan memberi daya pompa dari pin 3.3V NodeMCU.
- Pastikan ground bersama bila rangkaian dan modul memerlukannya.

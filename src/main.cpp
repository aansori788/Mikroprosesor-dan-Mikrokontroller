#define BLYNK_TEMPLATE_ID "TMPL6cS6YzpSr" // ID template Blynk yang digunakan
#define BLYNK_TEMPLATE_NAME "Coba 27 Juni 2026" // Nama template Blynk yang digunakan
#define BLYNK_AUTH_TOKEN "w-koh6NffNWGQJa0Fh-ZVJuDr1sKHdEv" // Token autentikasi Blynk untuk menghubungkan perangkat dengan aplikasi Blynk

#include <Arduino.h>                  //Fungsi dasar arduino
#include <Wire.h>                     //Fungsi untuk komunikasi I2C   
#include <LiquidCrystal_I2C.h>        //Fungsi untuk LCD I2C
#include <DHT.h>                      //Fungsi untuk sensor DHT11
//#include <WiFi.h>                     //Fungsi untuk koneksi WiFi    
#include <BlynkSimpleEsp32.h>         //Fungsi untuk koneksi Blynk dan wifi

const int DHTPIN = 4;                   //Pin sensor DHT11 menggunakan GPIO4 dan const int untuk memastikan nilai tidak berubah
const int DHTTYPE = DHT11;              //Tipe sensor DHT11 menggunakan konstanta DHT11 yang sudah didefinisikan di library DHT.h
const int TRIGPIN = 5;                  //Pin trig untuk sensor ultrasonik menggunakan GPIO5 dan const int untuk memastikan nilai tidak berubah
const int ECHOPIN = 18;                 //Pin echo untuk sensor ultrasonik menggunakan GPIO18 dan const int untuk memastikan nilai tidak berubah
const char* ssid = "Nusapala Berkah Autonomous";              //Nama WiFi yang akan digunakan untuk koneksi
const char* password = "nppnba123";      //Password WiFi yang akan digunakan untuk koneksi
LiquidCrystal_I2C lcd(0x27, 16, 2);     //Inisialisasi LCD I2C dengan alamat 0x27 dan ukuran 16x2 
DHT dht(DHTPIN, DHTTYPE);               //Inisialisasi sensor DHT11 dengan pin dan tipe yang sudah ditentukan 



void setup() {
    // Inisialisasi Serial Monitor dengan baud rate 115200
    // Digunakan untuk debug — lihat output di Serial Monitor VS Code
    Serial.begin(115200);

    Serial.println("Konek wifi dulu yeee....");
    // WiFi.begin(ssid, password); // Menghubungkan ke WiFi dengan SSID dan password yang sudah ditentukan

    // // Tunggu hingga koneksi WiFi berhasil
    // while (WiFi.status() != WL_CONNECTED) {
    //     delay(500);
    //     Serial.print(".");
    // }  
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password); // Menghubungkan ke Blynk dengan token autentikasi dan kredensial WiFi   

    // Setelah koneksi berhasil, cetak alamat IP yang diberikan oleh router
    Serial.println("");
    Serial.println("Yeeee Konekkkk");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP()); // Menampilkan alamat IP lokal ESP32 di Serial Monitor  


    // Inisialisasi I2C dengan pin default ESP32
    // SDA = GPIO21, SCL = GPIO22 (sudah default, tidak perlu ubah)
    Wire.begin();

    // Inisialisasi LCD dan nyalakan backlight
    lcd.init();
    lcd.backlight();

    // Inisialisasi sensor DHT11
    dht.begin();

    // Set pin ultrasonik
    pinMode(TRIGPIN, OUTPUT); // TRIG = kirim sinyal → OUTPUT
    pinMode(ECHOPIN, INPUT);  // ECHO = terima sinyal → INPUT
}

void loop() {
    Blynk.run(); // Menjalankan Blynk untuk menjaga koneksi tetap aktif
    // ── Baca DHT11 ──────────────────────────────
    // Membaca nilai kelembaban dari sensor DHT11
    // float humidity    = dht.readHumidity();

    // // Membaca nilai suhu dalam Celsius dari sensor DHT11
    // float temperature = dht.readTemperature();

    // // Cek apakah pembacaan gagal (sensor tidak merespons)
    // if (isnan(humidity) || isnan(temperature)) {
    //     Serial.println("Gagal membaca sensor DHT11!");
    //     return; // Ulangi loop dari awal jika gagal
    // }

        // ── Baca DHT11 — dinonaktifkan sementara ────
    // Aktifkan kembali setelah sensor DHT11 tersedia
    float humidity    = 32.5;    //set hasil dari pembacaan DHT11 ke 32.5 sementara, untuk menghindari error saat sensor belum tersedia
    float temperature = 25.0;    //set hasil dari pembacaan DHT11 ke 25.0 sementara, untuk menghindari error saat sensor belum tersedia



// ── Baca Ultrasonik ─────────────────────────
    // Pastikan TRIG dalam kondisi LOW sebelum mulai
    digitalWrite(TRIGPIN, LOW);
    delayMicroseconds(2);

    // Kirim pulsa HIGH selama 10 mikrodetik ke TRIG
    // Ini memicu sensor untuk mengirim gelombang ultrasonik
    digitalWrite(TRIGPIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIGPIN, LOW);

    // Ukur durasi pulsa ECHO dalam mikrodetik
    // pulseIn() menunggu pin ECHO jadi HIGH lalu ukur durasinya
    long duration = pulseIn(ECHOPIN, HIGH, 30000); // timeout 30ms untuk menghindari hang jika tidak ada objek

    // Hitung jarak dalam cm
    // Rumus: jarak = (durasi × kecepatan suara) / 2
    // Kecepatan suara = 0.034 cm/mikrodetik, dibagi 2 karena pulsa pergi-balik
    float distance = duration * 0.034 / 2;

// ── Tampilan LCD ─────────────────────────────
    // Hapus tampilan LCD sebelumnya supaya tidak overlap
    lcd.clear();

    // ── Baris pertama LCD: Suhu dan Kelembaban ──
    // Set kursor ke kolom 0, baris 0 (baris pertama)
    lcd.setCursor(0, 0);
    lcd.print("T:");
    lcd.print(temperature, 1); // angka 1 = 1 desimal
    lcd.print("C ");
    lcd.print("H:");
    lcd.print(humidity, 1); // tampilkan dengan angka 1 desimal
    lcd.print("%");

    // ── Baris kedua LCD: Jarak ──────────────────
    // Set kursor ke kolom 0, baris 1 (baris kedua)
    lcd.setCursor(0, 1);
    lcd.print("Jarak: ");
    lcd.print(distance, 1);
    lcd.print(" cm");

// ── Timestamp ────────────────────────────────
    // Hitung jam, menit, detik sejak ESP32 menyala
    unsigned long sekarang = millis() / 1000;
    int jam    = sekarang / 3600;
    int menit  = (sekarang % 3600) / 60;
    int detik  = sekarang % 60;

    Serial.print("[");
    if (jam < 10) Serial.print("0");
    Serial.print(jam);
    Serial.print(":");
    if (menit < 10) Serial.print("0");
    Serial.print(menit);
    Serial.print(":");
    if (detik < 10) Serial.print("0");
    Serial.print(detik);
    Serial.print("] ");

// ── Debug Serial Monitor ─────────────────────
    // Cetak semua nilai ke Serial Monitor untuk debugging
    Serial.print("Suhu: ");
    Serial.print(temperature);
    Serial.print("C | Lembab: ");
    Serial.print(humidity);
    Serial.print("% | Jarak: ");
    Serial.print(distance);
    Serial.println(" cm");

    Blynk.virtualWrite(V0, temperature);    // Mengirim nilai suhu ke Virtual Pin V0 di Blynk
    Blynk.virtualWrite(V1, humidity);       // Mengirim nilai kelembaban ke Virtual Pin V1 di Blynk
    Blynk.virtualWrite(V2, distance);       // Mengirim nilai jarak ke Virtual Pin V2 di Blynk

    // Tunggu 1 detik sebelum pembacaan berikutnya
    // DHT11 butuh minimal 1 detik antar pembacaan
    delay(1000);
}
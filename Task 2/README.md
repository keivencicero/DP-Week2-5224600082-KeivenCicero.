# DP-Week2-[5224600082]-[Keiven Cicero Nathaniel Djandry]

**Game Concept:** Space Wave Survival

## Step 1 - Core Loop

Konsep game ini adalah pertahanan pesawat luar angkasa melawan gelombang musuh (Wave Defense).
Core loop dari game ini adalah:

1. Sistem memunculkan musuh berdasarkan level _wave_ (Radar Phase).
2. Sistem mengeksekusi pertempuran berdasarkan kekuatan pemain melawan jumlah musuh (Combat Phase).
3. Pemain menerima _Scrap_ (uang) dari bangkai musuh yang kalah (Salvage Phase).
4. Pemain menggunakan _Scrap_ untuk memperkuat senjata pesawat (Upgrade Phase).
5. Ulangi proses ke _wave_ berikutnya sampai batas maksimal tercapai atau pesawat hancur.

## Step 2 - Invariants

Langkah-langkah yang tidak boleh berubah urutannya adalah:

1. _Wave Generation_ (Memunculkan musuh)
2. _Combat Resolution_ (Menghitung musuh yang mati dan _damage_ yang diterima)
3. _Reward Calculation_ (Menambahkan uang)
4. _Upgrade / Shop_ (Fase belanja)

Jika urutan ini diubah (misalnya _Reward Calculation_ dilakukan sebelum _Combat Resolution_), maka pemain bisa mendapatkan uang dari musuh yang belum tentu bisa mereka kalahkan, sehingga merusak _state_ permainan.

## Step 3 - Mutable Elements

Bagian yang dapat diubah (_mutable_) tanpa merusak struktur game adalah:

1. **Enemy Spawn Formula:** Berapa banyak musuh yang muncul di setiap _wave_ (Linear, Eksponensial, atau Random).
2. **Combat Logic:** Rumus perhitungan seberapa banyak musuh yang mati akibat serangan pemain.
3. **Reward Formula:** Jumlah bonus _scrap_ yang didapat di akhir setiap _wave_.
4. **Upgrade Prices:** Harga _upgrade_ dan seberapa besar kekuatan (_power_) yang ditambahkan ke pemain.

## Step 4 - Mandatory Reflection

**1. What is the invariant structure of your game?**
Struktur _invariant_ dalam game saya adalah urutan eksekusi metode di dalam fungsi `PlayWave()`. Siklus ini mutlak: Radar (Deteksi) -> Combat (Pertempuran) -> Salvage (Hadiah) -> Upgrade (Belanja).

**2. What parts are mutable?**
Bagian yang _mutable_ adalah kalkulasi matematika dan variabel di dalamnya. Ini diwakili oleh implementasi konkrit dari antarmuka (_Interface_) seperti `LinearWaveGenerator`, `StandardCombat`, dan `ScrapReward`.

**3. If you wanted to add a new feature, which class would change?**
Jika saya ingin menambahkan fitur baru, misalnya mekanik musuh tipe _Boss_, saya akan membuat kelas baru (misalnya `BossWaveGenerator`) yang mewarisi `IWaveGenerator`, lalu mengubah `ICombatSystem` untuk mengenali tipe musuh baru. Kelas inti `GameSession` sama sekali tidak perlu diubah.

**4. If you changed the loop order, what would break?**
Jika saya menukar urutan urutan eksekusi, misalnya fase _Upgrade_ ditempatkan sebelum _Radar_ di ronde pertama, pemain tidak akan memiliki kesempatan untuk membeli _upgrade_ dari hasil membunuh musuh ronde sebelumnya dengan efisien. Lebih fatal lagi jika _Salvage_ dihitung sebelum _Combat_, sistem akan error karena jumlah musuh yang mati belum dikalkulasi.

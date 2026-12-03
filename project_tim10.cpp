// ============================================================================
//  D3 MI STARTUP & ACADEMIC TYCOON : Mission to Sidang TA
//  Game teks (text-based) C++ dengan simulasi perangkat IoT (LED, Buzzer, Tombol)
//
//  KONSEP UMUM:
//  - Pemain menjalani 3 semester. Tiap semester berisi beberapa "fase" cerita.
//  - Di tiap fase pemain memilih opsi -> mempengaruhi statistik (IPK, Energi,
//    Stres, Koin) dan "jejak keputusan" (variabel bool) yang terbawa ke semester
//    berikutnya.
//  - Game Over jika IPK < 2.00 atau Stres >= 100%.
// ============================================================================

// ------------------------- LIBRARY YANG KITA DIPAKAI ----------------------------
#include <iostream>   // cout, cin, getline  -> input & output di layar
#include <string>     // tipe data string
#include <iomanip>    // setw, setprecision, fixed, left -> merapikan output
#include <cstdlib>    // rand(), srand(), system(), exit()
#include <ctime>      // time(0) -> bibit angka acak
#include <cmath>      // floor() -> pembulatan
#include <cctype>     // isdigit() -> cek apakah karakter adalah angka

// Kode khusus buat sistem operasi (supaya program jalan di Windows maupun Linux/Mac)
#ifdef _WIN32
    #include <windows.h>   // Sleep(), fungsi console Windows
#else
    #include <unistd.h>    // usleep()
#endif
using namespace std;

// -------------------------UNTUK PENGATURAN TAMPILAN -----------------------------
bool warnaAktif      = true;   // warna ANSI ON/OFF
bool animasiAktif    = true;   // animasi (jeda/efek ketik) ON/OFF
int  kecepatanKetik  = 8;      // jeda per huruf (milidetik) pada efek ketik

// Variabel penampung kode warna. Isinya diatur oleh fungsi aturWarna().
string RESET, MERAH, HIJAU, KUNING, BIRU, UNGU, CYAN, PUTIH, ABU;

// ============================================================================
//  FUNGSI TAMPILAN DASAR
// ============================================================================

// tampilkanLogo(): mencetak logo ASCII Art judul game + gambar laptop.
// R"ASCII( ... )ASCII" = raw string, supaya karakter \ dan " tidak perlu di-escape.
void tampilkanLogo() {
    cout << CYAN << R"ASCII(
     ____  _____    _    ____  _     ___ _   _ _____ 
    |  _ \| ____|  / \  |  _ \| |   |_ _| \ | | ____|
    | | | |  _|   / _ \ | | | | |    | ||  \| |  _|  
    | |_| | |___ / ___ \| |_| | |___ | || |\  | |___ 
    |____/|_____/_/   \_\____/|_____|___|_| \_|_____|
     ____  _   _ ______     _______     _____  ____  
    / ___|| | | |  _ \ \   / /_ _\ \   / / _ \|  _ \ 
    \___ \| | | | |_) \ \ / / | | \ \ / / | | | |_) |
     ___) | |_| |  _ < \ V /  | |  \ V /| |_| |  _ < 
    |____/ \___/|_| \_\ \_/  |___|  \_/  \___/|_| \_\
)ASCII" << RESET;

    cout << KUNING << R"ASCII(
          .------------------------------.
          |  .------------------------.  |
          |  | > mulai_kuliah();      |  |
          |  | > ipk  = 4.00;         |  |
          |  | > misi = "Sidang TA";  |  |
          |  '------------------------'  |
          '------------------------------'
        /__________________________________\
       /____________________________________\
)ASCII" << RESET;

    cout << PUTIH << "\n             STARTUP & ACADEMIC TYCOON" << RESET << endl;
    cout << HIJAU << "               Mission to Sidang TA" << RESET << endl;
}

// aturWarna(aktif): mengisi variabel warna dengan kode ANSI escape (\033[...m).
// Jika aktif = false, semua warna dikosongkan sehingga teks tampil polos.
void aturWarna(bool aktif) {
    if (aktif) {
        RESET  = "\033[0m";     // kembali ke warna normal
        MERAH  = "\033[1;31m";  // bahaya / buruk
        HIJAU  = "\033[1;32m";  // aman / bagus
        KUNING = "\033[1;33m";  // waspada
        BIRU   = "\033[1;34m";  // informasi sistem
        UNGU   = "\033[1;35m";  // nama tokoh saat dialog
        CYAN   = "\033[1;36m";  // judul & input
        PUTIH  = "\033[1;37m";  // penekanan
        ABU    = "\033[0;90m";  // teks redup (LED mati, petunjuk)
    } else {
        RESET = MERAH = HIJAU = KUNING = BIRU = UNGU = CYAN = PUTIH = ABU = "";
    }
}

// aktifkanANSIWindows(): di Windows, terminal harus "dinyalakan" dulu agar
// kode warna ANSI terbaca (flag 0x0004 = ENABLE_VIRTUAL_TERMINAL_PROCESSING).
// Di Linux/Mac fungsi ini kosong (tidak melakukan apa-apa).
void aktifkanANSIWindows() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &mode)) {
        SetConsoleMode(hOut, mode | 0x0004);  
    }
#endif
}

// jeda(ms): menghentikan program sementara selama 'ms' milidetik.
// Tidak jalan jika animasi dimatikan. Sleep() untuk Windows, usleep() (mikrodetik) untuk Linux.
void jeda(int ms) {
    if (!animasiAktif) return;
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

// bersihLayar(): menghapus isi layar terminal ("cls" Windows, "clear" Linux/Mac).
void bersihLayar() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ============================================================================
//  DATA TOKOH & VARIABEL GLOBAL GAME
// ============================================================================
const string KAMPUS  = "Universitas Lampung";
const string DOSEN   = "Pak Dwi";    
const string ASISTEN = "Kak Arafi & Kak Dimas";   
const string TEMAN_A = "Haya gemec";
const string TEMAN_B = "Renanda imup";
const string TEMAN_C = "Daffa gantenk";

// --- Statistik utama pemain ---
string namaPemain = "Mahasiswa";
double ipk        = 4.00;   // IPK awal sempurna, hanya bisa turun
int    energi     = 100;    // 0-100
int    stres      = 0;      // 0-100 (100 = burnout)
int    koin       = 0;      // mata uang untuk belanja di kantin

// --- Progres game ---
int    semesterSekarang = 1;
bool   gameOver         = false;
string alasanGameOver   = "";

// --- Variabel tambahan untuk strategi ---
int kesiapanUjian = 0;   // "skor tersembunyi": makin tinggi, makin aman saat ujian
int sisaKopi      = 3;   // jatah Tombol Kopi per semester
int sisaIstirahat = 2;   // jatah tidur siang per semester

string namaProyek = "-"; // ide startup/proyek yang dipilih tim
int bebanProyek   = 1;   // 1 = mudah, 2 = sedang, 3 = sulit

// --- "Jejak keputusan": flag (bool) yang terbawa antar-semester ---
// Inilah inti sistem sebab-akibat game: pilihan lama mempengaruhi kejadian baru.
bool punyaRelasi      = false; 
bool sudahBacaModul   = false;
bool ketinggalanInfo  = false; 
bool timSolid         = false; 
bool timPasif         = false;  
bool kerjaSolo        = false;  
bool skillDebug       = false;  
bool pernahContek     = false;  
bool sudahBackup      = false;  

// --- Inventaris Kantin (ARRAY paralel: indeks yang sama = item yang sama) ---
const int JUMLAH_ITEM = 3;
string namaItem[JUMLAH_ITEM]  = {"Kopi Ekstra", "Modul Praktikum", "Nasi Kucing Kantin"};
int    hargaItem[JUMLAH_ITEM] = {15, 30, 10};   // harga dalam koin
int    stokItem[JUMLAH_ITEM]  = {0, 0, 0};      // jumlah yang dimiliki

// --- Tips yang muncul acak di layar loading (ARRAY) ---
string tipsLoading[4] = {
    "Tips: Tombol Kopi menambah energi, tapi jangan berlebihan!",
    "Tips: Keputusan di Semester 1 memengaruhi Semester 2 dan 3.",
    "Tips: Selalu backup proyekmu. Laptop bisa rusak kapan saja.",
    "Tips: LED merah berkedip = kondisi bahaya. Segera ambil tindakan!"
};

// ============================================================================
//  FUNGSI BANTU (UTILITAS) UNTUK OUTPUT & INPUT
// ============================================================================

// garis(simbol, panjang): mencetak garis pemisah. Contoh: garis('=', 50)
// string(n, c) membuat string berisi karakter c sebanyak n kali.
void garis(char simbol = '=', int panjang = 50) {
    cout << string(panjang, simbol) << endl;
}

// ketik(teks, ms): efek mesin ketik. Mencetak teks huruf demi huruf,
// 'flush' memaksa huruf langsung tampil, lalu jeda sejenak.
void ketik(const string& teks, int ms) {
    for (size_t i = 0; i < teks.length(); i++) {
        cout << teks[i] << flush;
        jeda(ms);
    }
}

// cerita(teks): satu baris narasi cerita (dengan efek ketik).
void cerita(const string& teks) {
    cout << "  ";
    ketik(teks, kecepatanKetik);
    cout << endl;
}

// dialog(pembicara, teks): satu baris dialog tokoh.
// Nama tokoh berwarna ungu, lalu ucapannya dengan efek ketik.
void dialog(const string& pembicara, const string& teks) {
    cout << "  " << UNGU << pembicara << RESET << ": ";
    ketik(teks, kecepatanKetik);
    cout << endl;
}

// tekanEnter(): menjeda program sampai pemain menekan ENTER.
// Jika input habis/ditutup (getline gagal) program keluar dengan aman.
void tekanEnter() {
    cout << ABU << "\n  [Tekan ENTER untuk lanjut]" << RESET;
    string sisa;
    if (!getline(cin, sisa)) exit(0);
}

// bacaPilihan(minimal, maksimal): membaca pilihan menu dengan validasi.
// - Input dibaca sebagai string (getline) supaya tidak error jika pemain mengetik huruf.
// - Hanya diterima 1 karakter angka dalam rentang minimal..maksimal.
// - Jika salah, diulang terus (while true) sampai valid. Mengembalikan angka pilihan.
int bacaPilihan(int minimal, int maksimal) {
    string masukan;
    while (true) {
        cout << CYAN << "\n  Pilihanmu [" << minimal << "-" << maksimal << "]: " << RESET;
        if (!getline(cin, masukan)) exit(0);
        if (masukan.length() == 1 && isdigit((unsigned char)masukan[0])) {
            int angka = masukan[0] - '0';   // ubah karakter '3' menjadi angka 3
            if (angka >= minimal && angka <= maksimal) return angka;
        }
        cout << MERAH << "  Input tidak valid, coba lagi." << RESET << endl;
    }
}

// loadingBar(label, langkah, msPerLangkah): animasi progress bar [####----] 40%.
// '\r' (carriage return) mengembalikan kursor ke awal baris sehingga bar
// terlihat "bergerak" pada baris yang sama.
void loadingBar(const string& label, int langkah, int msPerLangkah) {
    for (int i = 0; i <= langkah; i++) {
        int persen = i * 100 / langkah;
        cout << "\r  " << label << " [" << HIJAU << string(i, '#') << RESET
             << string(langkah - i, '-') << "] " << setw(3) << persen << "%" << flush;
        jeda(msPerLangkah);
    }
    cout << endl;
}

// barTeks(nilai, panjang): membuat bar statistik berbentuk teks, misal [#####---].
// nilai 0-100 diubah menjadi jumlah '#' sesuai panjang bar.
string barTeks(int nilai, int panjang) {
    int isi = nilai * panjang / 100;
    return "[" + string(isi, '#') + string(panjang - isi, '-') + "]";
}

// judulAdegan(kode, judul): membersihkan layar lalu menampilkan kotak judul adegan.
void judulAdegan(const string& kode, const string& judul) {
    bersihLayar();
    cout << CYAN;
    garis('=', 50);
    cout << "  " << kode << endl;
    cout << "  " << judul << endl;
    garis('=', 50);
    cout << RESET;
}

// predikatIPK(nilai): mengubah angka IPK menjadi predikat teks (percabangan if-else if).
string predikatIPK(double nilai) {
    if (nilai >= 3.50)      return "Sangat Memuaskan";
    else if (nilai >= 3.00) return "Memuaskan";
    else if (nilai >= 2.50) return "Cukup";
    else                    return "Perlu Perbaikan";
}

// ============================================================================
//  SIMULASI PERANGKAT IoT : BUZZER & LED
// ============================================================================

// buzzer(kali): simulasi buzzer. Mencetak "BEEP!" sebanyak 'kali'.
// '\a' = karakter bell, membunyikan beep asli di sebagian terminal.
void buzzer(int kali) {
    cout << MERAH << "  [BUZZER] ";
    for (int i = 0; i < kali; i++) {
        cout << "BEEP! \a" << flush;
        jeda(250);
    }
    cout << RESET << endl;
}

// levelBahaya(): menentukan level kondisi pemain -> 0 hijau, 1 kuning, 2 merah.
// Berdasarkan IPK, stres, dan energi (operator logika || = "atau").
int levelBahaya() {
    if (ipk < 2.50 || stres >= 80) return 2;                    // merah
    if (ipk < 3.00 || stres >= 50 || energi < 25) return 1;     // kuning
    return 0;                                                   // hijau
}

// cetakLED(level, nyala): mencetak 3 lampu LED (hijau, kuning, merah).
// Lampu yang menyala hanya lampu pada 'level', lainnya redup. 'nyala' dipakai
// untuk efek kedip (bergantian true/false).
void cetakLED(int level, bool nyala) {
    string warna[3] = {HIJAU, KUNING, MERAH};
    for (int i = 0; i < 3; i++) {
        if (i == level && nyala) cout << warna[i] << "(O)" << RESET << " ";
        else                     cout << ABU << "( )" << RESET << " ";
    }
}

// tampilLED(kedip): menampilkan LED sesuai level bahaya saat ini.
// Jika kedip = true dan level merah, LED berkedip 6 kali (animasi) dulu.
void tampilLED(bool kedip) {
    int level = levelBahaya();
    string label[3] = {"AMAN - IPK terkendali", "WASPADA", "BAHAYA!"};
    string warna[3] = {HIJAU, KUNING, MERAH};

    if (kedip && level == 2) {
        for (int i = 0; i < 6; i++) {
            cout << "\r  LED   : ";
            cetakLED(level, i % 2 == 0);          // genap = nyala, ganjil = mati
            cout << warna[level] << "BAHAYA!            " << RESET << flush;
            jeda(200);
        }
    }
    cout << "\r  LED   : ";
    cetakLED(level, true);
    cout << warna[level] << label[level] << RESET << "        " << endl;
}

// ============================================================================
//  STATUS & PENGELOLAAN STATISTIK
// ============================================================================

// tampilStatus(): panel status karakter (ditampilkan di awal setiap adegan).
// Warna tiap statistik ditentukan operator ternary (kondisi ? a : b).
void tampilStatus() {
    string wIpk    = (ipk >= 3.00)  ? HIJAU : ((ipk >= 2.50)  ? KUNING : MERAH);
    string wEnergi = (energi >= 50) ? HIJAU : ((energi >= 25) ? KUNING : MERAH);
    string wStres  = (stres < 40)   ? HIJAU : ((stres < 70)   ? KUNING : MERAH);

    garis('=', 50);
    cout << "  " << PUTIH << namaPemain << RESET
         << "   |   Semester " << semesterSekarang << " dari 3" << endl;
    garis('-', 50);
    cout << "  IPK    : " << wIpk << ipk << RESET << "   (minimal lulus 2.00)" << endl;
    cout << "  Energi : " << wEnergi << barTeks(energi, 20) << " " << energi << "%" << RESET << endl;
    cout << "  Stres  : " << wStres  << barTeks(stres, 20)  << " " << stres  << "%" << RESET << endl;
    cout << "  Koin   : " << KUNING << koin << RESET << " koin" << endl;
    tampilLED(false);
    garis('=', 50);
}

// batasiNilai(): menjaga statistik tetap di batas wajar (clamping).
// Energi & stres 0-100, IPK 0.00-4.00, koin tidak boleh negatif.
// IPK juga dibulatkan 2 desimal supaya tidak muncul 1.9999999.
void batasiNilai() {
    if (energi > 100) energi = 100;
    if (energi < 0)   energi = 0;
    if (stres > 100)  stres = 100;
    if (stres < 0)    stres = 0;
    if (ipk > 4.00)   ipk = 4.00;
    if (ipk < 0.00)   ipk = 0.00;
    ipk = floor(ipk * 100 + 0.5) / 100;   // bulatkan 2 desimal
    if (koin < 0)     koin = 0;
}

// periksaStatus(): memeriksa kejadian khusus setelah statistik berubah.
// - Energi habis -> pemain tumbang (pulih 30%, stres +15, IPK -0.10).
// - IPK < 2.00 atau stres >= 100 -> gameOver = true beserta alasannya.
void periksaStatus() {
    if (energi <= 0 && !gameOver) {
        cout << MERAH << "\n  !! Energi habis! Kamu tumbang dan dibawa ke klinik kampus." << RESET << endl;
        buzzer(1);
        energi = 30;
        stres += 15;
        ipk -= 0.10;
        batasiNilai();
        cout << "  Dampak tumbang: Energi pulih ke 30%, Stres +15, IPK -0.10" << endl;
    }
    if (ipk < 2.00) {
        gameOver = true;
        alasanGameOver = "IPK-mu jatuh di bawah 2.00 (batas minimal kelulusan).";
    } else if (stres >= 100) {
        gameOver = true;
        alasanGameOver = "Stres mencapai 100%. Kamu mengalami BURNOUT.";
    }
}

// cetakDampak(nama, nilai, naikItuBaik, pecahan): mencetak satu potongan dampak,
// misal "Energi +10". Hijau jika dampaknya baik, merah jika buruk.
// - naikItuBaik: true utk energi/IPK/koin, false utk stres (stres naik = buruk).
// - pecahan: true jika angkanya desimal (IPK).
// Mengembalikan true bila ada yang dicetak (nilai berubah), false jika tidak.
bool cetakDampak(const string& nama, double nilai, bool naikItuBaik, bool pecahan) {
    if (nilai > -0.0001 && nilai < 0.0001) return false;   // tidak berubah
    bool baik = (nilai > 0) == naikItuBaik;
    cout << (baik ? HIJAU : MERAH) << nama << " ";
    if (nilai > 0) cout << "+";
    if (pecahan) cout << nilai;
    else         cout << (int)nilai;
    cout << RESET << "   ";
    return true;
}

// efek(...): FUNGSI PALING PENTING. Semua pilihan pemain memanggil fungsi ini
// untuk mengubah statistik sekaligus.
// Parameter: dEnergi, dStres, dIpk (perubahan), dKoin & dPersiapan (opsional, default 0).
// Langkah: simpan nilai lama -> ubah nilai -> batasiNilai() -> tampilkan ringkasan
// dampak -> periksaStatus() -> animasi LED/buzzer jika level bahaya berubah.
void efek(int dEnergi, int dStres, double dIpk, int dKoin = 0, int dPersiapan = 0) {
    int    ledLama    = levelBahaya();
    int    energiLama = energi;
    int    stresLama  = stres;
    int    koinLama   = koin;
    double ipkLama    = ipk;

    energi        += dEnergi;
    stres         += dStres;
    ipk           += dIpk;
    koin          += dKoin;
    kesiapanUjian += dPersiapan;
    batasiNilai();

    // Tampilkan ringkasan dampak (nilai sebenarnya setelah dibatasi)
    cout << "\n  " << ABU << "Dampak:" << RESET << " ";
    bool adaDampak = false;
    adaDampak = cetakDampak("Energi",    energi - energiLama, true,  false) || adaDampak;
    adaDampak = cetakDampak("Stres",     stres - stresLama,   false, false) || adaDampak;
    adaDampak = cetakDampak("IPK",       ipk - ipkLama,       true,  true)  || adaDampak;
    adaDampak = cetakDampak("Koin",      koin - koinLama,     true,  false) || adaDampak;
    adaDampak = cetakDampak("Persiapan", dPersiapan,          true,  false) || adaDampak;
    if (!adaDampak) {
        cout << ABU << "tidak ada perubahan langsung (tapi efeknya bisa muncul nanti!)" << RESET;
    }
    cout << endl;

    periksaStatus();   // tumbang? game over?

    // Jika warna LED berubah, tampilkan animasi (+ buzzer jika jadi merah)
    int ledBaru = levelBahaya();
    if (ledBaru != ledLama) {
        cout << "\n  " << PUTIH << ">> Indikator LED berubah!" << RESET << endl;
        tampilLED(true);
        if (ledBaru == 2) buzzer(2);
    }
}

// ============================================================================
//  AKSI WAKTU LUANG : KOPI, TIDUR SIANG, KANTIN
// ============================================================================

// tombolKopi(): simulasi tombol fisik IoT. Ketik K + ENTER untuk "menekan".
// Cangkir 1-2: energi +25, stres +2. Cangkir ke-3: kafein berlebihan
// (energi +10, stres +10). Jatah terbatas 3x per semester.
void tombolKopi() {
    cout << "\n  " << CYAN << "[IoT] Tombol Kopi (simulasi tombol fisik)" << RESET << endl;
    if (sisaKopi <= 0) {
        cout << MERAH << "  Mesin kopi kosong! Jatah kopi semester ini sudah habis." << RESET << endl;
        return;
    }
    cout << "  Jatah kopi tersisa : " << sisaKopi << endl;
    cout << "  Ketik K lalu ENTER untuk MENEKAN tombol (ENTER saja = batal): ";
    string masukan;
    if (!getline(cin, masukan)) exit(0);
    if (masukan != "K" && masukan != "k") {
        cout << "  Kamu mengurungkan niat minum kopi." << endl;
        return;
    }
    cout << KUNING << "  *KLIK!*" << RESET << endl;
    loadingBar("Menyeduh kopi", 15, 80);

    bool cangkirBiasa = (sisaKopi > 1);   // cangkir ke-3 = kafein berlebihan
    sisaKopi--;
    if (cangkirBiasa) {
        cout << "  Slurp... kamu merasa segar kembali!" << endl;
        efek(25, 2, 0.0);
    } else {
        cout << MERAH << "  Kafein berlebihan! Jantungmu berdebar kencang..." << RESET << endl;
        efek(10, 10, 0.0);
    }
}

// istirahatSebentar(): tidur siang. Energi +20, stres -10, tetapi skor
// persiapan ujian -1 (waktu belajar berkurang). Jatah 2x per semester.
void istirahatSebentar() {
    if (sisaIstirahat <= 0) {
        cout << MERAH << "\n  Tidak ada waktu luang lagi semester ini!" << RESET << endl;
        return;
    }
    sisaIstirahat--;
    cout << "\n  Kamu merebahkan diri sebentar... ZzZzZ" << endl;
    loadingBar("Tidur siang", 15, 80);
    cout << "  Segar! Tapi waktu belajarmu berkurang." << endl;
    efek(20, -10, 0.0, 0, -1);
}
//DAFFA HAFIZH DANENDRA

// kantinshop(): toko kantin kampus. Menampilkan daftar item (dari array),
// pemain memilih item, program cek koin cukup atau tidak:
// cukup -> koin dikurangi & stok bertambah; kurang -> pembelian gagal.
// Perulangan while(true) berhenti saat pemain memilih [4] Kembali.
void kantinshop (){
    while (true){
        judulAdegan("KANTIN KAMPUS",
                    "Tempat membeli segala kebutuhan mahasiswa");
        
        cout << "\n Koin Tersedia: "
         << KUNING << koin << " koin" << RESET << endl;

        cout << "\n ==== DAFTAR MENU KANTIN ====\n";

        // Perulangan for menampilkan semua item dari array
        for (int i = 0; i < JUMLAH_ITEM; i++ ){
            cout << " [" << i + 1 << "] "
                << left << setw(22) << namaItem[i]
                << " Harga: " << hargaItem[i]
                << " koin"
                << " | Stok: " << stokItem[i]
                << endl;
        }
        cout << "\n [4] Kembali ke waktu luang" << endl;
        
        int pilihan = bacaPilihan(1,4);

        if (pilihan == 4){
            cout << "\n Kamu meninggalkan kantin. \n";
            return;
        }

        int indeks = pilihan - 1;   // pilihan 1-3 -> indeks array 0-2
        cout << "\n Kamu memilih: "
            << namaItem[indeks] << endl;
        
        cout << " Koin kamu: "
            << koin << " koin" << endl;

        if (koin >= hargaItem[indeks]) {

            koin -= hargaItem[indeks];

            stokItem[indeks]++;

            cout << HIJAU
                << "\n PEMBELIAN BERHASIL HAHAYYY"
                << RESET << endl;

            cout << " item dibeli : "
                << namaItem[indeks] << endl;

            cout << " stok sekarang: "
                << stokItem[indeks] << endl;

            cout << " sisa koin: "
                << koin << " koin" << endl;
            }else{

                cout << MERAH
                    << "\n PEMBELIAN GAGAL !"
                    << RESET << endl;

                cout << " koin tidak mencukupi." << endl;

                 cout << " koin dibutuhkan: "
                    << hargaItem[indeks] << endl;
                
                cout << " koin tersedia: "
                    << koin << endl;
             }

             tekanEnter();
    }
}

// menuWaktuLuang(keterangan): menu "waktu luang" yang muncul di sela cerita.
// Pemain bisa minum kopi, tidur siang, atau ke kantin berulang kali, dan
// keluar dengan memilih [1] Lanjut. Memakai switch-case untuk memilih aksi.
void menuWaktuLuang(const string & keterangan) {
    while (true) {
        judulAdegan("WAKTU LUANG", keterangan);
        tampilStatus();
        cout << "\n  Apa yang ingin kamu lakukan?" << endl;
        cout << "  [1] Lanjut ke kegiatan berikutnya" << endl;
        cout << "  [2] Tekan Tombol Kopi        (jatah: " << sisaKopi << ")" << endl;
        cout << "  [3] Tidur siang              (jatah: " << sisaIstirahat << ")" << endl;
        cout << "  [4] Kantin Kampus (Shop)" << endl;

        int pilihan = bacaPilihan(1, 4);
        if (pilihan == 1) return;

        switch (pilihan) {
            case 2: tombolKopi();        break;
            case 3: istirahatSebentar(); break;
            case 4: kantinshop();        break;
        }
        if (gameOver) return;
        tekanEnter();
    }
}

// ============================================================================
//  MENU AWAL: PEMBUKA, CARA BERMAIN, PENGATURAN, MENU UTAMA, NAMA, PROLOG
// ============================================================================

// layarPembuka(): layar intro. Tampil logo, tes perangkat IoT (LED menyala
// berurutan hijau-kuning-merah), buzzer, loading bar, dan tips acak
// (rand() % 4 = angka acak 0-3 untuk memilih elemen array tipsLoading).
void layarPembuka() {
    bersihLayar();
    tampilkanLogo();

    cout << "\n  " << BIRU << "[IoT] Menguji perangkat..." << RESET << endl;
    for (int i = 0; i < 3; i++) {          
        cout << "\r  LED   : ";
        cetakLED(i, true);
        cout << flush;
        jeda(350);
    }
    cout << HIJAU << " OK" << RESET << endl;
    buzzer(1);
    loadingBar("Memuat game", 25, 50);

    cout << "\n  " << ABU << tipsLoading[rand() % 4] << RESET << endl;
    tekanEnter();
}

// caraBermain(): halaman petunjuk tujuan, statistik, perangkat IoT, dan tips.
void caraBermain() {
    judulAdegan("CARA BERMAIN", "Baca dulu sebelum mulai!");
    cout << "\n  " << PUTIH << "TUJUAN" << RESET << endl;
    cout << "  Bertahan 3 semester dengan IPK >= 2.00 dan Stres < 100%." << endl;
    cout << "\n  " << PUTIH << "STATISTIK" << RESET << endl;
    cout << "  IPK    : awal 4.00. Turun jika nilai buruk. < 2.00 = GAME OVER" << endl;
    cout << "  Energi : awal 100%. Habis dipakai tugas & begadang." << endl;
    cout << "           Jika 0% kamu tumbang (stres naik, IPK turun)." << endl;
    cout << "  Stres  : awal 0%. Jika mencapai 100% = BURNOUT (GAME OVER)" << endl;
    cout << "  Koin   : didapat dari mini-game, ditukar di Kantin (Bagian 2)" << endl;
    cout << "\n  " << PUTIH << "PERANGKAT IoT (SIMULASI)" << RESET << endl;
    cout << "  LED    : " << HIJAU << "Hijau" << RESET << " = aman | " << KUNING << "Kuning" << RESET
         << " = waspada | " << MERAH << "Merah berkedip" << RESET << " = bahaya" << endl;
    cout << "  Tombol Kopi : ketik K lalu ENTER untuk menambah energi" << endl;
    cout << "  Buzzer      : muncul saat bahaya, gagal, atau Game Over" << endl;
    cout << "\n  " << PUTIH << "TIPS" << RESET << endl;
    cout << "  Setiap keputusan punya konsekuensi di tahap berikutnya!" << endl;
    cout << "  Pilih dengan mengetik angka lalu tekan ENTER." << endl;
    tekanEnter();
}

// pengaturan(): menu untuk menyalakan/mematikan warna ANSI dan animasi.
// Tanda '!' membalik nilai bool (true <-> false).
void pengaturan() {
    while (true) {
        judulAdegan("PENGATURAN", "Sesuaikan tampilan terminalmu");
        cout << "\n  Contoh warna: " << MERAH << "MERAH " << HIJAU << "HIJAU "
             << KUNING << "KUNING" << RESET << endl;
        cout << ABU << "  (Jika muncul simbol aneh seperti [1;31m, matikan warna)" << RESET << endl;
        cout << "\n  [1] Warna ANSI : " << (warnaAktif ? "ON" : "OFF") << endl;
        cout << "  [2] Animasi    : " << (animasiAktif ? "ON" : "OFF") << endl;
        cout << "  [3] Kembali" << endl;

        int pilihan = bacaPilihan(1, 3);
        if (pilihan == 1) {
            warnaAktif = !warnaAktif;
            aturWarna(warnaAktif);
        } else if (pilihan == 2) {
            animasiAktif = !animasiAktif;
        } else {
            return;
        }
    }
}

// menuUtama(): menu utama (Mulai / Cara Bermain / Pengaturan / Keluar).
// Pilihan 1 -> return (keluar dari menu, game dimulai). Pilihan 4 -> exit(0).
void menuUtama() {
    while (true) {
        bersihLayar();
        cout << CYAN;
        garis('=', 50);
        cout << "   D3 MI STARTUP & ACADEMIC TYCOON" << endl;
        cout << "   Mission to Sidang TA" << endl;
        garis('=', 50);
        cout << RESET;
        cout << "\n  [1] Mulai Game" << endl;
        cout << "  [2] Cara Bermain" << endl;
        cout << "  [3] Pengaturan (warna & animasi)" << endl;
        cout << "  [4] Keluar" << endl;

        int pilihan = bacaPilihan(1, 4);
        switch (pilihan) {
            case 1: return;
            case 2: caraBermain(); break;
            case 3: pengaturan();  break;
            case 4:
                cout << "\n  Sampai jumpa, semoga sukses kuliahnya!" << endl;
                exit(0);
        }
    }
}

// inputNama(): meminta nama pemain (maksimal 15 huruf, substr() memotong
// jika kepanjangan). Jika dikosongkan, nama tetap "Mahasiswa".
void inputNama() {
    bersihLayar();
    cout << CYAN;
    garis('=', 50);
    cout << "   PENDAFTARAN MAHASISWA BARU" << endl;
    garis('=', 50);
    cout << RESET;
    cout << "\n  Siapa namamu, calon Ahli Madya Komputer? " << endl;
    cout << "  Nama (maks. 15 huruf): ";
    string masukan;
    if (!getline(cin, masukan)) exit(0);
    if (masukan.length() > 15) masukan = masukan.substr(0, 15);
    if (!masukan.empty()) namaPemain = masukan;
}

// prolog(): cerita pembuka dan penjelasan misi permainan.
void prolog() {
    judulAdegan("PROLOG", "Selamat Datang, Mahasiswa Baru!");
    cout << endl;
    cerita("Halo, " + namaPemain + "! Kamu baru diterima di D3 Manajemen");
    cerita("Informatika, " + KAMPUS + ".");
    cerita("Impianmu: lulus tepat waktu dan menjalani Sidang TA.");
    cerita("Jalannya panjang: tugas, praktikum, deadline, dan kopi.");
    cout << "\n  " << PUTIH << "MISI KAMU:" << RESET << endl;
    cout << "   - Jaga IPK minimal 2.00 sampai akhir Semester 3" << endl;
    cout << "   - Jaga Stres di bawah 100% (100% = Burnout)" << endl;
    cout << "   - Kelola Energi dan koin dengan cerdas" << endl;
    tekanEnter();
}

// catatKeputusan(): merangkum "jejak keputusan" pemain di akhir semester.
// Tiap flag bool yang bernilai true dicetak: hijau [+] = baik,
// kuning [~] = netral, merah [-] = buruk.
void catatKeputusan() {
    cout << "\n  Jejak keputusanmu (terbawa ke semester berikutnya):" << endl;
    if (punyaRelasi)      cout << HIJAU  << "   [+] Punya relasi pertemanan di kampus" << RESET << endl;
    if (sudahBacaModul)   cout << HIJAU  << "   [+] Disiplin membaca modul" << RESET << endl;
    if (timSolid)         cout << HIJAU  << "   [+] Tim yang kompak dan rajin" << RESET << endl;
    if (sudahBackup)      cout << HIJAU  << "   [+] Kebiasaan backup proyek" << RESET << endl;
    if (skillDebug)       cout << HIJAU  << "   [+] Skill debugging meningkat" << RESET << endl;
    if (kerjaSolo)        cout << KUNING << "   [~] Terbiasa bekerja sendirian" << RESET << endl;
    if (ketinggalanInfo)  cout << MERAH  << "   [-] Sering ketinggalan info kampus" << RESET << endl;
    if (timPasif)         cout << MERAH  << "   [-] Tim yang pasif" << RESET << endl;
    if (pernahContek)     cout << MERAH  << "   [-] Pernah menyalin kode (risiko integritas)" << RESET << endl;
}

// ============================================================================
//  SEMESTER 1  (6 fase)
// ============================================================================

// ---------------------------------------------------------------- FASE 1 ---
// faseOrientasi(): hari pertama kuliah. 3 pilihan menentukan flag:
//  [1] ikut semua sesi -> punyaRelasi (membuka opsi "ajak teman" di Fase 2)
//  [2] baca modul      -> sudahBacaModul (bonus di sidang)
//  [3] pulang cepat    -> ketinggalanInfo (hukuman telat di Fase 3)
void faseOrientasi() {
    judulAdegan("SEMESTER 1 | FASE 1 dari 6", "Hari Pertama: Orientasi Mahasiswa Baru");
    tampilStatus();
    cout << endl;
    cerita("Pagi pertama di " + KAMPUS + ".");
    cerita("Gerbang kampus ramai oleh ratusan mahasiswa baru.");
    cerita("Panitia mengumumkan: sesi inti, sesi kenalan, dan sesi sore.");
    dialog(DOSEN, "Ciee masuk UNILA. Selamat bersenang-senang nyak semester 1. PRENGG ");
    dialog(DOSEN, "Semester akhir nanti kita buat proyek C++ ya. Tim nya 4 orang. jangan ganjil, nanti yang genapin setan");

    cout << "\n  Bagaimana caramu menjalani orientasi?" << endl;
    cout << "  [1] Ikut SEMUA sesi & aktif berkenalan   (seru, tapi capek)" << endl;
    cout << "  [2] Ikut sesi inti, lalu baca modul DDP (hemat tenaga)" << endl;
    cout << "  [3] Izin pulang cepat & istirahat penuh   (aman...?)" << endl;

    int pilihan = bacaPilihan(1, 3);
    cout << endl;
    switch (pilihan) {
        case 1:
            cerita("Kamu berkenalan dengan " + TEMAN_A + ", " + TEMAN_B + ", dan " + TEMAN_C +" (sekelas denganmu).");
            cerita("Kontak WhatsApp bertambah, tapi kakimu pegal luar biasa.");
            punyaRelasi = true;
            efek(-15, 5, 0.0);

            break;
        case 2:
            cerita("Setelah sesi inti, kamu pulang dan membaca modul DDP.");
            cerita("Kamu jadi paham alur materi: variabel, percabangan, perulangan.");
            sudahBacaModul = true;
            efek(-5, 0, 0.0, 0, 1);
            break;
        case 3:
            cerita("Kamu pulang cepat dan tidur nyenyak. Energimu utuh!");
            cerita("Sayang, jadwal praktikum diumumkan di sesi sore tadi...");
            ketinggalanInfo = true;
            efek(0, 0, 0.0);
            break;
    }
    if (gameOver) return;
    tekanEnter();
    menuWaktuLuang("Orientasi hari pertama selesai");
}

// ---------------------------------------------------------------- FASE 2 ---
// faseTim(): membentuk tim proyek + memilih ide startup.
//  - Opsi 1 (ajak teman) TERKUNCI jika tidak punyaRelasi (while + continue).
//  - Opsi 2 tim acak: rand() % 2 -> 50% timSolid, 50% timPasif.
//  - Opsi 3 kerja solo: capek tapi persiapan +2.
//  - Lalu pilih ide proyek -> mengisi namaProyek & bebanProyek (1/2/3).
void faseTim() {
    judulAdegan("SEMESTER 1 | FASE 2 dari 6", "Membentuk Tim Proyek DDP");
    tampilStatus();
    cout << endl;
    cerita("Hari ke-5. " + DOSEN + " membagikan tugas besar semester:");
    cerita("bentuk TIM 4 ORANG dan bangun 'startup mini' berupa program C++.");
    dialog(DOSEN, "Pilih temen yg bisa diajak kerja sama, Jangan yang cuma numpang nama ajaa.");

    cout << "\n  Bagaimana kamu membentuk tim?" << endl;
    cout << "  [1] Ajak " << TEMAN_A << " , " << TEMAN_B << ", dan " << TEMAN_C << " (kenalan dari orientasi)";
    if (!punyaRelasi) cout << MERAH << " [TERKUNCI]" << RESET;

    cout << endl;
    cout << "  [2] Terima tim acak dari dosen         (untung-untungan)" << endl;
    cout << "  [3] Kerjakan sendiri, tak mau bergantung" << endl;

    int pilihan;
    while (true) {
        pilihan = bacaPilihan(1, 3);
        if (pilihan == 1 && !punyaRelasi) {
            cout << MERAH << "  Kamu belum kenal siapa pun! Pilih opsi lain." << RESET << endl;
            continue;
        }
        break;
    }

    cout << endl;
    switch (pilihan) {
        case 1:
            cerita(TEMAN_A + " jago koding, " + TEMAN_C + " jago MTK, " + TEMAN_B + " emm y bgs . Hebatt!");
            timSolid = true;
            efek(-5, -5, 0.0, 0, 1);
            break;
        case 2:
            if (rand() % 2 == 0) {      // 50% beruntung, 50% apes
                cerita("Timmu ternyata rajin dan komunikatif. Kamu beruntung!");
                timSolid = true;
                efek(-5, 2, 0.0);
            } else {
                cerita("Tiga anggotamu sulit dihubungi dan sering menghilang...");
                timPasif = true;
                efek(-10, 12, 0.0);
            }
            break;
        case 3:
            dialog(DOSEN, "serius sendiri aja? Kalo gitu bukan kelompok dong.");
            cerita("Kamu menerima tantangan itu dengan percaya diri.");
            kerjaSolo = true;
            efek(-20, 10, 0.0, 0, 2);
            break;
    }
    if (gameOver) return;
    tekanEnter();

    // ---- Keputusan lanjutan: memilih ide proyek / startup ----
    judulAdegan("SEMESTER 1 | FASE 2 (lanjutan)", "Memilih Ide Startup");
    tampilStatus();
    cout << endl;
    cerita("Sekarang pilih IDE STARTUP proyekmu. Makin sulit, makin banyak");
    cerita("ilmu yang didapat, tapi makin besar tenaga dan stres kamu terkuras.");
    cout << "\n  [1] Kalkulator IPK Mini      (mudah, ilmu secukupnya)" << endl;
    cout << "  [2] Kasir Kantin Digital     (sedang, seimbang)" << endl;
    cout << "  [3] Smart Kos IoT Simulator  (sulit, ilmu maksimal)" << endl;

    pilihan = bacaPilihan(1, 3);
    cout << endl;
    switch (pilihan) {
        case 1:
            namaProyek = "Kalkulator IPK Mini";
            bebanProyek = 1;
            cerita("Aman dan sederhana. Tidak ada yang terlalu dipusingkan.");
            efek(0, -2, 0.0);
            break;
        case 2:
            namaProyek = "Kasir Kantin Digital";
            bebanProyek = 2;
            cerita("Ide yang realistis dan bisa dipakai kantin kampus!");
            efek(-5, 3, 0.0, 0, 1);
            break;
        case 3:
            namaProyek = "Smart Kos IoT Simulator";
            bebanProyek = 3;
            cerita("Ide ambisius! Lampu, sensor, dan buzzer virtual.");
            efek(-10, 8, 0.0, 0, 2);
            break;
    }
    if (gameOver) return;
    tekanEnter();
    menuWaktuLuang("Tim & ide proyek sudah ditentukan");
}

// tampilKodeError(): menampilkan potongan kode C++ yang sengaja error
// (lupa titik koma di baris 4) untuk soal praktikum.
void tampilKodeError() {
    cout << ABU;
    cout << "   1| #include <iostream>" << endl;
    cout << "   2| using namespace std;" << endl;
    cout << "   3| int main() {" << endl;
    cout << "   4|     cout << \"Halo Dunia\"" << endl;
    cout << "   5|     return 0;" << endl;
    cout << "   6| }" << endl;
    cout << RESET;
    cout << MERAH << "   error: expected ';' before 'return'" << RESET << endl;
}

// ---------------------------------------------------------------- FASE 3 ---
// fasePraktikum(): praktikum pertama dengan kode error.
//  - Jika ketinggalanInfo (Fase 1) -> telat, IPK -0.10 (konsekuensi berantai).
//  - Pilihan: debug sendiri (skillDebug), tanya asisten, atau menyalin kode
//    (pernahContek -> bisa ketahuan di UAS).
void fasePraktikum() {
    judulAdegan("SEMESTER 1 | FASE 3 dari 6", "Praktikum Pertama: Error Misterius");
    tampilStatus();
    cout << endl;

    // Konsekuensi berantai dari keputusan di Fase 1
    if (ketinggalanInfo) {
        cerita("Kamu salah ruangan dan telat 20 menit karena jadwal terlewat!");
        dialog(ASISTEN, "Kok telat? nilai nya dikurangin ya. saya lagi betmut.");
        efek(-5, 8, -0.10);
        if (gameOver) return;
        tekanEnter();
        judulAdegan("SEMESTER 1 | FASE 3 dari 6", "Praktikum Pertama: Error Misterius");
        tampilStatus();
        cout << endl;
    }

    cerita("Soal praktikum: tampilkan 'Halo Dunia' ke layar.");
    cerita("Mudah, kan? Tapi kodemu menolak berjalan...");
    cout << endl;
    tampilKodeError();

    cout << "\n  Apa yang kamu lakukan?" << endl;
    cout << "  [1] Debug sendiri, baca pesan error pelan-pelan" << endl;
    cout << "  [2] Bertanya kepada " << ASISTEN << " (asisten lab)" << endl;
    cout << "  [3] Salin kode teman di sebelah (cepat!)" << endl;

    int pilihan = bacaPilihan(1, 3);
    cout << endl;
    switch (pilihan) {
        case 1:
            cerita("Kamu membaca error baris demi baris... Ketemu! Titik koma!");
            cerita("Rasanya puas sekali menemukan bug-nya sendiri.");
            skillDebug = true;
            efek(-10, 6, 0.0, 0, 2);
            break;
        case 2:
            if (ketinggalanInfo) {
                dialog(ASISTEN, "Hmm... makanya jangan telat. Lihat baris 4 tuh.");
                efek(-3, 2, 0.0, 0, 1);
            } else {
                dialog(ASISTEN, "Coba lihat baris 4. Apa coba yang salah?.");
                efek(-3, -3, 0.0, 0, 1);
            }
            break;
        case 3:
            cerita("Selesai dalam semenit! Tapi hatimu tidak tenang...");
            cerita("Kamu tidak benar-benar paham apa yang salah.");
            pernahContek = true;
            efek(0, 3, 0.0, 0, -1);
            break;
    }
    if (gameOver) return;
    tekanEnter();
    menuWaktuLuang("Praktikum pertama selesai");
}

// ---------------------------------------------------------------- FASE 4 ---
// faseProyek(): tugas besar. Strategi: begadang / cicil+Git / tunda H-1.
// Besarnya biaya energi/stres dipengaruhi kondisi tim (timSolid, timPasif,
// kerjaSolo) dan bebanProyek. Opsi cicil+Git mengaktifkan sudahBackup.
void faseProyek() {
    judulAdegan("SEMESTER 1 | FASE 4 dari 6", "Tugas Besar: Perang Melawan Deadline");
    tampilStatus();
    cout << endl;
    cerita("Deadline proyek '" + namaProyek + "' tinggal 5 hari lagi.");
    if (timSolid)       cerita("Timmu solid: tugas terbagi rata dan grup chat ramai.");
    else if (timPasif)  cerita("Timmu pasif: grup chat sepi, tugas menumpuk di kamu.");
    else if (kerjaSolo) cerita("Kamu sendirian: semua modul harus kamu tulis sendiri.");

    cout << "\n  Bagaimana strategimu mengerjakan proyek?" << endl;
    cout << "  [1] Begadang kebut sampai pagi    (boros energi)" << endl;
    cout << "  [2] Cicil rapi + Git/Drive        (rapi, ada versioning)" << endl;
    cout << "  [3] Tunda dulu, kebut H-1         (santai... untuk sekarang)" << endl;

    int pilihan = bacaPilihan(1, 3);
    cout << endl;

    // Proyek yang lebih sulit membutuhkan tenaga tambahan
    int bebanTambahan = (bebanProyek - 1) * 5;

    switch (pilihan) {
        case 1: {
            int dE = -35, dS = 12;
            if (timSolid)  { dE += 15; dS -= 4; }   // kerja dibagi
            if (kerjaSolo) { dE -= 5;  dS += 3; }   // semua sendirian
            if (timPasif)  { dS += 3; }
            dE -= bebanTambahan;
            cerita("Kamu begadang ditemani lagu dan mie instan sampai subuh.");
            cerita("Kode jadi... tapi filenya hanya ada di satu laptop.");
            efek(dE, dS, 0.0, 0, 2);
            break;
        }
        case 2: {
            int dE = -12 - (bebanTambahan * 3 / 5), dS = 4;
            double dI = 0.0;
            if (kerjaSolo) dS += 2;
            if (timPasif) {
                dS += 6;
                dI = -0.05;
                cerita("Anggota tim pasif, jadi ada fitur yang kurang lengkap.");
            }
            cerita("Kamu menulis kode sedikit demi sedikit dan rutin commit ke Git.");
            cerita("Semua file juga tersimpan aman di cloud.");
            sudahBackup = true;
            efek(dE, dS, dI, 0, 2);
            break;
        }
        case 3:
            cerita("Kamu menunda... lalu panik di H-1 dan menulis kode terburu-buru.");
            cerita("Hasilnya jalan, tapi banyak bagian yang asal jadi.");
            efek(-25 - bebanTambahan, 14, -0.10);
            break;
    }
    if (gameOver) return;
    tekanEnter();
    menuWaktuLuang("Proyek hampir rampung. Dua hari menuju pengumpulan");
}

// ---------------------------------------------------------------- FASE 5 ---
// faseInsidenLaptop(): kejadian laptop blue screen (manajemen risiko).
//  - Restore backup: TERKUNCI jika !sudahBackup.
//  - Pinjam laptop teman: TERKUNCI jika tidak punya relasi/tim.
//  - Tulis ulang dari nol: selalu bisa, tapi paling melelahkan.
void faseInsidenLaptop() {
    judulAdegan("SEMESTER 1 | FASE 5 dari 6", "Insiden: Layar Biru Kematian!");
    tampilStatus();
    cout << endl;
    cerita("H-2 pengumpulan. Kamu menyalakan laptop... dan muncul layar biru!");
    cerita("BLUE SCREEN OF DEATH. File proyek tidak bisa dibuka.");
    cerita("Inilah pentingnya manajemen risiko dalam dunia IT.");

    bool adaTeman = (punyaRelasi || timSolid);

    cout << "\n  Apa yang kamu lakukan?" << endl;
    cout << "  [1] Restore dari backup Git/Drive";
    if (!sudahBackup) cout << MERAH << " [TERKUNCI: tidak punya backup]" << RESET;
    cout << endl;
    cout << "  [2] Tulis ulang dari nol semalaman" << endl;
    cout << "  [3] Pinjam laptop teman";
    if (!adaTeman) cout << MERAH << " [TERKUNCI: tidak ada teman dekat]" << RESET;
    cout << endl;

    int pilihan;
    while (true) {
        pilihan = bacaPilihan(1, 3);
        if (pilihan == 1 && !sudahBackup) {
            cout << MERAH << "  Kamu tidak punya backup! Pilih opsi lain." << RESET << endl;
            continue;
        }
        if (pilihan == 3 && !adaTeman) {
            cout << MERAH << "  Kamu tidak punya teman yang bisa dipinjami laptop." << RESET << endl;
            continue;
        }
        break;
    }

    cout << endl;
    switch (pilihan) {
        case 1:
            cerita("Kamu clone ulang repositori. Dan semua file kembali dalam 5 menit!");
            cerita("Kebiasaan backup-mu menyelamatkan semester ini.");
            efek(-3, -5, 0.0, 0, 1);
            break;
        case 2:
            cerita("Kamu mengetik ulang semuanya sampai pagi. Mata kamu berubah seperti panda parah.");
            if (sudahBackup) cerita("(Padahal kamu punya backup tapi... ya sudahlah.)");
            efek(-30, 15, -0.05, 0, 1);
            break;
        case 3:
            if (timSolid) {
                cerita("Rekan timmu memberimu pinjaman laptop dan ikut membantu mengetik.");
                efek(-8, 2, 0.0);
            } else {
                cerita("Temanmu meminjamkan laptopnya, tapi kamu harus kerja ekstra.");
                efek(-12, 6, 0.0);
            }
            break;
    }
    if (gameOver) return;
    tekanEnter();
    menuWaktuLuang("Malam sebelum UAS. Siapkan dirimu!");
}

// ---------------------------------------------------------------- FASE 6 ---
// faseUAS(): ujian akhir Semester 1. Penalti IPK dihitung dari kesiapanUjian
// (skor akumulasi dari semua keputusan sebelumnya), lalu ditambah penalti dari
// energi rendah, stres tinggi, dan kemungkinan ketahuan menyalin (40%).
// Di akhir ditampilkan hasil semester & jejak keputusan (catatKeputusan).
void faseUAS() {
    judulAdegan("SEMESTER 1 | FASE 6 dari 6", "Ujian Akhir Semester (UAS)");
    tampilStatus();
    cout << endl;
    cerita("Hari yang ditakuti tiba: UAS Dasar-Dasar Pemrograman sudah didepan mata.");
    cerita("Soalnya: menelusuri kode, mencari bug, dan membuat program kecil.");
    cout << endl;
    loadingBar("Mengerjakan soal ujian", 25, 90);

    // Penalti IPK ditentukan oleh skor persiapan (hasil keputusan sebelumnya)
    double penalti;
    if (kesiapanUjian >= 6)      penalti = 0.05;
    else if (kesiapanUjian >= 4) penalti = 0.20;
    else if (kesiapanUjian >= 2) penalti = 0.40;
    else                         penalti = 0.70;

    int tambahanStres = 0;
    cout << "\n  Skor persiapan ujianmu: " << CYAN << kesiapanUjian << RESET
         << ABU << "  (6 ke atas = sangat siap)" << RESET << endl;

    // Kondisi fisik & mental saat ujian
    if (energi < 30) {
        cerita("Matamu berat sekali... kamu sempat blank di soal nomor 3.");
        penalti += 0.10;
    }
    if (stres >= 70) {
        cerita("Tanganmu gemetar karena stres. Banyak salah ketik!");
        penalti += 0.10;
        tambahanStres += 5;
    }
    // Konsekuensi dari menyalin kode di Fase 3 (peluang 40% ketahuan)
    if (pernahContek) {
        if (rand() % 100 < 40) {
            dialog(DOSEN, "Kok sama persis sama sebelahnya? AI ya? hayoo. atau nyontek temen?.");
            dialog(DOSEN, "Karena nyontek, nilai nya saya kurangi tidak ada remedi remedi!.");
            penalti += 0.30;
            tambahanStres += 15;
            buzzer(2);
        } else {
            cerita("Kamu lolos dari kecurigaan, tapi soal logika terasa asing...");
        }
    }

    efek(-10, tambahanStres, -penalti);
    if (gameOver) return;

    cout << "\n" << CYAN << "  ";
    garis('=', 44);
    cout << "   HASIL SEMESTER 1" << endl;
    cout << "  ";
    garis('=', 44);
    cout << RESET;
    cout << "  IPK sementara : " << ipk << "  (" << predikatIPK(ipk) << ")" << endl;
    catatKeputusan();

    if (penalti >= 0.40) {
        buzzer(1);
        cerita("Nilai semester ini kurang memuaskan. Perbaiki di semester depan!");
    } else {
        cerita("Semester pertama berhasil dilalui. Kerja bagus!");
    }
    tekanEnter();
}

// semester1(): menjalankan seluruh fase Semester 1 berurutan.
// Setelah tiap fase dicek gameOver; jika true langsung keluar (return).
void semester1() {
    faseOrientasi();       if (gameOver) return;
    faseTim();             if (gameOver) return;
    fasePraktikum();       if (gameOver) return;
    faseProyek();          if (gameOver) return;
    faseInsidenLaptop();   if (gameOver) return;
    faseUAS();
}

// ============================================================================
//  SEMESTER 2
// ============================================================================

// miniGameLogikaS2(): mini-game kuis logika perulangan (for).
// x = 5, loop 3 kali masing-masing x += 2 -> x = 11 (jawaban benar: pilihan 3).
// Benar -> +20 koin (untuk belanja di kantin).
void miniGameLogikaS2() {
    judulAdegan("MINI-GAME", "KUIS LOGIKA");
    cerita("Kamu mengikuti kuis logika pemrograman. ");
    cerita("jawab pertanyaan dengan benar untu mendapatkan koin!");


    cout << "\n soal:";
    cout << "\n jika int x = 5;";
    cout << "\n for(int i = 0; i < 3; i++) {";
    cout << "\n x += 2;";
    cout << "\n }";
    cout << "\n berapakah nilai akhir x?\n";

    cout << "\n [1] 7";
    cout << "\n [2] 9";
    cout << "\n [3] 11";
    cout << "\n [4] 15";

    int jawaban;
    jawaban = bacaPilihan(1, 4);

    if (jawaban == 3) {
        cerita("jawaban benar! kamu memahami perulangan.");
        cerita("kamu mendapatkan 20 koin!");
        koin += 20;
    } else {
        cerita("jawaban salah!");
        cerita("kamu belum mendapatakan koin.");
    }

    tampilStatus();
    tekanEnter();
}

// resetJatahSemester(): mengembalikan jatah kopi, tidur siang, dan skor
// kesiapan ujian ke nilai awal setiap awal semester baru.
void resetJatahSemester() {
    sisaKopi      = 3;
    sisaIstirahat = 2;
    kesiapanUjian = 0;
}

// liburSemester(): libur antar-semester, energi +50 dan stres -20 (pulih sebagian).
void liburSemester() {
    judulAdegan("LIBUR SEMESTER", "Waktunya mengisi ulang tenaga!");
    cout << endl;
    loadingBar("Recharge energi", 20, 60);
    efek(50, -20, 0.0);
    tekanEnter();
}

// layarGameOver(): layar kekalahan. Menampilkan alasan, buzzer 4x, LED merah
// berkedip, dan ringkasan akhir (semester terakhir, IPK, stres).
void layarGameOver() {
    bersihLayar();
    cout << MERAH;
    garis('=', 50);
    cout << "                 G A M E   O V E R" << endl;
    garis('=', 50);
    cout << RESET;
    cout << "\n  " << alasanGameOver << endl;
    cout << endl;
    buzzer(4);
    tampilLED(true);   // LED merah berkedip
    cout << "\n  Perjalananmu berhenti di Semester " << semesterSekarang << "." << endl;
    cout << "  IPK akhir: " << ipk << "   Stres akhir: " << stres << "%" << endl;
    cout << "\n  Terima kasih sudah bermain, " << namaPemain << "!" << endl;
    cout << "  Jalankan ulang program untuk mencoba strategi lain." << endl;
}

// semester2(): alur Semester 2 -> pengantar cerita, mini-game kuis logika,
// lalu waktu luang (belanja koin di kantin), dan penutup semester.
void semester2() {
    judulAdegan("SEMESTER 2", "PERJALANAN BARU & UJI LOGIKA");
    tampilStatus();
    cout << endl;
    cerita("Selamat datang di Semester 2!");
    cerita("Tantangan akademik semakin berat, tapi ada peluang mencari koin.");
    cerita("Kamu harus mengatur waktu, energi, dan kemampuan agar tetap bertahan.");
    tekanEnter();

    // Memanggil mini-game kuis logika yang sudah dibuat Renanda
    miniGameLogikaS2();
    if (gameOver) return;

    // Memberi kesempatan belanja di Kantin Kampus memakai koin dari mini-game
    menuWaktuLuang("Kuis logika selesai! Waktunya mampir ke Kantin atau istirahat");
    if (gameOver) return;

    judulAdegan("SEMESTER 2", "SELESAI");
    tampilStatus();
    cout << endl;
    cerita("Kamu berhasil menyelesaikan Semester 2!");
    cerita("Bersiaplah menghadapi tantangan puncak: Sidang TA di Semester 3.");
    tekanEnter();
}

// ============================================================================
//  ALUR CERITA SEMESTER 3 : SIDANG TUGAS AKHIR (COMMIT 8 - HAYA)
// ============================================================================

// fasePersiapanSidang(): H-3 sidang. Pilihan persiapan menambah kesiapanUjian:
// gladi bersih (bonus jika skillDebug), rapikan laporan + backup, atau istirahat.
// Cerita juga menyesuaikan kondisi tim dari Semester 1.
void fasePersiapanSidang() {
    judulAdegan("SEMESTER 3 | FASE 1 dari 3", "H-3 Sidang Tugas Akhir (TA)");
    tampilStatus();
    cout << endl;
    cerita("Tak terasa kamu sudah sampai di penghujung kuliah D3 MI " + KAMPUS + ".");
    cerita("Tiga hari lagi jadwal Sidang TA untuk proyek '" + namaProyek + "'.");

    // Konsekuensi berantai dari kondisi tim di Semester 1
    if (timSolid) {
        cerita("Timmu solid: " + TEMAN_A + ", " + TEMAN_B + ", dan " + TEMAN_C + " aktif bagi tugas.");
    } else if (timPasif) {
        cerita("Anggota tim masih kurang responsif, kamu harus ekstra memastikan program aman.");
    } else if (kerjaSolo) {
        cerita("Karena terbiasa kerja mandiri, kamu menguasai seluruh baris kodemu sendiri.");
    }

    cout << "\n  Bagaimana persiapanmu menjelang hari sidang?" << endl;
    cout << "  [1] Gladi bersih presentasi & uji coba demo program" << endl;
    cout << "  [2] Rapikan laporan TA & backup file ke GitHub/Drive" << endl;
    cout << "  [3] Istirahat total agar tidak gugup saat hari-H" << endl;

    int pilihan = bacaPilihan(1, 3);
    cout << endl;
    switch (pilihan) {
        case 1:
            cerita("Kamu melatih alur penjelasan dan menguji semua input agar tidak crash.");
            if (skillDebug) {
                cerita("Pengalaman debugging di Semester 1 bikin kamu cepat menemukan celah bug!");
                efek(-15, 5, 0.0, 0, 4);
            } else {
                efek(-15, 6, 0.0, 0, 3);
            }
            break;
        case 2:
            cerita("Laporan rapi dan seluruh kode terbaru sudah aman ter-backup.");
            sudahBackup = true;
            efek(-10, 3, 0.0, 0, 2);
            break;
        case 3:
            cerita("Kamu memilih menenangkan pikiran. Badan segar, tapi latihan kurang.");
            efek(10, -8, 0.0, 0, 0);
            break;
    }
    if (gameOver) return;
    tekanEnter();
    menuWaktuLuang("Malam terakhir sebelum Sidang TA! Cek energi & stok itemmu.");
}

// faseRuangSidang(): presentasi & tanya jawab penguji. Strategi menjelaskan
// logika kode (bonus jika sudahBacaModul), demo langsung (bonus jika proyek
// kompleks), atau jawab singkat (paling buruk).
void faseRuangSidang() {
    judulAdegan("SEMESTER 3 | FASE 2 dari 3", "Ruang Sidang: Presentasi & Tanya Jawab");
    tampilStatus();
    cout << endl;
    cerita("Kamu berdiri di depan meja penguji dengan laptop siap demo.");
    dialog(DOSEN, "Udah siap ya? yuk boleh di demonstrasikan proyek '" + namaProyek + "' kalian.");
    dialog(DOSEN, "Jelasin juga, ini program nya layak disebut solusi manajemen & IT atau tidak.");

    cout << "\n  Bagaimana strategimu menghadapi sesi tanya jawab penguji?" << endl;
    cout << "  [1] Jelaskan alur logika kode, variabel, & percabangan secara runtut" << endl;
    cout << "  [2] Langsung demo fitur utama & simulasi indikator IoT secara live" << endl;
    cout << "  [3] Jawab singkat seadanya agar sidang cepat selesai" << endl;

    int pilihan = bacaPilihan(1, 3);
    cout << endl;
    switch (pilihan) {
        case 1:
            cerita("Kamu membedah fungsi dan alur logika program dengan percaya diri.");
            if (sudahBacaModul) {
                cerita("Dasar teori yang kuat membuat jawabanmu sangat terstruktur!");
                efek(-15, 8, 0.0, 0, 4);
            } else {
                efek(-15, 10, 0.0, 0, 3);
            }
            break;
        case 2:
            cerita("Kamu menjalankan simulasi program langsung di terminal tanpa hambatan.");
            if (bebanProyek >= 2) {
                cerita("Kompleksitas ide proyekmu mendapat apresiasi dari penguji!");
                efek(-12, 7, 0.0, 0, 3);
            } else {
                cerita("Demo berjalan lancar meski fiturnya tergolong sederhana.");
                efek(-10, 6, 0.0, 0, 2);
            }
            break;
        case 3:
            dialog(DOSEN, "Singkat banget penjelasannya, udah ngantuk ya?.");
            efek(-5, 14, 0.0, 0, 0);
            break;
    }
    if (gameOver) return;
    tekanEnter();
}

// faseYudisium(): penentuan hasil akhir. Skor kesiapan (kesiapanUjian) menentukan
// perubahan IPK (>=5 bagus, >=3 revisi minor, <3 banyak revisi), ditambah
// penalti energi/stres dan bonus tim solid. Lalu ditampilkan status kelulusan.
void faseYudisium() {
    judulAdegan("SEMESTER 3 | FASE 3 dari 3", "Keputusan Dewan Penguji & Yudisium");
    tampilStatus();
    cout << endl;
    cerita("Sesi tanya jawab selesai. Kamu menunggu hasil evaluasi di luar ruangan...");
    cout << endl;
    loadingBar("Menghitung nilai Sidang TA", 25, 85);

    double perubahanIpk = 0.0;
    int tambahanStres   = 0;

    cout << "\n  Skor kesiapan sidangmu: " << CYAN << kesiapanUjian << RESET
         << ABU << "  (5 ke atas = sangat siap)" << RESET << endl;

    if (kesiapanUjian >= 5) {
        dialog(DOSEN, "Oke keren-keren presentasi nya. udah siap nyari loker inimah.");
        perubahanIpk = 0.05;
        tambahanStres = -5;
    } else if (kesiapanUjian >= 3) {
        dialog(DOSEN, "Oke, cukup baik ya. Tapi ada sedikit catatan revisi minor.");
        perubahanIpk = -0.10;
        tambahanStres = 5;
    } else {
        dialog(DOSEN, "Masih kurang ini persiapannya. Banyak revisi!");
        perubahanIpk = -0.35;
        tambahanStres = 15;
        buzzer(1);
    }

    // Pengaruh kondisi fisik, mental, dan kerja tim
    if (energi < 25) {
        cerita("Kamu terlihat kelelahan saat menjawab pertanyaan tambahan penguji.");
        perubahanIpk -= 0.10;
    }
    if (stres >= 75) {
        cerita("Rasa panik sempat membuatmu salah menjelaskan bagian alur program.");
        perubahanIpk -= 0.10;
        tambahanStres += 5;
    }
    if (timSolid) {
        cerita("Kekompakan tim ikut membantu kelancaran demo proyek.");
        perubahanIpk += 0.05;
    }

    efek(-10, tambahanStres, perubahanIpk);
    if (gameOver) return;

    cout << "\n" << CYAN << "  ";
    garis('=', 44);
    cout << "   HASIL AKHIR SEMESTER 3 (YUDISIUM)" << endl;
    cout << "  ";
    garis('=', 44);
    cout << RESET;
    cout << "  Status        : " << HIJAU << "LULUS SIDANG TA" << RESET << endl;
    cout << "  IPK Akhir     : " << ipk << "  (" << predikatIPK(ipk) << ")" << endl;
    tekanEnter();
}

// semester3(): menjalankan 3 fase Semester 3 berurutan (cek gameOver tiap fase).
void semester3() {
    fasePersiapanSidang(); if (gameOver) return;
    faseRuangSidang();     if (gameOver) return;
    faseYudisium();
}

// layarMenang(): layar akhir jika pemain berhasil melewati semua semester.
// (Teks masih versi demo; ASCII Art ending lengkap direncanakan di Bagian 3.)
void layarMenang() {
    bersihLayar();
    cout << HIJAU;
    garis('=', 50);
    cout << "   DEMO BAGIAN 1 SELESAI" << endl;
    garis('=', 50);
    cout << RESET;
    cout << "\n  Kamu berhasil melewati Semester 1, " << namaPemain << "!" << endl;
    cout << "  Layar kelulusan & ASCII Art ending ada di Bagian 3." << endl;
    cout << "\n  IPK saat ini: " << ipk << "  (" << predikatIPK(ipk) << ")" << endl;
}
// --------------------------------------------------------------------------

// ============================================================================
//  FUNGSI UTAMA (titik awal program)
// ============================================================================
// main(): urutan jalannya game:
//  1. Inisialisasi: bibit acak, ANSI Windows, warna, format angka desimal.
//  2. Layar pembuka -> menu utama -> input nama -> prolog.
//  3. Game loop: while (semester <= 3 dan belum game over) jalankan
//     semester yang sesuai (switch), lalu libur & naik semester.
//  4. Akhir: tampilkan layar Game Over atau layar Menang.
int main() {
    srand((unsigned)time(0));          // bibit angka acak (supaya tiap main beda)
    aktifkanANSIWindows();
    aturWarna(true);
    cout << fixed << setprecision(2);  // angka desimal selalu 2 digit (IPK 3.50)

    layarPembuka();
    menuUtama();
    inputNama();
    prolog();

    // Siklus semester: berulang selama belum tamat dan belum Game Over.
    while (semesterSekarang <= 3 && !gameOver) {
        resetJatahSemester();

        switch (semesterSekarang) {
            case 1: semester1(); break;
            case 2: semester2(); break;
            case 3: semester3(); break;
        }

        if (!gameOver) {
            if (semesterSekarang < 3) liburSemester();
            semesterSekarang++;
        }
    }

    if (gameOver) layarGameOver();
    else          layarMenang();

    return 0;
}

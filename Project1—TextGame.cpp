#include <iostream>
#include <string>
#include <vector>
#include <limits>

/*  Andi, 1 (CLEAR)
    Andi, 2 (CLEAR)
    Andi, else (CLEAR)
    Mira, 1 (CLEAR)
    Mira, 2 (CLEAR)
    Mira, else (CLEAR)
*/

struct Karakter {
    std::string nama;
    std::string sapaanKabar;
    std::vector<std::string> dialogBalasan;
};

static void tampilkanIntro() {
    std::cout << "==== Selamat datang di sekolah baru! ====\n";
    std::cout << "Kamu duduk di bangkumu, ada dua siswa didekatmu.\n\n";
    std::cout << "Ketik '1' untuk respon siswa kanan (Andi)\n";
    std::cout << "Ketik '2' untuk respon siswa kiri (Mira)\n\n";
}

static void karakterMenjawab(const std::string& namaKarakter) {
    std::cout << namaKarakter << ": 'Halo, aku " << namaKarakter << ". Nama kamu siapa?'\n\n";
}

static std::string pemainBerkenalan() {
    std::string nama;
    std::cout << "Kamu: Hai juga! Nama aku ";
    std::cin >> nama;
    std::cout << "\n";
    return nama;
}

static int pemainMerespon() {
    int balasan;
    std::cout << "1. Baik-baik aja, kok\n";
    std::cout << "2. Lagi nggak bagus, nih\n";
    std::cout << "Kamu: (1/2) ";
    std::cin >> balasan;
    std::cout << "\n";

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }

    return balasan;
}

static int ambilBalasanValid() {
    while (true) {
        int balasan = pemainMerespon();
        if (balasan == 1 || balasan == 2) return balasan;
        std::cout << "Input tidak valid! Coba lagi.\n\n";
    }
}

static void mulaiObrolan(const Karakter& karakter) {

    karakterMenjawab(karakter.nama);

    std::string namaPemain = pemainBerkenalan();
    std::cout << karakter.nama << ": '" << karakter.sapaanKabar
              << namaPemain << "! Gimana kabarnya?'\n\n";

    int balasan = ambilBalasanValid();

    std::cout << karakter.nama << ": '"
        << karakter.dialogBalasan[balasan - 1] << "'\n";
}

int main() {

    Karakter andi = {
        "Andi",
        "Salam kenal, bro ",
        {"Mantap, gue cabut dulu ya!", "Wah, kenapa tuh bro?"}
    };
    Karakter mira = {
        "Mira",
        "Oh, ",
        {"Bagus deh kalau gitu!", "Ada apa emangnya?"}
    };

    tampilkanIntro();

    while (true) {
        char respon;
        std::cin >> respon;
        std::cout << "\n";

        if (respon == '1') {
            mulaiObrolan(andi);
            break;
        }
        else if (respon == '2') {
            mulaiObrolan(mira);
            break;
        }
        else {
            std::cout << "\nInput salah! Ketik '1' atau '2'.\n\n";
            continue;
        }
    }

    return 0;
}
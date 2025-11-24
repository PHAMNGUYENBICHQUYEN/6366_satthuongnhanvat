#include <bits/stdc++.h>
using namespace std;

class VuKhi {
protected:
    string ten;
    double satThuongCoBan;
    double tocDoRaDon;

public:
    VuKhi(const string& t = "", double st = 0.0, double td = 0.0)
        : ten(t), satThuongCoBan(st), tocDoRaDon(td) {}
    VuKhi(const VuKhi& other)
        : ten(other.ten),
          satThuongCoBan(other.satThuongCoBan),
          tocDoRaDon(other.tocDoRaDon) {}

    double getSatThuongCoBan() const { return satThuongCoBan; }
    double getTocDoRaDon() const { return tocDoRaDon; }
    void setTen(const string& t) { ten = t; }
    void setSatThuongCoBan(double st) { satThuongCoBan = st; }
    void setTocDoRaDon(double td) { tocDoRaDon = td; }

    virtual ~VuKhi() {}

    string getTen() const { return ten; }
    virtual void TanCong() const = 0;
    virtual double SatThuong(int dt) = 0;

    virtual void printStatus() const {}

    friend ostream& operator<<(ostream& os, const VuKhi& v) {
        os << "[VuKhi: " << v.ten
           << ", stCoBan=" << v.satThuongCoBan
           << ", tocDoRaDon=" << v.tocDoRaDon << "]";
        return os;
    }

    friend istream& operator>>(istream& is, VuKhi& v) {
        is >> v.ten >> v.satThuongCoBan >> v.tocDoRaDon;
        return is;
    }
};

class Sung : public VuKhi {
private:
    int soDanTrongOng;
    int danHienTai;
    double tocDoThayBang;
    double demThay;
    bool dangThayBang;
    double damageMoiVien;

public:
    Sung(const string& t, double st, double td,
         int dan, double thay, double dmg)
        : VuKhi(t, st, td),
          soDanTrongOng(dan),
          danHienTai(dan),
          tocDoThayBang(thay),
          demThay(0),
          dangThayBang(false),
          damageMoiVien(dmg)
    {}

    Sung(const Sung& other)
        : VuKhi(other),
          soDanTrongOng(other.soDanTrongOng),
          danHienTai(other.danHienTai),
          tocDoThayBang(other.tocDoThayBang),
          demThay(other.demThay),
          dangThayBang(other.dangThayBang),
          damageMoiVien(other.damageMoiVien) {}

    void TanCong() const override {
        if (dangThayBang)
            cout << "   " << ten << " dang thay bang...\n";
        else
            cout << "   " << ten << " ban! (Con " << danHienTai << " vien)\n";
    }

    double SatThuong(int dt) override {
        if (dt <= 0) return 0.0;

        if (dangThayBang) {
            demThay += dt;
            if (demThay >= tocDoThayBang) {
                danHienTai = soDanTrongOng;
                dangThayBang = false;
                demThay = 0;
                cout << "   " << ten << " thay bang xong, day dan!\n";
            }
            return 0.0;
        }

        if (danHienTai > 0) {
            danHienTai--;
            cout << "   Vien dan bay ra! Gay " << damageMoiVien << " sat thuong.\n";
            return damageMoiVien;
        }

        cout << "   " << ten << " HET DAN, bat dau thay bang...\n";
        dangThayBang = true;
        demThay = 0;
        return 0.0;
    }

    void printStatus() const override {
        cout << "   -> " << ten << " | Dan trong bang: " << danHienTai << "/" << soDanTrongOng << "\n";
    }

    int getSoDanTrongOng() const { return soDanTrongOng; }
    void setSoDanTrongOng(int v) { soDanTrongOng = v; }

    int getDanHienTai() const { return danHienTai; }
    void setDanHienTai(int v) { danHienTai = v; }

    double getTocDoThayBang() const { return tocDoThayBang; }
    void setTocDoThayBang(double v) { tocDoThayBang = v; }

    double getDamageMoiVien() const { return damageMoiVien; }
    void setDamageMoiVien(double v) { damageMoiVien = v; }

    friend ostream& operator<<(ostream& os, const Sung& s) {
        os << "[Sung: " << s.ten
           << ", dan=" << s.danHienTai << "/" << s.soDanTrongOng
           << ", dmg=" << s.damageMoiVien
           << ", thayBang=" << s.tocDoThayBang << "]";
        return os;
    }

    friend istream& operator>>(istream& is, Sung& s) {
        is >> s.ten >> s.satThuongCoBan >> s.tocDoRaDon
           >> s.soDanTrongOng >> s.danHienTai
           >> s.tocDoThayBang >> s.damageMoiVien;
        return is;
    }
};

class Kiem : public VuKhi {
private:
    double doBen;
    double giamBen;
    double congDonHP;

public:
    Kiem(const string& t, double st, double td,
         double giam, double bonus)
        : VuKhi(t, st, td),
          doBen(100.0),
          giamBen(giam),
          congDonHP(bonus)
    {}

    Kiem(const Kiem& other)
        : VuKhi(other),
          doBen(other.doBen),
          giamBen(other.giamBen),
          congDonHP(other.congDonHP) {}

    void TanCong() const override {
        cout << "   " << ten << " chem! (Do ben " << doBen << "%)\n";
    }

    double SatThuong(int dt) override {
        if (dt <= 0 || doBen <= 0) {
            if (doBen <= 0)
                cout << "   " << ten << " DA GAY, KHONG THE TAN CONG!\n";
            return 0.0;
        }

        int soNhat = (int)tocDoRaDon;
        if (soNhat <= 0) soNhat = 1;

        double total = 0.0;

        for (int i = 0; i < soNhat; i++) {
            if (doBen <= 0) {
                cout << "   " << ten << " gay giua tran, khong chem tiep duoc!\n";
                break;
            }

            double dmg = satThuongCoBan * (doBen / 100.0) + congDonHP;
            cout << "   Nhac chem thu " << (i+1)
                 << " gay " << dmg << " sat thuong (do ben: " << doBen << "%).\n";
            total += dmg;

            doBen -= giamBen;
            if (doBen < 0) doBen = 0;
        }

        return total;
    }

    void printStatus() const override {
        cout << "   -> " << ten << " | Do ben: " << doBen << "%";
        if (doBen <= 0) cout << " (KIEM DA GAY!)";
        cout << "\n";
    }

    double getDoBen() const { return doBen; }
    void setDoBen(double v) { doBen = v; }

    double getGiamBen() const { return giamBen; }
    void setGiamBen(double v) { giamBen = v; }

    double getCongDonHP() const { return congDonHP; }
    void setCongDonHP(double v) { congDonHP = v; }

    friend ostream& operator<<(ostream& os, const Kiem& k) {
        os << "[Kiem: " << k.ten
           << ", doBen=" << k.doBen
           << "%, giam=" << k.giamBen
           << ", bonus=" << k.congDonHP << "]";
        return os;
    }

    friend istream& operator>>(istream& is, Kiem& k) {
        is >> k.ten >> k.satThuongCoBan >> k.tocDoRaDon
           >> k.giamBen >> k.congDonHP;
        k.doBen = 100.0;
        return is;
    }
};

class PhepThuat : public VuKhi {
private:
    double mana;
    double successRate;
    double manaCost;

    bool dangHoi;
    double demHoi;

public:
    PhepThuat(const string& t, double st, double td,
              double rate, double cost)
        : VuKhi(t, st, td),
          mana(100.0),
          successRate(rate),
          manaCost(cost),
          dangHoi(false),
          demHoi(0.0)
    {}

    PhepThuat(const PhepThuat& other)
        : VuKhi(other),
          mana(other.mana),
          successRate(other.successRate),
          manaCost(other.manaCost),
          dangHoi(other.dangHoi),
          demHoi(other.demHoi) {}

    void TanCong() const override {
        if (dangHoi)
            cout << "   " << ten << " dang hoi mana...\n";
        else
            cout << "   " << ten << " tung phep! (Mana: " << mana << ")\n";
    }

    double SatThuong(int dt) override {
        if (dt <= 0) return 0.0;

        if (dangHoi) {
            demHoi += dt;

            if (mana <= 0) {
                if (demHoi >= 4.0) {
                    mana = 100.0;
                    dangHoi = false;
                    demHoi = 0.0;
                    cout << "   " << ten << " da hoi day mana!\n";
                }
            } else {
                if (demHoi >= 2.0) {
                    mana += 10.0;
                    if (mana > 100.0) mana = 100.0;
                    demHoi = 0.0;
                    cout << "   " << ten << " hoi them 10 mana (hien tai: " << mana << ").\n";
                    if (mana >= manaCost) {
                        dangHoi = false;
                        cout << "   " << ten << " da du mana de cast lai.\n";
                    }
                }
            }
            return 0.0;
        }

        if (mana < manaCost) {
            cout << "   " << ten << " KHONG DU MANA, bat dau hoi...\n";
            dangHoi = true;
            demHoi = 0.0;
            return 0.0;
        }

        mana -= manaCost;

        if (mana < 50) {
            demHoi += dt;
            if (demHoi >= 2.0) {
                mana += 10.0;
                if (mana > 100.0) mana = 100.0;
                demHoi = 0.0;
                cout << "   (Hoi them 10 mana, hien tai: " << mana << ")\n";
            }
        } else {
            demHoi = 0.0;
        }

        int roll = rand() % 100;
        bool thanhCong = (roll < (int)successRate);

        if (!thanhCong) {
            cout << "   " << ten << " THAT BAI! (roll = " << roll
                 << ", ty le thanh cong: " << successRate << "%)\n";
            return 0.0;
        }

        cout << "   " << ten << " TRUNG MUC TIEU! Gay "
             << satThuongCoBan << " sat thuong. (roll = "
             << roll << ", ty le thanh cong: " << successRate << "%)\n";

        return satThuongCoBan;
    }

    void printStatus() const override {
        cout << "   -> " << ten << " | Mana: " << mana;
        if (dangHoi) cout << " (dang hoi...)";
        cout << "\n";
    }

    double getMana() const { return mana; }
    void setMana(double v) { mana = v; }

    double getSuccessRate() const { return successRate; }
    void setSuccessRate(double v) { successRate = v; }

    double getManaCost() const { return manaCost; }
    void setManaCost(double v) { manaCost = v; }

    bool getDangHoi() const { return dangHoi; }
    void setDangHoi(bool v) { dangHoi = v; }

    friend ostream& operator<<(ostream& os, const PhepThuat& p) {
        os << "[Phep: " << p.ten
           << ", mana=" << p.mana
           << ", rate=" << p.successRate
           << "%, cost=" << p.manaCost
           << "]";
        return os;
    }

    friend istream& operator>>(istream& is, PhepThuat& p) {
        is >> p.ten >> p.satThuongCoBan >> p.tocDoRaDon
           >> p.successRate;
        return is;
    }
};

class NhanVat {
private:
    string ten;
    double mau;
    double phongThu;
    VuKhi* vk;
public:
    NhanVat(const string& t="Unknown", double hp=100.0, double def=5.0)
        : ten(t), mau(hp), phongThu(def), vk(nullptr) {}

    NhanVat(const NhanVat& other)
        : ten(other.ten),
          mau(other.mau),
          phongThu(other.phongThu),
          vk(other.vk) {}

    bool conSong() const { return mau > 0; }

    void biTanCong(double st) {
        double dame = st - phongThu;
        if (dame < 0) dame = 0;
        mau -= dame;
        if (mau < 0) mau = 0;
    }

    string getTen() const { return ten; }
    void setTen(const string& t) { ten = t; }

    double getHP() const { return mau; }
    void setHP(double v) { mau = v; }

    double getPhongThu() const { return phongThu; }
    void setPhongThu(double v) { phongThu = v; }

    void setVuKhi(VuKhi* p) { vk = p; }
    VuKhi* getVuKhi() const { return vk; }
    void clearVuKhi() { if (vk) { delete vk; vk = nullptr; } }

    friend ostream& operator<<(ostream& os, const NhanVat& n) {
        os << "[NhanVat: " << n.getTen()
           << ", HP=" << n.getHP()
           << ", DEF=" << n.getPhongThu()
           << ", VK=" << (n.vk ? n.vk->getTen() : string("NONE"))
           << "]";
        return os;
    }

    friend istream& operator>>(istream& is, NhanVat& n) {
        is >> n.ten >> n.mau >> n.phongThu;
        return is;
    }
};

VuKhi* docSung(const string& file) {
    ifstream fin(file);
    if (!fin.is_open()) {
        cout << "Khong mo duoc file " << file << "\n";
        return nullptr;
    }
    string name;
    double st, td;
    int dan;
    double dmg;

    fin >> name >> st >> td >> dan >> dmg;
    return new Sung(name, st, td, dan, 2.0, dmg);
}

VuKhi* docKiem(const string& file) {
    ifstream fin(file);
    if (!fin.is_open()) {
        cout << "Khong mo duoc file " << file << "\n";
        return nullptr;
    }
    string name;
    double st, td, giam, bonus;

    fin >> name >> st >> td >> giam >> bonus;
    return new Kiem(name, st, td, giam, bonus);
}

VuKhi* docPhep(const string& file) {
    ifstream fin(file);
    if (!fin.is_open()) {
        cout << "Khong mo duoc file " << file << "\n";
        return nullptr;
    }
    string name;
    double st, td, rate, cost;

    fin >> name >> st >> td >> rate >> cost;
    return new PhepThuat(name, st, td, rate, cost);
}

void tranDau(NhanVat& A, NhanVat& B, int tMax) {
    cout << "\n========= TRAN DAU BAT DAU =========\n";
    cout << "Thoi gian toi da: " << tMax << " giay.\n";
    cout << A.getTen() << " vs " << B.getTen() << "\n";

    int giayKetThuc = 0;

    for (int giay = 1; giay <= tMax; ++giay) {
        if (!A.conSong() || !B.conSong()) break;

        cout << "\n--- GIAY " << giay << " ---\n";

        double satA = 0.0, satB = 0.0;

        if (A.getVuKhi()) {
            cout << A.getTen() << " tan cong:\n";
            A.getVuKhi()->TanCong();
            satA = A.getVuKhi()->SatThuong(1);
            A.getVuKhi()->printStatus();
        }

        if (B.getVuKhi()) {
            cout << B.getTen() << " tan cong:\n";
            B.getVuKhi()->TanCong();
            satB = B.getVuKhi()->SatThuong(1);
            B.getVuKhi()->printStatus();
        }

        B.biTanCong(satA);
        A.biTanCong(satB);

        cout << "\n>>> SAU GIAY " << giay << ":\n";
        cout << "   " << A.getTen() << ": " << A.getHP() << " HP\n";
        cout << "   " << B.getTen() << ": " << B.getHP() << " HP\n";

        giayKetThuc = giay;

        if (!A.conSong() || !B.conSong()) {
            cout << "\nTran dau ket thuc som o giay thu " << giayKetThuc
                 << " da co nhan vat guc nga!\n";
            break;
        }
    }

    cout << "\n===== KET QUA TRAN DAU =====\n";
    if (A.conSong() && !B.conSong())
        cout << A.getTen() << " THANG!\n";
    else if (!A.conSong() && B.conSong())
        cout << B.getTen()  << " THANG!\n";
    else if (!A.conSong() && !B.conSong())
        cout << "Ca hai cung guc nga, HOA!\n";
    else
        cout << "Het " << tMax << " giay ma ca hai van dung vung, HOA!\n";
}

vector<NhanVat> dsNhanVat;

void xemDanhSachVuKhi()
{
    cout << "\n====== DANH SACH 15 VU KHI (MO TA) ======\n";
    cout << "=== SUNG ===\n";
    cout << "1. AKM\n"
         << "   - So dan trong ong: 6\n"
         << "   - Sat thuong moi vien: 20\n";
    cout << "2. GROZA\n"
         << "   - So dan trong ong: 4\n"
         << "   - Sat thuong moi vien: 30\n";
    cout << "3. M416\n"
         << "   - So dan trong ong: 9\n"
         << "   - Sat thuong moi vien: 15\n";
    cout << "4. AUG A3\n"
         << "   - So dan trong ong: 5\n"
         << "   - Sat thuong moi vien: 25\n";
    cout << "5. SCAR-L\n"
         << "   - So dan trong ong: 7\n"
         << "   - Sat thuong moi vien: 18\n";

    cout << "\n=== KIEM ===\n";
    cout << "6. ANH SANG DIEM SUONG MU\n"
         << "   - STCB: 20, giam 3%/nhat, +5 HP/nhat\n";
    cout << "7. BAN NHAM KET LUC\n"
         << "   - STCB: 50, giam 8%/nhat\n";
    cout << "8. CHIA KHOA KHAJ-NISUT\n"
         << "   - STCB: 15, giam 3%/nhat, +10 HP/nhat\n";
    cout << "9. HARAN GEPPAKU FUTSU\n"
         << "   - STCB: 25, giam 4%/nhat, +6 HP/nhat\n";
    cout << "10. CHUOC PHONG\n"
         << "   - STCB: 35, giam 7%/nhat, +4 HP/nhat\n";

    cout << "\n=== PHEP ===\n";
    cout << "11. VIEM LONG TRAM\n"
         << "   - Dame:30, Ty le:75%, Mana:20\n";
    cout << "12. HAN SUONG LIET KICH\n"
         << "   - Dame:50, Ty le:45%, Mana:30\n";
    cout << "13. THUY TAM LIEN TRAN\n"
         << "   - Dame:20, Ty le:85%, Mana:10\n";
    cout << "14. LOI TRAO DOAN QUANG\n"
         << "   - Dame:25, Ty le:70%, Mana:18\n";
    cout << "15. PHONG ANH LOAN VU\n"
         << "   - Dame:40, Ty le:60%, Mana:25\n";
}

void hienThiNhanVat() {
    if (dsNhanVat.empty()) {
        cout << "Chua co nhan vat nao.\n";
        return;
    }
    cout << "\n====== DANH SACH NHAN VAT ======\n";
    for (size_t i = 0; i < dsNhanVat.size(); ++i) {
        cout << i + 1 << ". " << dsNhanVat[i] << "\n";
    }
}

void themNhanVat() {
    string ten;
    cout << "\nNhap ten nhan vat moi: ";
    cin >> ten;

    NhanVat nv(ten, 100.0, 5.0);

    while (true) {
        cout << "\nChon LOAI vu khi cho " << nv.getTen() << ":\n";
        cout << "1. Sung  - Gay dame theo vien, co so dan va thay bang.\n";
        cout << "2. Kiem  - Gay dame theo nhat chem, co do ben.\n";
        cout << "3. Phep  - Dung mana, co ti le thanh cong, mana tieu thu.\n";
        cout << "Nhap: ";
        int w1;
        cin >> w1;
        if (w1 == 1) {
            while (true) {
                cout << "\nChon SUNG cho " << nv.getTen() << ":\n";
                cout << "1. AKM\n"
                     << "   - So dan trong ong: 6\n"
                     << "   - Sat thuong moi vien: 20\n";
                cout << "2. GROZA\n"
                     << "   - So dan trong ong: 4\n"
                     << "   - Sat thuong moi vien: 30\n";
                cout << "3. M416\n"
                     << "   - So dan trong ong: 9\n"
                     << "   - Sat thuong moi vien: 15\n";
                cout << "4. AUG A3\n"
                     << "   - So dan trong ong: 5\n"
                     << "   - Sat thuong moi vien: 25\n";
                cout << "5. SCAR-L\n"
                     << "   - So dan trong ong: 7\n"
                     << "   - Sat thuong moi vien: 18\n";
                cout << "0. Chon lai LOAI VU KHI\n";
                cout << "Nhap: ";
                int op;
                cin >> op;

                if (op == 1)      nv.setVuKhi(docSung("Gun1.txt"));
                else if (op == 2) nv.setVuKhi(docSung("Gun2.txt"));
                else if (op == 3) nv.setVuKhi(docSung("Gun3.txt"));
                else if (op == 4) nv.setVuKhi(docSung("Gun4.txt"));
                else if (op == 5) nv.setVuKhi(docSung("Gun5.txt"));
                else if (op == 0) { nv.clearVuKhi(); break; }
                else {
                    cout << "Lua chon khong hop le, vui long thu lai!\n";
                    continue;
                }

                if (!nv.getVuKhi()) {
                    cout << "Khong doc duoc file vu khi. Vui long thu lai.\n";
                    continue;
                }
                break;
            }
            if (nv.getVuKhi() != nullptr) break;
            else continue;
        }

        else if (w1 == 2) {
            while (true) {
                cout << "\nChon KIEM cho " << nv.getTen() << ":\n";
                cout << "1. ANH SANG DEM SUONG MU\n"
                     << "   - STCB: 20, giam 3%/nhat, +5 HP/nhat\n";
                cout << "2. BAN NHAM KET LUC\n"
                     << "   - STCB: 50, giam 8%/nhat\n";
                cout << "3. CHIA KHOA KHAJ-NISUT\n"
                     << "   - STCB: 15, giam 3%/nhat, +10 HP/nhat\n";
                cout << "4. HARAN GEPPAKU FUTSU\n"
                     << "   - STCB: 25, giam 4%/nhat, +6 HP/nhat\n";
                cout << "5. CHUOC PHONG\n"
                     << "   - STCB: 35, giam 7%/nhat, +4 HP/nhat\n";
                cout << "0. Chon lai LOAI VU KHI\n";
                cout << "Nhap: ";
                int op;
                cin >> op;

                if      (op == 1) nv.setVuKhi(docKiem("Sword1.txt"));
                else if (op == 2) nv.setVuKhi(docKiem("Sword2.txt"));
                else if (op == 3) nv.setVuKhi(docKiem("Sword3.txt"));
                else if (op == 4) nv.setVuKhi(docKiem("Sword4.txt"));
                else if (op == 5) nv.setVuKhi(docKiem("Sword5.txt"));
                else if (op == 0) { nv.clearVuKhi(); break; }
                else {
                    cout << "Lua chon khong hop le, vui long thu lai!\n";
                    continue;
                }

                if (!nv.getVuKhi()) {
                    cout << "Khong doc duoc file vu khi. Vui long thu lai.\n";
                    continue;
                }
                break;
            }
            if (nv.getVuKhi() != nullptr) break;
            else continue;
        }
        else if (w1 == 3) {
            while (true) {
                cout << "\nChon PHEP cho " << nv.getTen() << ":\n";
                cout << "1. VIEM LONG TRAM\n"
                     << "   - Dame:30, Ty le:75%, Mana:20\n";
                cout << "2. HAN SUONG LIET KICH\n"
                     << "   - Dame:50, Ty le:45%, Mana:30\n";
                cout << "3. THUY TAM LIEN TRAN\n"
                     << "   - Dame:20, Ty le:85%, Mana:10\n";
                cout << "4. LOI TRAO DOAN QUANG\n"
                     << "   - Dame:25, Ty le:70%, Mana:18\n";
                cout << "5. PHONG ANH LOAN VU\n"
                     << "   - Dame:40, Ty le:60%, Mana:25\n";
                cout << "0. Chon lai LOAI VU KHI\n";
                cout << "Nhap: ";
                int op;
                cin >> op;

                if      (op == 1) nv.setVuKhi(docPhep("Spell1.txt"));
                else if (op == 2) nv.setVuKhi(docPhep("Spell2.txt"));
                else if (op == 3) nv.setVuKhi(docPhep("Spell3.txt"));
                else if (op == 4) nv.setVuKhi(docPhep("Spell4.txt"));
                else if (op == 5) nv.setVuKhi(docPhep("Spell5.txt"));
                else if (op == 0) { nv.clearVuKhi() ; break; }
                else {
                    cout << "Lua chon khong hop le, vui long thu lai!\n";
                    continue;
                }

                if (!nv.getVuKhi()) {
                    cout << "Khong doc duoc file vu khi. Vui long thu lai.\n";
                    continue;
                }
                break;
            }
            if (nv.getVuKhi() != nullptr) break;
            else continue;
        }
        else {
            cout << "Lua chon khong hop le, vui long chon 1, 2 hoac 3!\n";
        }
    }

    dsNhanVat.push_back(nv);
    cout << "Da them nhan vat vao danh sach.\n";
}

void xoaNhanVat()
{
    if (dsNhanVat.empty()) {
        cout << "Chua co nhan vat nao.\n";
        return;
    }
    hienThiNhanVat();
    cout << "Nhap so thu tu nhan vat muon xoa (0 huy): ";
    int idx;
    cin >> idx;
    if (idx <= 0 || idx > (int)dsNhanVat.size()) {
        cout << "Huy thao tac.\n";
        return;
    }
    if (dsNhanVat[idx-1].getVuKhi()) {
        dsNhanVat[idx-1].clearVuKhi();
    }
    dsNhanVat.erase(dsNhanVat.begin() + (idx - 1));
    cout << "Da xoa nhan vat.\n";
}

void menuNhanVat()
{
    int ch;
    do {
        cout << "\n===== MENU QUAN LY NHAN VAT =====\n";
        cout << "1. Xem danh sach nhan vat\n";
        cout << "2. Them nhan vat\n";
        cout << "3. Xoa nhan vat\n";
        cout << "0. Tro ve\n";
        cout << "Chon: ";
        cin >> ch;
        switch (ch) {
        case 1:
            hienThiNhanVat();
            break;
        case 2:
            themNhanVat();
            break;
        case 3:
            xoaNhanVat();
            break;
        case 0:
            cout << "Thoat menu nhan vat.\n";
            break;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    } while (ch != 0);
}

void tranDauDoiKhangDanhSach()
{
    if (dsNhanVat.size() < 2) {
        cout << "Can it nhat 2 nhan vat trong danh sach.\n";
        return;
    }
    hienThiNhanVat();
    cout << "Chon nhan vat 1: ";
    int i1; cin >> i1;
    cout << "Chon nhan vat 2: ";
    int i2; cin >> i2;
    if (i1 <= 0 || i1 > (int)dsNhanVat.size() ||
        i2 <= 0 || i2 > (int)dsNhanVat.size() || i1 == i2) {
        cout << "Lua chon khong hop le.\n";
        return;
    }
    if (!dsNhanVat[i1-1].getVuKhi() || !dsNhanVat[i2-1].getVuKhi()) {
        cout << "Ca hai nhan vat phai co vu khi.\n";
        return;
    }
    int tMax;
    cout << "Nhap thoi gian toi da tran dau (giay): ";
    cin >> tMax;
    if (tMax <= 0) {
        cout << "Thoi gian phai > 0.\n";
        return;
    }

    tranDau(dsNhanVat[i1-1], dsNhanVat[i2-1], tMax);

    int a = min(i1, i2) - 1;
    int b = max(i1, i2) - 1;

    if (dsNhanVat[b].getVuKhi()) {
        dsNhanVat[b].clearVuKhi();
    }
    dsNhanVat.erase(dsNhanVat.begin() + b);

    if (dsNhanVat[a].getVuKhi()) {
        dsNhanVat[a].clearVuKhi();
    }
    dsNhanVat.erase(dsNhanVat.begin() + a);

    cout << "\nDa xoa 2 nhan vat khoi danh sach sau tran dau.\n";
}

void tranDauVoiMayDanhSach() {
    if (dsNhanVat.empty()) {
        cout << "Chua co nhan vat nao.\n";
        return;
    }
    hienThiNhanVat();
    cout << "Chon nhan vat cua ban: ";
    int idx;
    cin >> idx;
    if (idx <= 0 || idx > (int)dsNhanVat.size()) {
        cout << "Lua chon khong hop le.\n";
        return;
    }
    if (!dsNhanVat[idx-1].getVuKhi()) {
        cout << "Nhan vat chua co vu khi.\n";
        return;
    }

    NhanVat may("MAY", 100.0, 5.0);
    int wType = rand() % 3 + 1;
    int wVar  = rand() % 5 + 1;

    cout << "\n[MAY] dang random vu khi...\n";

    string fileName;

    if (wType == 1) {
        fileName = "Gun" + to_string(wVar) + ".txt";
        may.setVuKhi(docSung(fileName));
    } else if (wType == 2) {
        fileName = "Sword" + to_string(wVar) + ".txt";
        may.setVuKhi(docKiem(fileName));
    } else {
        fileName = "Spell" + to_string(wVar) + ".txt";
        may.setVuKhi(docPhep(fileName));
    }

    if (!may.getVuKhi()) {
        cout << "[MAY] khong doc duoc vu khi tu file: " << fileName << "\n";
        cout << "Tran dau voi MAY khong the bat dau.\n";
        return;
    }

    cout << "[MAY] da chon xong vu khi tu file: " << fileName << "\n";

    int tMax;
    cout << "Nhap thoi gian toi da tran dau (giay): ";
    cin >> tMax;
    if (tMax <= 0) {
        cout << "Thoi gian phai > 0.\n";
        may.clearVuKhi();
        return;
    }

    tranDau(dsNhanVat[idx-1], may, tMax);

    may.clearVuKhi();

    if (dsNhanVat[idx-1].getVuKhi()) {
        dsNhanVat[idx-1].clearVuKhi();
    }
    dsNhanVat.erase(dsNhanVat.begin() + (idx - 1));

    cout << "\nDa xoa nhan vat vua dau voi MAY khoi danh sach.\n";
}

int main() {
    srand(time(NULL));

    int ch;
    do {
        cout << "\n========== MENU CHINH ==========\n";
        cout << "1. Xem danh sach 15 vu khi\n";
        cout << "2. Quan ly nhan vat\n";
        cout << "3. Tran dau doi khang 1 vs 1\n";
        cout << "4. Tran dau voi MAY\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> ch;

        switch (ch) {
        case 1:
            xemDanhSachVuKhi();
            break;
        case 2:
            menuNhanVat();
            break;
        case 3:
            tranDauDoiKhangDanhSach();
            break;
        case 4:
            tranDauVoiMayDanhSach();
            break;
        case 0:
            cout << "Thoat game...\n";
            break;
        default:
            cout << "Lua chon khong hop le, vui long nhap lai!\n";
            break;
        }
    } while (ch != 0);

    for (size_t i = 0; i < dsNhanVat.size(); ++i) {
    if (dsNhanVat[i].getVuKhi()) {
        dsNhanVat[i].clearVuKhi();
    }
}


    return 0;
}

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <cctype>
using namespace std;

int doc_so(const string& tb, int min_v, int max_v) {
    int x;
    while (true) {
        cout << tb;
        if (cin >> x && x >= min_v && x <= max_v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cout << "Du lieu khong hop le! Nhap lai (" << min_v << " - " << max_v << ").\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

char doc_kich_thuoc() {
    char c;
    while (true) {
        cout << "Kich thuoc (S/M/L): ";
        if (cin >> c) {
            c = toupper(c);
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (c == 'S' || c == 'M' || c == 'L') return c;
        } else if (cin.eof()) exit(0);
        cout << "Chi nhan S, M hoac L!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string doc_loai_xe(const string& tb) {
    string s;
    while (true) {
        cout << tb;
        if (cin >> s) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (s == "Car" || s == "Motorcycle" || s == "Bicycle") return s;
        } else if (cin.eof()) exit(0);
        cout << "Chi nhan Car, Motorcycle hoac Bicycle!\n";
        cin.clear();
    }
}

class phuong_tien {
private:
    int ma_xe;
    string loai_xe;
    int gio_vao;
    int tg_do;
    double phi_do;

public:
    phuong_tien();
    phuong_tien(int ma, const string& loai, int gio, int tg);

    int lay_ma_xe() const;
    string lay_loai_xe() const;
    int lay_gio_vao() const;
    int lay_tg_do() const;
    double lay_phi() const;

    void dat_ma_xe(int ma);
    void dat_loai_xe(const string& loai);
    void dat_gio_vao(int gio);
    void dat_tg_do(int tg);

    double tinh_phi();
    void hien_thi() const;
};

phuong_tien::phuong_tien() : ma_xe(0), loai_xe(""), gio_vao(0), tg_do(0), phi_do(0) {}

phuong_tien::phuong_tien(int ma, const string& loai, int gio, int tg)
    : ma_xe(ma), loai_xe(loai), gio_vao(gio), tg_do(tg), phi_do(0) {
    tinh_phi();
}

int phuong_tien::lay_ma_xe() const { return ma_xe; }
string phuong_tien::lay_loai_xe() const { return loai_xe; }
int phuong_tien::lay_gio_vao() const { return gio_vao; }
int phuong_tien::lay_tg_do() const { return tg_do; }
double phuong_tien::lay_phi() const { return phi_do; }

void phuong_tien::dat_ma_xe(int ma) { ma_xe = ma; }
void phuong_tien::dat_loai_xe(const string& loai) { loai_xe = loai; tinh_phi(); }
void phuong_tien::dat_gio_vao(int gio) { gio_vao = gio; tinh_phi(); }
void phuong_tien::dat_tg_do(int tg) { tg_do = tg; tinh_phi(); }

double phuong_tien::tinh_phi() {
    double gia = (loai_xe == "Car") ? 6.0 : (loai_xe == "Motorcycle") ? 4.0 : 2.0;
    bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
    phi_do = 0;
    for (int h = 0; h < tg_do; ++h)
        phi_do += gia * (h < 2 ? (cao_diem ? 1.30 : 0.95) : 0.90);
    return phi_do;
}

void phuong_tien::hien_thi() const {
    cout << "  ID: " << ma_xe << " | " << loai_xe
         << " | " << gio_vao << "h | " << tg_do << "h"
         << " | Phi: $" << fixed << setprecision(2) << phi_do << "\n";
}

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int suc_chua_ht;
    int so_xe;
    phuong_tien** ds_xe;

    void resize(int suc_chua_moi);
    void giai_phong();

public:
    bai_xe();
    bai_xe(int ma, char kt);
    bai_xe(const bai_xe& other);
    bai_xe& operator=(const bai_xe& other);
    ~bai_xe();

    int lay_ma() const;
    char lay_kich_thuoc() const;
    int lay_so_xe() const;
    int lay_suc_chua() const;

    void them(const phuong_tien& v);
    bool xoa(int ma_xe);
    int tim_xe(int ma_xe) const;
    void hien_thi() const;
    bool hien_thi_theo_loai(const string& loai) const;
    void thong_ke_loai(const string& loai, int& dem, double& tong) const;
};

void bai_xe::giai_phong() {
    if (ds_xe != nullptr) {
        for (int i = 0; i < so_xe; ++i) {
            delete ds_xe[i];
            ds_xe[i] = nullptr;
        }
        delete[] ds_xe;
        ds_xe = nullptr;
    }
    so_xe = 0;
}

void bai_xe::resize(int suc_chua_moi) {
    phuong_tien** mang_moi = new phuong_tien*[suc_chua_moi];
    for (int i = 0; i < suc_chua_moi; ++i) mang_moi[i] = nullptr;

    for (int i = 0; i < so_xe; ++i)
        mang_moi[i] = ds_xe[i];

    delete[] ds_xe;
    ds_xe = mang_moi;
    suc_chua_ht = suc_chua_moi;
    cout << "  -> Bai " << ma_bai << " da mo rong suc chua len " << suc_chua_ht << " xe!\n";
}

bai_xe::bai_xe() : ma_bai(0), kich_thuoc('S'), suc_chua_ht(1), so_xe(0) {
    ds_xe = new phuong_tien*[suc_chua_ht];
    for (int i = 0; i < suc_chua_ht; ++i) ds_xe[i] = nullptr;
}

bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt), so_xe(0) {
    suc_chua_ht = (kt == 'S') ? 1 : (kt == 'M') ? 2 : 3;
    ds_xe = new phuong_tien*[suc_chua_ht];
    for (int i = 0; i < suc_chua_ht; ++i) ds_xe[i] = nullptr;
}

bai_xe::bai_xe(const bai_xe& other)
    : ma_bai(other.ma_bai), kich_thuoc(other.kich_thuoc),
      suc_chua_ht(other.suc_chua_ht), so_xe(other.so_xe) {
    ds_xe = new phuong_tien*[suc_chua_ht];
    for (int i = 0; i < suc_chua_ht; ++i) {
        if (i < so_xe && other.ds_xe[i] != nullptr)
            ds_xe[i] = new phuong_tien(*other.ds_xe[i]);
        else
            ds_xe[i] = nullptr;
    }
}

bai_xe& bai_xe::operator=(const bai_xe& other) {
    if (this == &other) return *this;
    giai_phong();

    ma_bai = other.ma_bai;
    kich_thuoc = other.kich_thuoc;
    suc_chua_ht = other.suc_chua_ht;
    so_xe = other.so_xe;

    ds_xe = new phuong_tien*[suc_chua_ht];
    for (int i = 0; i < suc_chua_ht; ++i) {
        if (i < so_xe && other.ds_xe[i] != nullptr)
            ds_xe[i] = new phuong_tien(*other.ds_xe[i]);
        else
            ds_xe[i] = nullptr;
    }
    return *this;
}

bai_xe::~bai_xe() {
    giai_phong();
}

int bai_xe::lay_ma() const { return ma_bai; }
char bai_xe::lay_kich_thuoc() const { return kich_thuoc; }
int bai_xe::lay_so_xe() const { return so_xe; }
int bai_xe::lay_suc_chua() const { return suc_chua_ht; }

void bai_xe::them(const phuong_tien& v) {
    if (so_xe == suc_chua_ht) {
        resize(suc_chua_ht * 2);
    }
    ds_xe[so_xe] = new phuong_tien(v);
    so_xe++;
}

int bai_xe::tim_xe(int ma_xe) const {
    for (int i = 0; i < so_xe; ++i) {
        if (ds_xe[i] != nullptr && ds_xe[i]->lay_ma_xe() == ma_xe)
            return i;
    }
    return -1;
}

bool bai_xe::xoa(int ma_xe) {
    int vt = tim_xe(ma_xe);
    if (vt == -1) return false;

    delete ds_xe[vt];
    for (int i = vt; i < so_xe - 1; ++i) {
        ds_xe[i] = ds_xe[i + 1];
    }
    ds_xe[so_xe - 1] = nullptr;
    so_xe--;
    return true;
}

void bai_xe::hien_thi() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << so_xe << "/" << suc_chua_ht << " xe\n";
    for (int i = 0; i < so_xe; ++i) {
        if (ds_xe[i] != nullptr)
            ds_xe[i]->hien_thi();
    }
}

bool bai_xe::hien_thi_theo_loai(const string& loai) const {
    bool co = false;
    for (int i = 0; i < so_xe; ++i) {
        if (ds_xe[i] != nullptr && ds_xe[i]->lay_loai_xe() == loai) {
            if (!co) {
                cout << "Bai " << ma_bai << " [" << kich_thuoc << "]:\n";
                co = true;
            }
            ds_xe[i]->hien_thi();
        }
    }
    return co;
}

void bai_xe::thong_ke_loai(const string& loai, int& dem, double& tong) const {
    dem = 0;
    tong = 0;
    for (int i = 0; i < so_xe; ++i) {
        if (ds_xe[i] != nullptr && ds_xe[i]->lay_loai_xe() == loai) {
            dem++;
            tong += ds_xe[i]->lay_phi();
        }
    }
}

class SystemInterface {
private:
    int suc_chua_bai;
    int so_bai;
    bai_xe** ds_bai;

    void resize_he_thong(int suc_chua_moi);
    void giai_phong();

    int tim_bai(int ma) const;
    void tao_bai();
    void them_xe();
    void xoa_bai();
    void lay_xe_ra();
    void hien_thi_tat_ca() const;
    void hien_thi_xe_theo_bai() const;
    void liet_ke_theo_loai() const;
    void bao_cao_phi() const;

public:
    SystemInterface();
    SystemInterface(const SystemInterface& other);
    SystemInterface& operator=(const SystemInterface& other);                                        // Destructor
    ~SystemInterface();
    void runMenu();
    bool trung_ma_bai(int ma) const;
    bool trung_ma_xe(int ma) const;
    int sinh_id_ngau_nhien();
};

void SystemInterface::giai_phong() {
    if (ds_bai != nullptr) {
        for (int i = 0; i < so_bai; ++i) {
            delete ds_bai[i];
            ds_bai[i] = nullptr;
        }
        delete[] ds_bai;
        ds_bai = nullptr;
    }
    so_bai = 0;
}

void SystemInterface::resize_he_thong(int suc_chua_moi) {
    bai_xe** mang_moi = new bai_xe*[suc_chua_moi];
    for (int i = 0; i < suc_chua_moi; ++i) mang_moi[i] = nullptr;

    for (int i = 0; i < so_bai; ++i)
        mang_moi[i] = ds_bai[i];

    delete[] ds_bai;
    ds_bai = mang_moi;
    suc_chua_bai = suc_chua_moi;
    cout << "-> He thong da mo rong suc chua len " << suc_chua_bai << " bai do!\n";
}

SystemInterface::SystemInterface() : suc_chua_bai(5), so_bai(0) {
    ds_bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) ds_bai[i] = nullptr;
}

SystemInterface::SystemInterface(const SystemInterface& other)
    : suc_chua_bai(other.suc_chua_bai), so_bai(other.so_bai) {
    ds_bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) {
        if (i < so_bai && other.ds_bai[i] != nullptr)
            ds_bai[i] = new bai_xe(*other.ds_bai[i]);
        else
            ds_bai[i] = nullptr;
    }
}

SystemInterface& SystemInterface::operator=(const SystemInterface& other) {
    if (this == &other) return *this;
    giai_phong();

    suc_chua_bai = other.suc_chua_bai;
    so_bai = other.so_bai;

    ds_bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) {
        if (i < so_bai && other.ds_bai[i] != nullptr)
            ds_bai[i] = new bai_xe(*other.ds_bai[i]);
        else
            ds_bai[i] = nullptr;
    }
    return *this;
}

SystemInterface::~SystemInterface() {
    giai_phong();
}

int SystemInterface::sinh_id_ngau_nhien() { return rand() % 9000 + 1000; }

int SystemInterface::tim_bai(int ma) const {
    for (int i = 0; i < so_bai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->lay_ma() == ma)
            return i;
    }
    return -1;
}

bool SystemInterface::trung_ma_bai(int ma) const { return tim_bai(ma) != -1; }

bool SystemInterface::trung_ma_xe(int ma) const {
    for (int i = 0; i < so_bai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->tim_xe(ma) != -1)
            return true;
    }
    return false;
}

void SystemInterface::tao_bai() {
    if (so_bai == suc_chua_bai) {
        resize_he_thong(suc_chua_bai * 2);
    }
    int ma = doc_so("Ma bai: ", 1, 999999);
    char kt = doc_kich_thuoc();
    if (trung_ma_bai(ma)) {
        cout << "Canh bao: Ma bai " << ma << " da ton tai! ";
        do { ma = sinh_id_ngau_nhien(); } while (trung_ma_bai(ma));
        cout << "Tu dong gan ma moi: " << ma << "\n";
    }
    ds_bai[so_bai] = new bai_xe(ma, kt);
    so_bai++;
    cout << "Da tao bai " << ma << "\n";
}

void SystemInterface::them_xe() {
    if (so_bai == 0) {
        cout << "Chua co bai do nao! Hay tao bai truoc.\n";
        return;
    }
    int ma = doc_so("Ma xe: ", 1, 999999);
    string loai = doc_loai_xe("Loai (Car/Motorcycle/Bicycle): ");
    int gio = doc_so("Gio vao (0-23): ", 0, 23);
    int tg = doc_so("Thoi luong (1-23): ", 1, 23);
    if (trung_ma_xe(ma)) {
        cout << "Canh bao: Ma xe " << ma << " da ton tai! ";
        do { ma = sinh_id_ngau_nhien(); } while (trung_ma_xe(ma));
        cout << "Tu dong gan ma moi: " << ma << "\n";
    }
    phuong_tien v(ma, loai, gio, tg);
    int vi_tri_them = 0;
    for (int i = 0; i < so_bai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->lay_so_xe() < ds_bai[i]->lay_suc_chua()) {
            vi_tri_them = i;
            break;
        }
    }
    ds_bai[vi_tri_them]->them(v);
    cout << "Da xep xe " << ma << " vao bai " << ds_bai[vi_tri_them]->lay_ma()
         << " | Phi: $" << fixed << setprecision(2) << v.lay_phi() << "\n";
}

void SystemInterface::xoa_bai() {
    int ma = doc_so("Ma bai can xoa: ", 1, 999999);
    int vt = tim_bai(ma);
    if (vt == -1) {
        cout << "Khong tim thay bai " << ma << "\n";
        return;
    }
    delete ds_bai[vt];
    for (int i = vt; i < so_bai - 1; ++i) {
        ds_bai[i] = ds_bai[i + 1];
    }
    ds_bai[so_bai - 1] = nullptr;
    so_bai--;
    cout << "Da xoa bai " << ma << "\n";
}

void SystemInterface::lay_xe_ra() {
    int ma = doc_so("Ma xe can lay ra: ", 1, 999999);
    for (int i = 0; i < so_bai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->xoa(ma)) {
            cout << "Da lay xe " << ma << " ra khoi bai " << ds_bai[i]->lay_ma() << "\n";
            return;
        }
    }
    cout << "Khong tim thay xe " << ma << "\n";
}

void SystemInterface::hien_thi_tat_ca() const {
    if (so_bai == 0) {
        cout << "Chua co bai do nao.\n";
        return;
    }
    for (int i = 0; i < so_bai; ++i) {
        if (ds_bai[i] != nullptr)
            ds_bai[i]->hien_thi();
    }
}

void SystemInterface::hien_thi_xe_theo_bai() const {
    int ma = doc_so("Ma bai: ", 1, 999999);
    int vt = tim_bai(ma);
    if (vt == -1) cout << "Khong tim thay bai " << ma << "\n";
    else ds_bai[vt]->hien_thi();
}

void SystemInterface::liet_ke_theo_loai() const {
    string loai = doc_loai_xe("Loai xe: ");
    bool co = false;
    for (int i = 0; i < so_bai; ++i) {
        if (ds_bai[i] != nullptr && ds_bai[i]->hien_thi_theo_loai(loai))
            co = true;
    }
    if (!co) cout << "Khong co xe loai " << loai << "\n";
}

void SystemInterface::bao_cao_phi() const {
    const string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};
    for (int t = 0; t < 3; ++t) {
        int dem = 0;
        double tong = 0;
        cout << "--- " << loai_arr[t] << " ---\n";
        for (int i = 0; i < so_bai; ++i) {
            if (ds_bai[i] == nullptr) continue;
            int d;
            double s;
            ds_bai[i]->thong_ke_loai(loai_arr[t], d, s);
            dem += d;
            tong += s;
            cout << "  Bai " << ds_bai[i]->lay_ma() << ": ";
            if (d == 0) cout << "khong co xe\n";
            else cout << d << " xe | TB: $" << fixed << setprecision(2) << s / d << "\n";
        }
        cout << "  Toan he thong: ";
        if (dem == 0) cout << "khong co xe\n";
        else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
    }
}

void SystemInterface::runMenu() {
    int chon;
    do {
        cout << "\n===== QUAN LY BAI DO XE (GIAI DOAN 3) =====\n";
        cout << "1. Tao bai do\n";
        cout << "2. Them xe\n";
        cout << "3. Xoa bai do\n";
        cout << "4. Lay xe ra\n";
        cout << "5. Hien thi tat ca bai do\n";
        cout << "6. Hien thi xe theo bai\n";
        cout << "7. Liet ke xe theo loai\n";
        cout << "8. Bao cao phi trung binh\n";
        cout << "9. Thoat\n";
        chon = doc_so("Chon: ", 1, 9);
        switch (chon) {
            case 1: tao_bai(); break;
            case 2: them_xe(); break;
            case 3: xoa_bai(); break;
            case 4: lay_xe_ra(); break;
            case 5: hien_thi_tat_ca(); break;
            case 6: hien_thi_xe_theo_bai(); break;
            case 7: liet_ke_theo_loai(); break;
            case 8: bao_cao_phi(); break;
            case 9: cout << "Dang giai phong bo nho Heap va thoat. Tam biet!\n"; break;
        }
    } while (chon != 9);
}

int main() {
    srand((unsigned)time(0));
    SystemInterface sys;
    sys.runMenu();
    return 0;
}

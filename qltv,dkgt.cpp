#include "gym.h"
#include <iostream>
#include <iomanip>
#include <memory>
#include <set>
#include <stdexcept>
#include <utility>
using namespace std;

// ======================= Ngay =======================
bool Ngay::namNhuan(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

int Ngay::soNgayTrongThang(int m, int y) {
    static const int n[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return (m == 2 && namNhuan(y)) ? 29 : n[m - 1];
}

Ngay::Ngay(int d, int m, int y) : ngay(d), thang(m), nam(y) {
    if (y < 1 || m < 1 || m > 12 || d < 1 || d > soNgayTrongThang(m, y))
        throw invalid_argument("Ngay thang nam khong hop le");
}

void Ngay::xuat() const {
    cout << setfill('0') << setw(2) << ngay << "/" << setw(2) << thang
         << "/" << nam << setfill(' ');
}

// ======================= GoiTap =======================
GoiTap::GoiTap(string id, string ten, string maGT, Ngay ngay, bool sv)
    : idUser(move(id)), tenNguoiDangKi(move(ten)), maGioiThieu(move(maGT)),
      ngayDangKi(ngay), laSinhVien(sv) {}

void GoiTap::xuat() const {
    cout << "[" << tenGoi() << "] ID: " << idUser
         << " | Ten: " << tenNguoiDangKi
         << " | Ma gioi thieu: " << (maGioiThieu.empty() ? "(khong)" : maGioiThieu)
         << " | Ngay DK: ";
    ngayDangKi.xuat();
    cout << "\n   Gia goi   : " << giaGoi() << " VND"
         << "\n   Quyen loi : " << quyenLoi()
         << "\n   Dich vu   : " << choPhepDungDichVu() << "\n";
}

// ======================= GoiThang =======================
int GoiThang::giaGoi() const { return 500000; }
string GoiThang::quyenLoi() const { return "Tap gym khong gioi han trong 1 thang"; }
string GoiThang::choPhepDungDichVu() const { return "Phong tap, may cardio, ta"; }
string GoiThang::tenGoi() const { return "Goi Thang"; }

// ======================= GoiNam =======================
int GoiNam::giaGoi() const { return 5000000; }
string GoiNam::quyenLoi() const {
    return "Tap gym khong gioi han trong 12 thang, giam gia so voi mua le";
}
string GoiNam::choPhepDungDichVu() const { return "Phong tap, may cardio, ta, phong xong hoi"; }
string GoiNam::tenGoi() const { return "Goi Nam"; }

// ======================= GoiNamVIP =======================
int GoiNamVIP::giaGoi() const { return 9000000; }
string GoiNamVIP::quyenLoi() const {
    return GoiNam::quyenLoi() + ", HLV rieng va tu do rieng";
}
string GoiNamVIP::choPhepDungDichVu() const {
    return GoiNam::choPhepDungDichVu() + ", HLV rieng, tu do rieng";
}
string GoiNamVIP::tenGoi() const { return "Goi Nam VIP"; }

// ======================= GoiTheoBuoi =======================
GoiTheoBuoi::GoiTheoBuoi(string id, string ten, string maGT, Ngay ngay, int soBuoi, bool sv)
    : GoiTap(move(id), move(ten), move(maGT), ngay, sv), soBuoi(soBuoi) {
    if (soBuoi <= 0 || soBuoi > SO_BUOI_TOI_DA)
        throw invalid_argument("So buoi phai trong khoang 1.." + to_string(SO_BUOI_TOI_DA));
}
int GoiTheoBuoi::giaGoi() const { return GIA_MOI_BUOI * soBuoi; }
string GoiTheoBuoi::quyenLoi() const { return "Tap theo tung buoi (" + to_string(soBuoi) + " buoi)"; }
string GoiTheoBuoi::choPhepDungDichVu() const { return "Phong tap, may cardio"; }
string GoiTheoBuoi::tenGoi() const { return "Goi Theo Buoi"; }

// ======================= QuyTacGiamGia =======================
QuyTacGiamGia::QuyTacGiamGia() : tongUuDai(0) {}

void QuyTacGiamGia::thayDoiUuDai(const GoiTap& chuGoi, const vector<const GoiTap*>& tatCa,
                                 int uuDaiGioiHan) {
    for (const GoiTap* p : tatCa) {
        if (!p) continue;
        if (p->getIdUser() != chuGoi.getIdUser() &&
            p->getMaGioiThieu() == chuGoi.getIdUser()) {
            tongUuDai += UU_DAI_GIOI_THIEU;
        }
    }
    if (chuGoi.getLaSinhVien()) tongUuDai += UU_DAI_SINH_VIEN;
    if (uuDaiGioiHan > 0) tongUuDai += uuDaiGioiHan;
}

int QuyTacGiamGia::apDung(int giaGoc) {
    if (giaGoc <= 0) return 0;
    int giam = (tongUuDai < giaGoc) ? tongUuDai : giaGoc;
    tongUuDai -= giam;
    return giaGoc - giam;
}

// ======================= Tính tổng doanh thu =======================
long long tinhTongDoanhThu(const vector<const GoiTap*>& dsGoi, int uuDaiGioiHan) {
    set<string> daCo;
    for (const GoiTap* g : dsGoi) {
        if (!g) continue;
        if (!daCo.insert(g->getIdUser()).second)
            throw invalid_argument("Trung idUser: " + g->getIdUser());
    }

    long long tong = 0;
    for (const GoiTap* g : dsGoi) {
        if (!g) continue;
        QuyTacGiamGia quyTac;
        quyTac.thayDoiUuDai(*g, dsGoi, uuDaiGioiHan);
        tong += quyTac.apDung(g->giaGoi());
    }
    return tong;
}

// ======================= main =======================
int main() {
    try {
        vector<unique_ptr<GoiTap>> ds;
        ds.push_back(make_unique<GoiThang>("U001", "Nguyen Van A", "", Ngay(1, 12, 2026), true));
        ds.push_back(make_unique<GoiNam>("U002", "Tran Thi B", "U001", Ngay(5, 12, 2026)));
        ds.push_back(make_unique<GoiNamVIP>("U003", "Le Van C", "U001", Ngay(10, 12, 2026)));
        ds.push_back(make_unique<GoiTheoBuoi>("U004", "Pham Thi D", "U002", Ngay(15, 12, 2026), 10, true));

        cout << "=== DANH SACH GOI TAP ===\n";
        vector<const GoiTap*> dsView;
        dsView.reserve(ds.size());
        for (const auto& g : ds) {
            g->xuat();
            cout << "\n";
            dsView.push_back(g.get());
        }

        long long doanhThu = tinhTongDoanhThu(dsView, 20000);
        cout << "=== TONG DOANH THU (sau giam gia): " << doanhThu << " VND ===\n";
    } catch (const exception& e) {
        cerr << "Loi: " << e.what() << "\n";
        return 1;
    }
    return 0;
}

#include "Ngay_HoiVien.h"

#include <sstream>
#include <iomanip>
#include <limits>
#include <cctype>

Ngay::Ngay() : ngay(1), thang(1), nam(2000) {}

Ngay::Ngay(int d, int m, int y) : ngay(d), thang(m), nam(y) {
    if (!hopLe(d, m, y)) {
        ngay = 1;
        thang = 1;
        nam = 2000;
    }
}

int Ngay::getNgay() const { return ngay; }
int Ngay::getThang() const { return thang; }
int Ngay::getNam() const { return nam; }

bool Ngay::laNamNhuan(int y) {
    return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
}

int Ngay::soNgayTrongThang(int m, int y) {
    if (m < 1 || m > 12) return 0;
    const int ngayTrongThang[] = {31, 28, 31, 30, 31, 30,
                                  31, 31, 30, 31, 30, 31};
    if (m == 2 && laNamNhuan(y)) return 29;
    return ngayTrongThang[m - 1];
}

bool Ngay::hopLe(int d, int m, int y) {
    if (y < 1 || m < 1 || m > 12) return false;
    return d >= 1 && d <= soNgayTrongThang(m, y);
}

bool Ngay::hopLe() const {
    return hopLe(ngay, thang, nam);
}

Ngay Ngay::congNgay(int soNgay) const {
    if (!hopLe()) return *this;
    Ngay ketQua = *this;
    if (soNgay >= 0) {
        while (soNgay > 0) {
            int conLai = soNgayTrongThang(ketQua.thang, ketQua.nam) - ketQua.ngay;
            if (soNgay <= conLai) {
                ketQua.ngay += soNgay;
                soNgay = 0;
            } else {
                soNgay -= conLai + 1;
                ketQua.ngay = 1;
                if (ketQua.thang == 12) {
                    ketQua.thang = 1;
                    ++ketQua.nam;
                } else {
                    ++ketQua.thang;
                }
            }
        }
    } else {
        while (soNgay < 0) {
            if (-soNgay < ketQua.ngay) {
                ketQua.ngay += soNgay;
                soNgay = 0;
            } else {
                soNgay += ketQua.ngay;
                if (ketQua.thang == 1) {
                    ketQua.thang = 12;
                    --ketQua.nam;
                } else {
                    --ketQua.thang;
                }
                ketQua.ngay = soNgayTrongThang(ketQua.thang, ketQua.nam);
                ++soNgay;
            }
        }
    }
    return ketQua;
}

Ngay Ngay::congThang(int soThang) const {
    if (!hopLe()) return *this;
    long long tongThang = static_cast<long long>(nam) * 12 + (thang - 1) + soThang;
    if (tongThang < 12) return Ngay();
    int namMoi = static_cast<int>(tongThang / 12);
    int thangMoi = static_cast<int>(tongThang % 12) + 1;
    int ngayMoi = ngay;
    int gioiHan = soNgayTrongThang(thangMoi, namMoi);
    if (ngayMoi > gioiHan) ngayMoi = gioiHan;
    return Ngay(ngayMoi, thangMoi, namMoi);
}

int Ngay::soThangTronDen(const Ngay& moc) const {
    if (!hopLe() || !moc.hopLe() || moc < *this) return -1;
    int soThang = (moc.nam - nam) * 12 + (moc.thang - thang);
    if (moc.ngay < ngay) --soThang;
    return soThang < 0 ? 0 : soThang;
}

std::string Ngay::toString() const {
    std::ostringstream ss;
    ss << std::setfill('0') << std::setw(2) << ngay << "/"
       << std::setw(2) << thang << "/" << std::setw(4) << nam;
    return ss.str();
}

bool Ngay::operator==(const Ngay& o) const {
    return ngay == o.ngay && thang == o.thang && nam == o.nam;
}
bool Ngay::operator!=(const Ngay& o) const { return !(*this == o); }
bool Ngay::operator<(const Ngay& o) const {
    if (nam != o.nam) return nam < o.nam;
    if (thang != o.thang) return thang < o.thang;
    return ngay < o.ngay;
}
bool Ngay::operator<=(const Ngay& o) const { return *this < o || *this == o; }
bool Ngay::operator>(const Ngay& o) const { return o < *this; }
bool Ngay::operator>=(const Ngay& o) const { return !(*this < o); }

bool nhapNgay(std::istream& in, std::ostream& out,
              const std::string& loiNhac, Ngay& ketQua) {
    std::string dong;
    out << loiNhac;
    if (!std::getline(in, dong)) return false;

    int d, m, y;
    char sep1, sep2;
    std::istringstream ss(dong);
    if (!(ss >> d >> sep1 >> m >> sep2 >> y) ||
        sep1 != '/' || sep2 != '/') {
        out << "Ngay khong dung dinh dang dd/mm/yyyy.\n";
        return false;
    }
    ss >> std::ws;
    if (!ss.eof() || !Ngay::hopLe(d, m, y)) {
        out << "Ngay khong hop le. Vui long kiem tra lai.\n";
        return false;
    }
    ketQua = Ngay(d, m, y);
    return true;
}

HoiVien::HoiVien(const std::string& ma, const std::string& ten,
                 const std::string& sdt, const std::string& goi,
                 const Ngay& batDau, const Ngay& dangKy,
                 const Ngay& hetHan)
    : maHoiVien(ma), hoTen(ten), soDienThoai(sdt), tenGoi(goi),
      ngayBatDau(batDau), ngayDangKy(dangKy), ngayHetHan(hetHan) {}

HoiVien::~HoiVien() = default;

std::string HoiVien::getMaHoiVien() const { return maHoiVien; }
std::string HoiVien::getHoTen() const { return hoTen; }
std::string HoiVien::getSoDienThoai() const { return soDienThoai; }
std::string HoiVien::getTenGoi() const { return tenGoi; }
Ngay HoiVien::getNgayBatDau() const { return ngayBatDau; }
Ngay HoiVien::getNgayDangKy() const { return ngayDangKy; }
Ngay HoiVien::getNgayHetHan() const { return ngayHetHan; }

void HoiVien::hienThi(std::ostream& out) const {
    out << "Ma hoi vien: " << maHoiVien << '\n'
        << "Ho ten: " << hoTen << '\n'
        << "So dien thoai: " << soDienThoai << '\n'
        << "Goi dang ky: " << tenGoi << '\n'
        << "Ngay bat dau tham gia: " << ngayBatDau.toString() << '\n'
        << "Ngay dang ky: " << ngayDangKy.toString() << '\n'
        << "Ngay het han: " << ngayHetHan.toString() << '\n'
        << "Loai hoi vien: " << loaiHoiVien() << '\n'
        << "Quyen loi: " << quyenLoi() << '\n';
}

HoiVienThuong::HoiVienThuong(const std::string& ma, const std::string& ten,
                             const std::string& sdt, const std::string& goi,
                             const Ngay& batDau, const Ngay& dangKy,
                             const Ngay& hetHan)
    : HoiVien(ma, ten, sdt, goi, batDau, dangKy, hetHan) {}

std::string HoiVienThuong::loaiHoiVien() const {
    return "Hoi vien thuong";
}

std::string HoiVienThuong::quyenLoi() const {
    return "Su dung cac dich vu co ban theo goi da dang ky.";
}

HoiVienThanThiet::HoiVienThanThiet(const std::string& ma, const std::string& ten,
                                   const std::string& sdt, const std::string& goi,
                                   const Ngay& batDau, const Ngay& dangKy,
                                   const Ngay& hetHan)
    : HoiVienThuong(ma, ten, sdt, goi, batDau, dangKy, hetHan) {}

std::string HoiVienThanThiet::loaiHoiVien() const {
    return "Hoi vien than thiet";
}

std::string HoiVienThanThiet::quyenLoi() const {
    return "Huong quyen loi hoi vien thuong va duoc giam 5% moi lan mua goi.";
}

void HoiVienThanThiet::hienThi(std::ostream& out) const {
    HoiVien::hienThi(out);
}

std::unique_ptr<HoiVien> taoHoiVien(
    const std::string& ma, const std::string& ten,
    const std::string& sdt, const std::string& goi,
    const Ngay& ngayBatDau, const Ngay& ngayDangKy,
    const Ngay& ngayHetHan) {

    int thoiGianThamGia = ngayBatDau.soThangTronDen(ngayDangKy);
    if (thoiGianThamGia >= 12) {
        return std::unique_ptr<HoiVien>(new HoiVienThanThiet(
            ma, ten, sdt, goi, ngayBatDau, ngayDangKy, ngayHetHan));
    }
    return std::unique_ptr<HoiVien>(new HoiVienThuong(
            ma, ten, sdt, goi, ngayBatDau, ngayDangKy, ngayHetHan));
}

static std::string docChuoiKhongRong(std::istream& in, std::ostream& out,
                                     const std::string& nhac) {
    std::string s;
    while (true) {
        out << nhac;
        if (!std::getline(in, s)) return "";
        std::size_t dau = s.find_first_not_of(" \t\r\n");
        if (dau != std::string::npos) {
            std::size_t cuoi = s.find_last_not_of(" \t\r\n");
            return s.substr(dau, cuoi - dau + 1);
        }
        out << "Du lieu khong duoc de trong.\n";
    }
}

bool dangKyHoiVien(std::vector<std::unique_ptr<HoiVien>>& danhSach,
                   std::istream& in, std::ostream& out,
                   const Ngay& ngayHienTai,
                   const std::string& tenGoi,
                   int soThangGoi) {
    if (!ngayHienTai.hopLe()) {
        out << "Loi: ngay hien tai khong hop le.\n";
        return false;
    }
    if (tenGoi.empty() || soThangGoi <= 0) {
        out << "Loi: thong tin goi tap khong hop le.\n";
        return false;
    }

    out << "\n===== DANG KY HOI VIEN =====\n";
    std::string ma = docChuoiKhongRong(in, out, "Nhap ma hoi vien: ");
    if (ma.empty()) return false;

    if (ma.size() > 20) {   // cac chuc nang khac chi nhan ma toi da 20 ky tu
        out << "Ma hoi vien toi da 20 ky tu.\n";
        return false;
    }

    for (const auto& hv : danhSach) {
        if (hv && hv->getMaHoiVien() == ma) {
            out << "Ma hoi vien da ton tai. Khong the dang ky trung ma.\n";
            return false;
        }
    }

    std::string ten = docChuoiKhongRong(in, out, "Nhap ho ten: ");
    if (ten.empty()) return false;

    std::string sdt;
    while (true) {   // so dien thoai: chi gom chu so, dai 9..11
        sdt = docChuoiKhongRong(in, out, "Nhap so dien thoai: ");
        if (sdt.empty()) return false;
        if (sdt.size() >= 9 && sdt.size() <= 11 &&
            sdt.find_first_not_of("0123456789") == std::string::npos) break;
        out << "So dien thoai khong hop le (9-11 chu so), nhap lai.\n";
    }

    // hoi vien moi: ngay bat dau tham gia la ngay dang ky
    const Ngay ngayBatDau = ngayHienTai;

    Ngay ngayHetHan = ngayHienTai.congThang(soThangGoi);
    std::unique_ptr<HoiVien> hoiVien = taoHoiVien(
        ma, ten, sdt, tenGoi, ngayBatDau, ngayHienTai, ngayHetHan);

    out << "\nDang ky thanh cong!\n";
    hoiVien->hienThi(out);
    danhSach.push_back(std::move(hoiVien));
    return true;
}

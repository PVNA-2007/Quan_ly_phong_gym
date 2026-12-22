#include "qltv_dkgt.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <utility>
using namespace std;
// ======================= GoiTap =======================
GoiTap::GoiTap(string id, string ten, string maGT, Ngay ngay, bool sv)
    : idUser(move(id)), tenNguoiDangKi(move(ten)), maGioiThieu(move(maGT)),
      ngayDangKi(ngay), laSinhVien(sv) {}

void GoiTap::xuat() const {
    cout << "[" << tenGoi() << "] ID: " << idUser
         << " | Ten: " << tenNguoiDangKi
         << " | Ma gioi thieu: " << (maGioiThieu.empty() ? "(khong)" : maGioiThieu)
         << " | Ngay DK: ";
    cout << ngayDangKi.toString()
         << "\n   Gia goi   : " << giaGoi() << " VND"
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

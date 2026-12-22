#include "qltv_dkgt.h"
#include <iostream>
#include <initializer_list>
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
         << "\n   Dich vu   :";
    for (const char* dv : {DichVu::PHONG_TAP, DichVu::CARDIO, DichVu::TA,
                           DichVu::XONG_HOI, DichVu::HLV, DichVu::TU_DO})
        if (choPhepDungDichVu(dv)) cout << " [" << dv << "]";
    cout << "\n";
}

// ======================= GoiThang =======================
int GoiThang::giaGoi() const { return 500000; }
string GoiThang::quyenLoi() const { return "Tap gym khong gioi han trong 1 thang"; }
bool GoiThang::choPhepDungDichVu(const string& dv) const {
    return dv == DichVu::PHONG_TAP || dv == DichVu::CARDIO || dv == DichVu::TA;
}
string GoiThang::tenGoi() const { return "Goi Thang"; }

// ======================= GoiNam =======================
int GoiNam::giaGoi() const { return 5000000; }
string GoiNam::quyenLoi() const {
    return "Tap gym khong gioi han trong 12 thang, giam gia so voi mua le";
}
bool GoiNam::choPhepDungDichVu(const string& dv) const {
    return GoiThang::choPhepDungDichVu(dv) || dv == DichVu::XONG_HOI;
}
string GoiNam::tenGoi() const { return "Goi Nam"; }

// ======================= GoiNamVIP =======================
int GoiNamVIP::giaGoi() const { return 9000000; }
string GoiNamVIP::quyenLoi() const {
    return GoiNam::quyenLoi() + ", HLV rieng va tu do rieng";
}
bool GoiNamVIP::choPhepDungDichVu(const string& dv) const {
    return GoiNam::choPhepDungDichVu(dv) || dv == DichVu::HLV || dv == DichVu::TU_DO;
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
bool GoiTheoBuoi::choPhepDungDichVu(const string& dv) const {
    return dv == DichVu::PHONG_TAP || dv == DichVu::CARDIO;
}
string GoiTheoBuoi::tenGoi() const { return "Goi Theo Buoi"; }

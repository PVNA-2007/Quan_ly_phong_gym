#pragma once
// ===== PHONG GYM: huan luyen vien, lich tap, cac ham kiem tra, dat lich HLV, hoi vien sap het han =====
#include <memory>
#include <string>
#include <vector>
#include "qltv_dkgt.h"          
#include "Ngay_HoiVien.h"    // (Ngay, HoiVien, nhapNgay)

// ---------- LOP HUAN LUYEN VIEN ----------
// Thong tin cua mot huan luyen vien.
class HuanLuyenVien {
private:
    std::string idHLV_;
    std::string ten_;
    int tuoi_;
    std::string trinhDo_;       // bang cap, chung nhan, kinh nghiem (co the de trong)
    double tiLeThanhCong_;      // phan tram, tu 0 den 100
public:
    HuanLuyenVien(const std::string& idHLV, const std::string& ten, int tuoi,
                  const std::string& trinhDo, double tiLeThanhCong);

    // Cac ham lay thong tin (const: khong sua doi tuong)
    std::string getIDHLV() const;
    std::string getTen() const;
    int getTuoi() const;
    std::string getTrinhDo() const;
    double getTiLeThanhCong() const;

    void hienThi() const;
};

// ---------- LOP LICH TAP ----------
// Mot lich tap: HLV nao - hoi vien nao - ngay nao.
class LichTap {
private:
    std::string idHLV_;
    std::string idUser_;     // ma hoi vien
    Ngay ngayTap_;
public:
    LichTap(const std::string& idHLV, const std::string& idUser, const Ngay& ngayTap);

    std::string getIDHLV() const;
    std::string getIDUser() const;
    Ngay getNgayTap() const;

    void hienThi() const;
};

// ---------- LOP TRO GIUP: QUAN LY HLV ----------
// Lop tro giup: giu danh sach HLV va tra cuu thong tin.
class QuanLyHLV {
private:
    std::vector<HuanLuyenVien> ds_;
public:
    bool them(const HuanLuyenVien& hlv);                      // false neu trung IDHLV
    const HuanLuyenVien* tim(const std::string& idHLV) const; // nullptr neu khong co
    int soLuong() const;
    void hienThiTatCa() const;
};

// ---------- LOP TRO GIUP: QUAN LY LICH TAP ----------
// Lop tro giup: giu danh sach lich tap va tra cuu thong tin.
class QuanLyLichTap {
private:
    std::vector<LichTap> ds_;
public:
    void them(const LichTap& lich);
    int soLuong() const;
    bool hlvCoLich(const std::string& idHLV, const Ngay& ngay) const;
    bool userCoLich(const std::string& idUser, const Ngay& ngay) const;
    int demLichCuaHLV(const std::string& idHLV) const;
    int demLichCuaUser(const std::string& idUser) const;
};

// ---------- CAC HAM KIEM TRA NGOAI ----------
const int SO_NGAY_CANH_BAO = 3;   // "sap het han" = con toi da 3 ngay

// Cac ham kiem tra ngoai (khong thuoc lop nao).
// Quy uoc chung: tra ve "" neu hop le, nguoc lai tra ve cau thong bao loi.
std::string kiemTraThongTinHLV(const std::string& idHLV, const std::string& ten,
                               int tuoi, double tiLeThanhCong);
std::string kiemTraHLVTonTai(const QuanLyHLV& ql, const std::string& idHLV);
std::string kiemTraGoiConHan(const HoiVien& hv, const Ngay& ngayTap);
std::string kiemTraGoiCoHLV(const GoiTap* goi, const std::string& tenGoi);
std::string kiemTraTrungLich(const QuanLyLichTap& ql, const LichTap& lichMoi);

// So ngay tu homNay den ngayHetHan; tra ve -1 neu ngayHetHan da qua.
int soNgayConLai(const Ngay& homNay, const Ngay& ngayHetHan);

// Danh sach hoi vien het han trong khoang [homNay, homNay + soNgay], sap theo ngay het han.
std::vector<const HoiVien*> lapDanhSachSapHetHan(
    const std::vector<std::unique_ptr<HoiVien>>& dsHoiVien,
    const Ngay& homNay, int soNgay = SO_NGAY_CANH_BAO);

// ---------- LOP PHONG GYM (QUAN LY CHINH) ----------
// Lop quan ly chinh cua phong gym.
class PhongGym {
private:
    // Mot goi tap kem ten goi (ten phai trung voi HoiVien::getTenGoi())
    struct GoiDangKy {
        std::string tenGoi;
        std::unique_ptr<GoiTap> goi;
    };

    std::vector<std::unique_ptr<HoiVien>> dsHoiVien_;
    std::vector<GoiDangKy> dsGoi_;
    QuanLyHLV qlHLV_;
    QuanLyLichTap qlLich_;
public:
    bool themHoiVien(std::unique_ptr<HoiVien> hv);              // false neu trung ma
    bool themGoi(const std::string& tenGoi, std::unique_ptr<GoiTap> goi);
    bool themHLV(const HuanLuyenVien& hlv);

    const HoiVien* timHoiVien(const std::string& idUser) const; // nullptr neu khong co
    const GoiTap* timGoi(const std::string& tenGoi) const;      // nullptr neu khong co
    const std::vector<std::unique_ptr<HoiVien>>& dsHoiVien() const;
    const QuanLyHLV& hlv() const;
    const QuanLyLichTap& lich() const;

    // Tra ve "" neu dat lich thanh cong, nguoc lai tra ve thong bao loi.
    std::string datLichHLV(const std::string& idUser, const std::string& idHLV, const Ngay& ngayTap);

    // Hoi vien het han trong SO_NGAY_CANH_BAO (3) ngay toi.
    std::vector<const HoiVien*> danhSachSapHetHan(const Ngay& homNay) const;
};

// ---------- CHUC NANG: DAT LICH HLV VA HOI VIEN SAP HET HAN ----------
void chucNangDatLichHLV(PhongGym& gym);                                   // Menu 4
void chucNangHoiVienSapHetHan(const PhongGym& gym, const Ngay& homNay);   // Menu 6
Ngay ngayHeThong();                                                       // ngay hien tai cua may

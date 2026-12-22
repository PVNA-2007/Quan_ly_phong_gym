#ifndef GYM_H
#define GYM_H

#include <string>
#include <vector>
#include "Ngay_HoiVien.h"

// Ten cac dich vu trong phong gym
namespace DichVu {
    const char* const PHONG_TAP = "Phong tap";
    const char* const CARDIO    = "May cardio";
    const char* const TA        = "Ta";
    const char* const XONG_HOI  = "Xong hoi";
    const char* const HLV       = "HLV rieng";
    const char* const TU_DO     = "Tu do rieng";
}

// ======================= Issue 1: GoiTap =======================
class GoiTap {
protected:
    std::string idUser;
    std::string tenNguoiDangKi;
    std::string maGioiThieu;   // id của người dùng khác (rỗng nếu không có)
    Ngay ngayDangKi;
    bool laSinhVien;           // phục vụ ưu đãi sinh viên ở issue 2
public:
    GoiTap(std::string id, std::string ten, std::string maGT, Ngay ngay, bool sv = false);
    virtual ~GoiTap() = default;

    virtual int giaGoi() const = 0;
    virtual std::string quyenLoi() const = 0;
    virtual bool choPhepDungDichVu(const std::string& dichVu) const = 0;
    virtual std::string tenGoi() const = 0;

    const std::string& getIdUser() const { return idUser; }
    const std::string& getTenNguoiDangKi() const { return tenNguoiDangKi; }
    const std::string& getMaGioiThieu() const { return maGioiThieu; }
    bool getLaSinhVien() const { return laSinhVien; }

    void xuat() const;
};

// ---------- Nhánh 1: GoiTap -> GoiThang -> GoiNam -> GoiNamVIP ----------
class GoiThang : public GoiTap {
public:
    using GoiTap::GoiTap;
    int giaGoi() const override;
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;
    std::string tenGoi() const override;
};

class GoiNam : public GoiThang {
public:
    using GoiThang::GoiThang;
    int giaGoi() const override;
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;
    std::string tenGoi() const override;
};

class GoiNamVIP : public GoiNam {
public:
    using GoiNam::GoiNam;
    int giaGoi() const override;
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;
    std::string tenGoi() const override;
};

// ---------- Nhánh 2: GoiTap -> GoiTheoBuoi ----------
class GoiTheoBuoi : public GoiTap {
private:
    int soBuoi;
public:
    static constexpr int GIA_MOI_BUOI = 60000;
    static constexpr int SO_BUOI_TOI_DA = 1000;  // tránh tràn số int

    GoiTheoBuoi(std::string id, std::string ten, std::string maGT, Ngay ngay,
                int soBuoi, bool sv = false);
    int giaGoi() const override;
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;
    std::string tenGoi() const override;
};

#endif

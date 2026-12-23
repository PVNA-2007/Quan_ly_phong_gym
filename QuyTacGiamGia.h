#ifndef QUY_TAC_GIAM_GIA_H
#define QUY_TAC_GIAM_GIA_H

#include <string>
#include "qltv_dkgt.h"

// Thong tin cua mot lan mua goi, de cac quy tac tinh tien giam.
struct NguCanhGia {
    const GoiTap* goi;      // goi dang mua
    bool laDangKy;          // true: dang ky moi; false: gia han
    int soNgayConHan;       // so ngay con han cua goi cu (-1 neu da het han / dang ky moi)
    int tienThuong;         // tien uu dai dang tich luy (gioi thieu ban)
    bool laThanThiet;       // hoi vien than thiet (tu 12 thang)
};

// Strategy: lop truu tuong, moi quy tac giam gia la mot lop con.
class QuyTacGiamGia {
public:
    virtual ~QuyTacGiamGia() = default;
    virtual std::string ten() const = 0;
    virtual int tinhGiam(const NguCanhGia& nc) const = 0;   // so tien duoc giam (VND)
};

class GiamSinhVien : public QuyTacGiamGia {
public:
    static constexpr int MUC_GIAM = 100000;   // mot lan khi dang ky
    std::string ten() const override;
    int tinhGiam(const NguCanhGia& nc) const override;
};

class GiamThanThiet : public QuyTacGiamGia {
public:
    static constexpr int PHAN_TRAM = 5;
    std::string ten() const override;
    int tinhGiam(const NguCanhGia& nc) const override;
};

class GiamGioiThieu : public QuyTacGiamGia {
public:
    static constexpr int THUONG_MOI_NGUOI = 50000;
    std::string ten() const override;
    int tinhGiam(const NguCanhGia& nc) const override;
};

class GiamGiaHanSom : public QuyTacGiamGia {
public:
    static constexpr int PHAN_TRAM = 5;
    static constexpr int SO_NGAY_TOI_THIEU = 7;
    std::string ten() const override;
    int tinhGiam(const NguCanhGia& nc) const override;
};

#endif

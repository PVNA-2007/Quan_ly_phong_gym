#ifndef GYM_H
#define GYM_H

#include <string>
#include <vector>

// ======================= Lớp Ngay =======================
class Ngay {
private:
    int ngay, thang, nam;

    static bool namNhuan(int y);
    static int soNgayTrongThang(int m, int y);
public:
    Ngay(int d = 1, int m = 1, int y = 2026);
    void xuat() const;
};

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
    virtual std::string choPhepDungDichVu() const = 0;
    virtual std::string tenGoi() const = 0;

    const std::string& getIdUser() const { return idUser; }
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
    std::string choPhepDungDichVu() const override;
    std::string tenGoi() const override;
};

class GoiNam : public GoiThang {
public:
    using GoiThang::GoiThang;
    int giaGoi() const override;
    std::string quyenLoi() const override;
    std::string choPhepDungDichVu() const override;
    std::string tenGoi() const override;
};

class GoiNamVIP : public GoiNam {
public:
    using GoiNam::GoiNam;
    int giaGoi() const override;
    std::string quyenLoi() const override;
    std::string choPhepDungDichVu() const override;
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
    std::string choPhepDungDichVu() const override;
    std::string tenGoi() const override;
};

// ======================= Issue 2: QuyTacGiamGia =======================
class QuyTacGiamGia {
private:
    int tongUuDai;  // tổng ưu đãi tích lũy (VND), mặc định 0
public:
    static constexpr int UU_DAI_GIOI_THIEU = 50000;   // mỗi người dùng mã giới thiệu
    static constexpr int UU_DAI_SINH_VIEN  = 100000;  // ưu đãi sinh viên

    QuyTacGiamGia();
    int getTongUuDai() const { return tongUuDai; }
    void resetUuDai() { tongUuDai = 0; }

    // TĂNG (cộng dồn) ưu đãi cho chuGoi. Muốn tính lại từ đầu thì gọi resetUuDai() trước.
    void thayDoiUuDai(const GoiTap& chuGoi, const std::vector<const GoiTap*>& tatCa,
                      int uuDaiGioiHan = 0);

    // Trừ ưu đãi vào giá khi đăng kí / gia hạn; phần đã dùng bị trừ khỏi tổng.
    int apDung(int giaGoc);
};

// Chương trình con tính tổng doanh thu của phòng gym
long long tinhTongDoanhThu(const std::vector<const GoiTap*>& dsGoi, int uuDaiGioiHan = 0);

#endif

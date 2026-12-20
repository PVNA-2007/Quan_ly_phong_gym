#ifndef TV2_NGUYEN_NHU_QUYNH_H
#define TV2_NGUYEN_NHU_QUYNH_H

#include <iostream>
#include <string>
#include <vector>
#include <memory>

class Ngay {
private:
    int ngay, thang, nam;

public:
    Ngay();
    Ngay(int d, int m, int y);

    int getNgay() const;
    int getThang() const;
    int getNam() const;

    static bool laNamNhuan(int nam);
    static int soNgayTrongThang(int thang, int nam);
    static bool hopLe(int ngay, int thang, int nam);

    bool hopLe() const;
    Ngay congNgay(int soNgay) const;
    Ngay congThang(int soThang) const;
    int soThangTronDen(const Ngay& moc) const;

    std::string toString() const;

    bool operator==(const Ngay& other) const;
    bool operator!=(const Ngay& other) const;
    bool operator<(const Ngay& other) const;
    bool operator<=(const Ngay& other) const;
    bool operator>(const Ngay& other) const;
    bool operator>=(const Ngay& other) const;
};

// Nhap ngay theo dinh dang dd/mm/yyyy. Tra ve false neu du lieu khong hop le.
bool nhapNgay(std::istream& in, std::ostream& out,
              const std::string& loiNhac, Ngay& ketQua);

// Lop co so HoiVien la lop truu tuong.
class HoiVien {
protected:
    std::string maHoiVien;
    std::string hoTen;
    std::string soDienThoai;
    std::string tenGoi;
    Ngay ngayBatDau;
    Ngay ngayDangKy;
    Ngay ngayHetHan;

public:
    HoiVien(const std::string& ma, const std::string& ten,
            const std::string& sdt, const std::string& goi,
            const Ngay& batDau, const Ngay& dangKy,
            const Ngay& hetHan);

    virtual ~HoiVien();

    std::string getMaHoiVien() const;
    std::string getHoTen() const;
    std::string getSoDienThoai() const;
    std::string getTenGoi() const;
    Ngay getNgayBatDau() const;
    Ngay getNgayDangKy() const;
    Ngay getNgayHetHan() const;

    virtual std::string loaiHoiVien() const = 0;
    virtual std::string quyenLoi() const = 0;
    virtual void hienThi(std::ostream& out) const;
};

// HoiVienThuong ke thua HoiVien.
class HoiVienThuong : public HoiVien {
public:
    HoiVienThuong(const std::string& ma, const std::string& ten,
                  const std::string& sdt, const std::string& goi,
                  const Ngay& batDau, const Ngay& dangKy,
                  const Ngay& hetHan);

    std::string loaiHoiVien() const override;
    std::string quyenLoi() const override;
};

// HoiVienThanThiet ke thua HoiVienThuong.
class HoiVienThanThiet : public HoiVienThuong {
public:
    HoiVienThanThiet(const std::string& ma, const std::string& ten,
                     const std::string& sdt, const std::string& goi,
                     const Ngay& batDau, const Ngay& dangKy,
                     const Ngay& hetHan);

    std::string loaiHoiVien() const override;
    std::string quyenLoi() const override;
    void hienThi(std::ostream& out) const override;
};

// Ham tao dung lop hoi vien theo so thang tham gia da tich luy.
// Tu 12 thang tro len: HoiVienThanThiet; duoi 12 thang: HoiVienThuong.
std::unique_ptr<HoiVien> taoHoiVien(
    const std::string& ma, const std::string& ten,
    const std::string& sdt, const std::string& goi,
    const Ngay& ngayBatDau, const Ngay& ngayDangKy,
    const Ngay& ngayHetHan);

// Chuc nang TV2: dang ky hoi vien va goi.
// ngayHienTai do main.cpp cung cap; tenGoi/soThangGoi co the lay tu TV3.
bool dangKyHoiVien(std::vector<std::unique_ptr<HoiVien>>& danhSach,
                   std::istream& in, std::ostream& out,
                   const Ngay& ngayHienTai,
                   const std::string& tenGoi,
                   int soThangGoi);

#endif

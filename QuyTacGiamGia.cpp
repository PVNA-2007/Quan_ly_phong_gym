#include "QuyTacGiamGia.h"
using namespace std;

string GiamSinhVien::ten() const { return "Uu dai sinh vien"; }
int GiamSinhVien::tinhGiam(const NguCanhGia& nc) const {
    // khong ap dung cho goi theo buoi (gia 1 buoi thap hon muc giam)
    return (nc.laDangKy && nc.goi->getLaSinhVien() && nc.goi->tenGoi() != "Goi Theo Buoi")
               ? MUC_GIAM : 0;
}

string GiamThanThiet::ten() const { return "Hoi vien than thiet"; }
int GiamThanThiet::tinhGiam(const NguCanhGia& nc) const {
    return nc.laThanThiet ? nc.goi->giaGoi() / 100 * PHAN_TRAM : 0;
}

string GiamGioiThieu::ten() const { return "Gioi thieu ban"; }
int GiamGioiThieu::tinhGiam(const NguCanhGia& nc) const { return nc.tienThuong; }

string GiamGiaHanSom::ten() const { return "Gia han som"; }
int GiamGiaHanSom::tinhGiam(const NguCanhGia& nc) const {
    if (nc.laDangKy || nc.soNgayConHan < SO_NGAY_TOI_THIEU) return 0;
    return nc.goi->giaGoi() / 100 * PHAN_TRAM;
}

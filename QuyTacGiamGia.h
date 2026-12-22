#ifndef QUY_TAC_GIAM_GIA_H
#define QUY_TAC_GIAM_GIA_H

#include <iostream>
#include <string>
#include <vector>
#include "qltv_dkgt.h"

// Quản lí tổng ưu đãi của MỘT thành viên. Mỗi thành viên dùng một đối tượng riêng.
class QuyTacGiamGia {
private:
    int TongUuDai;  // tổng ưu đãi hiện có (VND)

public:
    static constexpr int UU_DAI_SINH_VIEN  = 100000;
    static constexpr int UU_DAI_GIOI_THIEU = 50000;   // cho mỗi người được giới thiệu

    QuyTacGiamGia();
    int getTongUuDai() const { return TongUuDai; }
    void resetUuDai() { TongUuDai = 0; }

    // +100000 nếu thành viên là sinh viên.
    void uuDaiSinhVien(const GoiTap& thanhVien);

    // Nhập tên, chọn đúng thành viên, rồi cộng ưu đãi giới thiệu.
    // Trả về thành viên đã chọn, hoặc nullptr nếu không tìm thấy / huỷ.
    const GoiTap* gioiThieu(const std::vector<const GoiTap*>& dsThanhVien,
                            std::istream& in = std::cin,
                            std::ostream& out = std::cout);

    // Phần tính toán của gioiThieu() (không nhập/xuất).
    // Trả về số hội viên có maGioiThieu trùng idUser.
    int congUuDaiGioiThieu(const std::string& idUser,
                           const std::vector<const GoiTap*>& dsThanhVien);

    // Ưu đãi theo đợt khuyến mãi (bỏ qua số <= 0).
    void uuDaiGioiHan(int soTien);

    // Trừ ưu đãi vào giá gói; phần đã dùng bị trừ khỏi TongUuDai.
    int apDung(int giaGoc);
};

#endif

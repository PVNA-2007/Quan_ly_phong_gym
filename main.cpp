#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "PhongGym.h"
#include "QuyTacGiamGia.h"
#include "nhap.h"
using namespace std;

namespace {

const int LOAI_THEO_BUOI = 4;
const int SO_THANG_GOI_BUOI = 3;   // hạn dùng của gói theo buổi

struct GiaoDich {
    Ngay ngay;
    string maHV, loai, tenGoi;
    int thanhTien;
};

struct ThongTinGoi {
    unique_ptr<GoiTap> goi;   // gói hiện tại (giữ mã giới thiệu, là sinh viên)
    QuyTacGiamGia uuDai;      // ưu đãi chưa dùng
    int soBuoiConLai = 0;     // chỉ dùng cho gói theo buổi
};

struct UngDung {
    PhongGym gym;
    map<string, ThongTinGoi> goiCua;   // khoá: mã hội viên
    vector<GiaoDich> giaoDich;
};

// ---------- HÀM HỖ TRỢ ----------
string catKhoangTrang(const string& s) {
    size_t dau = s.find_first_not_of(" \t\r");
    if (dau == string::npos) return "";
    return s.substr(dau, s.find_last_not_of(" \t\r") - dau + 1);
}

// PhongGym chỉ trả danh sách hội viên dạng const. Đối tượng PhongGym trong UngDung không phải
// const nên bỏ const ở đây là hợp lệ, giúp đăng ký / gia hạn làm việc trên danh sách thật
// mà không phải sửa PhongGym.
vector<unique_ptr<HoiVien>>& dsHoiVienSua(PhongGym& gym) {
    return const_cast<vector<unique_ptr<HoiVien>>&>(gym.dsHoiVien());
}

// Trả về "" (kèm thông báo) nếu để trống
string docMaHV() {
    string ma = catKhoangTrang(nhap::docChuoi(20, "Ma hoi vien: "));
    if (ma.empty()) cout << "Ma hoi vien khong duoc de trong.\n";
    return ma;
}

unique_ptr<GoiTap> taoGoi(int loai, const string& id, const string& ten,
                          const string& maGT, const Ngay& ngay, bool sv, int soBuoi) {
    switch (loai) {
        case 1:  return make_unique<GoiThang>(id, ten, maGT, ngay, sv);
        case 2:  return make_unique<GoiNam>(id, ten, maGT, ngay, sv);
        case 3:  return make_unique<GoiNamVIP>(id, ten, maGT, ngay, sv);
        default: return make_unique<GoiTheoBuoi>(id, ten, maGT, ngay, soBuoi, sv);
    }
}

int soThang(int loai) {
    if (loai == 1) return 1;
    if (loai == LOAI_THEO_BUOI) return SO_THANG_GOI_BUOI;
    return 12;
}

// Trả về 0 nếu người dùng muốn quay lại
int chonGoi(const Ngay& homNay, int& soBuoi) {
    cout << "\n";
    for (int i = 1; i <= 4; ++i) {
        auto g = taoGoi(i, "", "", "", homNay, false, 1);
        cout << i << ". " << left << setw(16) << g->tenGoi() << g->giaGoi()
             << (i == LOAI_THEO_BUOI ? " VND/buoi" : " VND") << "\n";
    }
    cout << "0. Quay lai\n";
    int loai = nhap::docSo<int>(0, 4, "Chon goi: ");
    soBuoi = 1;
    if (loai == LOAI_THEO_BUOI)
        soBuoi = nhap::docSo<int>(1, GoiTheoBuoi::SO_BUOI_TOI_DA, "So buoi: ");
    return loai;
}

// Trừ ưu đãi, thu tiền và ghi giao dịch
void thanhToan(UngDung& ud, const string& ma, const string& loai, const Ngay& ngay) {
    ThongTinGoi& t = ud.goiCua[ma];
    int giaGoc = t.goi->giaGoi();
    int thanhTien = t.uuDai.apDung(giaGoc);
    ud.giaoDich.push_back({ngay, ma, loai, t.goi->tenGoi(), thanhTien});
    cout << "Gia goc: " << giaGoc << " | Giam: " << giaGoc - thanhTien
         << " | Phai tra: " << thanhTien << " VND\n";
}

// ---------- CÁC CHỨC NĂNG ----------
void chucNangDangKy(UngDung& ud, const Ngay& homNay) {
    int soBuoi;
    int loai = chonGoi(homNay, soBuoi);
    if (loai == 0) return;

    bool sinhVien = nhap::docSo<int>(0, 1, "La sinh vien? (1 = co, 0 = khong): ") == 1;
    string maGT = catKhoangTrang(
        nhap::docChuoi(20, "Ma nguoi gioi thieu (Enter neu khong co): "));
    if (!maGT.empty() && !ud.gym.timHoiVien(maGT)) {
        cout << "Khong co hoi vien " << maGT << ", bo qua ma gioi thieu.\n";
        maGT.clear();
    }

    string tenGoi = taoGoi(loai, "", "", "", homNay, false, 1)->tenGoi();
    if (!dangKyHoiVien(dsHoiVienSua(ud.gym), cin, cout, homNay, tenGoi, soThang(loai)))
        return;

    const HoiVien& hv = *ud.gym.dsHoiVien().back();
    string ma = hv.getMaHoiVien();
    ThongTinGoi& t = ud.goiCua[ma];
    t.goi = taoGoi(loai, ma, hv.getHoTen(), maGT, homNay, sinhVien, soBuoi);
    t.soBuoiConLai = (loai == LOAI_THEO_BUOI) ? soBuoi : 0;
    t.uuDai.uuDaiSinhVien(*t.goi);   // ưu đãi sinh viên: một lần khi đăng ký
    thanhToan(ud, ma, "Dang ky", homNay);

    if (!maGT.empty()) {
        // Chỉ đếm hội viên mới nên người giới thiệu được cộng đúng một lần
        ud.goiCua[maGT].uuDai.congUuDaiGioiThieu(maGT, {t.goi.get()});
        cout << maGT << " duoc cong " << QuyTacGiamGia::UU_DAI_GIOI_THIEU
             << " VND uu dai, se tru khi gia han.\n";
    }
}

void chucNangGiaHan(UngDung& ud, const Ngay& homNay) {
    string ma = docMaHV();
    if (ma.empty()) return;

    unique_ptr<HoiVien>* o = nullptr;
    for (auto& hv : dsHoiVienSua(ud.gym))
        if (hv->getMaHoiVien() == ma) o = &hv;
    if (!o) {
        cout << "Khong tim thay hoi vien " << ma << ".\n";
        return;
    }

    const HoiVien& cu = **o;
    ThongTinGoi& t = ud.goiCua[ma];
    cout << cu.getHoTen() << " | " << cu.getTenGoi()
         << " | het han " << cu.getNgayHetHan().toString() << "\n";

    int soBuoi;
    int loai = chonGoi(homNay, soBuoi);
    if (loai == 0) return;

    bool cuTheoBuoi = cu.getTenGoi() == "Goi Theo Buoi";
    bool conDung = cu.getNgayHetHan() >= homNay && (!cuTheoBuoi || t.soBuoiConLai > 0);
    if (conDung && cuTheoBuoi != (loai == LOAI_THEO_BUOI)) {
        cout << "Goi cu con hieu luc, chua the doi giua goi theo buoi va goi theo thoi gian.\n";
        return;
    }

    Ngay moc = conDung ? cu.getNgayHetHan() : homNay;   // còn hạn thì cộng nối tiếp
    int buoiCu = conDung ? t.soBuoiConLai : 0;
    string maGT = t.goi->getMaGioiThieu();
    bool sinhVien = t.goi->getLaSinhVien();
    t.goi = taoGoi(loai, ma, cu.getHoTen(), maGT, homNay, sinhVien, soBuoi);
    t.soBuoiConLai = (loai == LOAI_THEO_BUOI) ? buoiCu + soBuoi : 0;

    // taoHoiVien tự xét lại hạng thường / thân thiết
    auto moi = taoHoiVien(ma, cu.getHoTen(), cu.getSoDienThoai(), t.goi->tenGoi(),
                          cu.getNgayBatDau(), homNay, moc.congThang(soThang(loai)));
    *o = move(moi);   // từ đây không dùng biến cu nữa
    thanhToan(ud, ma, "Gia han", homNay);
    cout << "Han moi: " << (*o)->getNgayHetHan().toString()
         << " | " << (*o)->loaiHoiVien() << "\n";
}

void chucNangVaoCong(UngDung& ud, const Ngay& homNay) {
    string ma = docMaHV();
    if (ma.empty()) return;

    const HoiVien* hv = ud.gym.timHoiVien(ma);
    if (!hv) {
        cout << "TU CHOI: khong tim thay hoi vien " << ma << ".\n";
        return;
    }
    if (hv->getNgayHetHan() < homNay) {
        cout << "TU CHOI: goi da het han ngay " << hv->getNgayHetHan().toString()
             << ". Vui long gia han.\n";
        return;
    }
    if (hv->getTenGoi() == "Goi Theo Buoi") {
        int& con = ud.goiCua[ma].soBuoiConLai;
        if (con <= 0) {
            cout << "TU CHOI: da het so buoi. Vui long gia han.\n";
            return;
        }
        --con;   // mỗi lượt vào cổng trừ một buổi
        cout << "So buoi con lai: " << con << "\n";
    }
    cout << "MOI VAO: " << hv->getHoTen() << " (" << hv->getTenGoi() << "), han con "
         << soNgayConLai(homNay, hv->getNgayHetHan()) << " ngay.\n";
}

void chucNangBaoCaoDoanhThu(const UngDung& ud) {
    if (ud.giaoDich.empty()) {
        cout << "Chua co giao dich nao.\n";
        return;
    }
    long long tong = 0;
    for (const GiaoDich& g : ud.giaoDich) {
        cout << g.ngay.toString() << " | " << g.maHV << " | " << g.loai << " | "
             << g.tenGoi << " | " << g.thanhTien << " VND\n";
        tong += g.thanhTien;
    }
    cout << "Tong doanh thu (" << ud.giaoDich.size() << " giao dich): " << tong << " VND\n";
}

void chucNangDatLich(UngDung& ud, const Ngay& homNay) {
    cout << "Danh sach HLV:\n";
    ud.gym.hlv().hienThiTatCa();

    string idUser = docMaHV();
    if (idUser.empty()) return;
    string idHLV = catKhoangTrang(nhap::docChuoi(20, "Ma HLV: "));
    if (idHLV.empty()) {
        cout << "Ma HLV khong duoc de trong.\n";
        return;
    }

    Ngay ngay;
    if (!nhapNgay(cin, cout, "Ngay tap (dd/mm/yyyy): ", ngay)) {
        cout << "Loi: ngay tap khong hop le, khong dat lich.\n";
        return;
    }
    if (ngay < homNay) {
        cout << "Loi: ngay tap da qua, khong dat lich.\n";
        return;
    }

    string loi = ud.gym.datLichHLV(idUser, idHLV, ngay);
    if (loi.empty()) cout << "Dat lich thanh cong.\n";
    else cout << "Loi: " << loi << "\n";
}

// ---------- KHỞI TẠO ----------
void khoiTao(UngDung& ud, const Ngay& homNay) {
    // Khai báo các loại gói để PhongGym tra quyền dùng HLV
    for (int i = 1; i <= 4; ++i) {
        auto g = taoGoi(i, "", "", "", homNay, false, 1);
        string ten = g->tenGoi();
        ud.gym.themGoi(ten, move(g));
    }
    // Menu chưa có chức năng thêm HLV nên khai báo sẵn
    ud.gym.themHLV(HuanLuyenVien("PT01", "Tran Van Minh", 30, "Chung chi PT", 90));
    ud.gym.themHLV(HuanLuyenVien("PT02", "Le Thi Hoa", 27, "", 85));
}

// Dữ liệu mẫu để thử (không tính vào doanh thu), có thể xoá
void napHoiVienMau(UngDung& ud, const Ngay& homNay) {
    auto them = [&](const string& ma, const string& ten, int loai, const Ngay& hetHan) {
        auto g = taoGoi(loai, ma, ten, "", homNay, false, 1);
        Ngay batDau = homNay.congThang(-1);
        ud.gym.themHoiVien(taoHoiVien(ma, ten, "0900000000", g->tenGoi(),
                                      batDau, batDau, hetHan));
        ud.goiCua[ma].goi = move(g);
    };
    them("HV01", "Nguyen Van A", 3, homNay.congThang(11));
    them("HV02", "Tran Thi B", 1, homNay.congNgay(2));
}

void hienThiMenu() {
    cout << "\n========== QUAN LY PHONG GYM ==========\n"
            "1. Dang ky hoi vien va goi\n"
            "2. Gia han\n"
            "3. Vao cong (kiem tra han)\n"
            "4. Dat lich huan luyen vien\n"
            "5. Bao cao doanh thu\n"
            "6. Hoi vien sap het han\n"
            "0. Thoat\n";
}

}  // namespace

int main() {
    UngDung ud;
    const Ngay homNay = ngayHeThong();
    khoiTao(ud, homNay);
    napHoiVienMau(ud, homNay);

    try {
        while (true) {
            hienThiMenu();
            int chon = nhap::docSo<int>("Chon chuc nang: ");
            switch (chon) {
                case 1: chucNangDangKy(ud, homNay); break;
                case 2: chucNangGiaHan(ud, homNay); break;
                case 3: chucNangVaoCong(ud, homNay); break;
                case 4: chucNangDatLich(ud, homNay); break;
                case 5: chucNangBaoCaoDoanhThu(ud); break;
                case 6: chucNangHoiVienSapHetHan(ud.gym, homNay); break;
                case 0: cout << "Tam biet!\n"; return 0;
                default:
                    cout << "Khong co chuc nang so " << chon << ". Vui long chon tu 0 den 6.\n";
            }
        }
    } catch (const exception& e) {   // ví dụ: luồng nhập bị đóng (Ctrl+Z / Ctrl+D)
        cerr << "\nLoi: " << e.what() << "\n";
        return 1;
    }
}

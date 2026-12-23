#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "PhongGym.h"
#include "QuyTacGiamGia.h"
#include "GoiFactory.h"
#include "nhap.h"
using namespace std;

namespace {

const int LOAI_THEO_BUOI = GoiFactory::THEO_BUOI;

struct GiaoDich {
    Ngay ngay;
    string maHV, loai, tenGoi;
    int thanhTien;
};

struct ThongTinGoi {
    unique_ptr<GoiTap> goi;   // gói hiện tại (giữ mã giới thiệu, là sinh viên)
    int tienThuong = 0;       // ưu đãi giới thiệu chưa dùng
    int soBuoiConLai = 0;     // chỉ dùng cho gói theo buổi
    Ngay ngayTruBuoi;          // ngày gần nhất đã trừ buổi (mặc định 01/01/2000)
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

// Trả về 0 nếu người dùng muốn quay lại
int chonGoi(const Ngay& homNay, int& soBuoi) {
    cout << "\n";
    for (int i = 1; i <= 4; ++i) {
        auto g = GoiFactory::tao(i, "", "", "", homNay);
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

// Áp dụng các quy tắc giảm giá, thu tiền và ghi giao dịch
void thanhToan(UngDung& ud, const string& ma, bool laDangKy, int soNgayConHan,
               const Ngay& ngay) {
    ThongTinGoi& t = ud.goiCua[ma];
    int giaGoc = t.goi->giaGoi();
    bool thanThiet = dynamic_cast<const HoiVienThanThiet*>(ud.gym.timHoiVien(ma)) != nullptr;
    NguCanhGia nc = {t.goi.get(), laDangKy, soNgayConHan, t.tienThuong, thanThiet};

    vector<unique_ptr<QuyTacGiamGia>> quyTac;
    quyTac.emplace_back(new GiamGiaHanSom());
    quyTac.emplace_back(new GiamSinhVien());
    quyTac.emplace_back(new GiamThanThiet());
    quyTac.emplace_back(new GiamGioiThieu());

    cout << "Gia goc: " << giaGoc << " VND\n";
    int tongGiam = 0;
    for (const auto& q : quyTac) {   // đa hình: mỗi quy tắc tự tính
        int giam = q->tinhGiam(nc);
        if (giam > 0) cout << "  - " << q->ten() << ": " << giam << " VND\n";
        tongGiam += giam;
    }
    // phần ưu đãi dùng chưa hết được để dành cho lần sau
    t.tienThuong = tongGiam > giaGoc ? tongGiam - giaGoc : 0;
    int thanhTien = tongGiam > giaGoc ? 0 : giaGoc - tongGiam;
    ud.giaoDich.push_back({ngay, ma, laDangKy ? "Dang ky" : "Gia han", t.goi->tenGoi(), thanhTien});
    cout << "Phai tra: " << thanhTien << " VND\n";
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

    string tenGoi = GoiFactory::tao(loai, "", "", "", homNay)->tenGoi();
    if (!dangKyHoiVien(dsHoiVienSua(ud.gym), cin, cout, homNay, tenGoi, GoiFactory::soThang(loai)))
        return;

    const HoiVien& hv = *ud.gym.dsHoiVien().back();
    string ma = hv.getMaHoiVien();
    ThongTinGoi& t = ud.goiCua[ma];
    t.goi = GoiFactory::tao(loai, ma, hv.getHoTen(), maGT, homNay, sinhVien, soBuoi);
    t.soBuoiConLai = (loai == LOAI_THEO_BUOI) ? soBuoi : 0;
    t.goi->xuat();   // đa hình: thông tin và quyền lợi của gói
    thanhToan(ud, ma, true, -1, homNay);

    if (!maGT.empty()) {
        ud.goiCua[maGT].tienThuong += GiamGioiThieu::THUONG_MOI_NGUOI;
        cout << maGT << " duoc cong " << GiamGioiThieu::THUONG_MOI_NGUOI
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
    // còn hạn mà đổi loại gói sẽ làm sai quyền lợi của thời gian đã trả tiền
    if (conDung && GoiFactory::tao(loai, "", "", "", homNay)->tenGoi() != cu.getTenGoi()) {
        cout << "Goi cu con hieu luc, chi duoc gia han cung loai goi.\n";
        return;
    }

    Ngay moc = conDung ? cu.getNgayHetHan() : homNay;   // còn hạn thì cộng nối tiếp
    int buoiCu = conDung ? t.soBuoiConLai : 0;
    int soNgayConHan = conDung ? soNgayConLai(homNay, cu.getNgayHetHan()) : -1;
    string maGT = t.goi->getMaGioiThieu();
    bool sinhVien = t.goi->getLaSinhVien();
    t.goi = GoiFactory::tao(loai, ma, cu.getHoTen(), maGT, homNay, sinhVien, soBuoi);
    t.soBuoiConLai = (loai == LOAI_THEO_BUOI) ? buoiCu + soBuoi : 0;

    // taoHoiVien tự xét lại hạng thường / thân thiết
    auto moi = taoHoiVien(ma, cu.getHoTen(), cu.getSoDienThoai(), t.goi->tenGoi(),
                          cu.getNgayBatDau(), homNay, moc.congThang(GoiFactory::soThang(loai)));
    *o = move(moi);   // từ đây không dùng biến cu nữa
    t.goi->xuat();
    thanhToan(ud, ma, false, soNgayConHan, homNay);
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
    const char* const dsDichVu[] = {DichVu::PHONG_TAP, DichVu::CARDIO, DichVu::TA,
                                    DichVu::XONG_HOI, DichVu::HLV, DichVu::TU_DO};
    for (int i = 0; i < 6; ++i) cout << i + 1 << ". " << dsDichVu[i] << "\n";
    cout << "0. Quay lai\n";
    int chon = nhap::docSo<int>(0, 6, "Chon dich vu muon dung: ");
    if (chon == 0) return;
    const char* dichVu = dsDichVu[chon - 1];
    if (!ud.goiCua[ma].goi->choPhepDungDichVu(dichVu)) {
        cout << "TU CHOI: " << hv->getTenGoi() << " khong duoc dung dich vu " << dichVu << ".\n";
        return;
    }
    if (hv->getTenGoi() == "Goi Theo Buoi") {
        ThongTinGoi& t = ud.goiCua[ma];
        if (t.ngayTruBuoi != homNay) {   // mỗi ngày chỉ trừ một buổi
            if (t.soBuoiConLai <= 0) {
                cout << "TU CHOI: da het so buoi. Vui long gia han.\n";
                return;
            }
            --t.soBuoiConLai;
            t.ngayTruBuoi = homNay;
        }
        cout << "So buoi con lai: " << t.soBuoiConLai << "\n";
    }
    cout << "MOI VAO: " << hv->getHoTen() << " (" << hv->getTenGoi() << "), han con "
         << soNgayConLai(homNay, hv->getNgayHetHan()) << " ngay. Dich vu: " << dichVu << ".\n";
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
        auto g = GoiFactory::tao(i, "", "", "", homNay);
        string ten = g->tenGoi();
        ud.gym.themGoi(ten, move(g));
    }
    // Menu chưa có chức năng thêm HLV nên khai báo sẵn
    ud.gym.themHLV(HuanLuyenVien("PT01", "Tran Van Minh", 30, "Chung chi PT", 90));
    ud.gym.themHLV(HuanLuyenVien("PT02", "Le Thi Hoa", 27, "", 85));
}

// Dữ liệu mẫu để thử (không tính vào doanh thu), có thể xoá
void napHoiVienMau(UngDung& ud, const Ngay& homNay) {
    auto them = [&](const string& ma, const string& ten, int loai, const Ngay& hetHan, int soThangDaThamGia) {
        auto g = GoiFactory::tao(loai, ma, ten, "", homNay, false, 1);
        Ngay batDau = homNay.congThang(-soThangDaThamGia);
        ud.gym.themHoiVien(taoHoiVien(ma, ten, "0900000000", g->tenGoi(),
                                      batDau, homNay, hetHan));
        ud.goiCua[ma].goi = move(g);
    };
    them("HV01", "Nguyen Van A", 3, homNay.congThang(11), 1);
    them("HV02", "Tran Thi B", 1, homNay.congNgay(2), 1);
    them("HV10", "Pham Van C", 2, homNay.congThang(2), 24);   // hoi vien than thiet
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

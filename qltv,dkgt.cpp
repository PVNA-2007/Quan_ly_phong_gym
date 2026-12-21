#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <memory>
#include <stdexcept>
#include <utility>
#include <set>
using namespace std;

// ======================= Lớp Ngay =======================
class Ngay {
private:
    int ngay, thang, nam;

    static bool namNhuan(int y) { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }
    static int soNgayTrongThang(int m, int y) {
        static const int n[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return (m == 2 && namNhuan(y)) ? 29 : n[m - 1];
    }
public:
    Ngay(int d = 1, int m = 1, int y = 2026) : ngay(d), thang(m), nam(y) {
        if (y < 1 || m < 1 || m > 12 || d < 1 || d > soNgayTrongThang(m, y))
            throw invalid_argument("Ngay thang nam khong hop le");
    }
    void xuat() const {
        cout << setfill('0') << setw(2) << ngay << "/" << setw(2) << thang
             << "/" << nam << setfill(' ');
    }
};

// ======================= Issue 1: GoiTap =======================
class GoiTap {
protected:
    string idUser;
    string tenNguoiDangKi;
    string maGioiThieu;   // id của người dùng khác (rỗng nếu không có)
    Ngay ngayDangKi;
    bool laSinhVien;      // phục vụ ưu đãi sinh viên ở issue 2
public:
    GoiTap(string id, string ten, string maGT, Ngay ngay, bool sv = false)
        : idUser(move(id)), tenNguoiDangKi(move(ten)), maGioiThieu(move(maGT)),
          ngayDangKi(ngay), laSinhVien(sv) {}
    virtual ~GoiTap() = default;

    virtual int giaGoi() const = 0;
    virtual string quyenLoi() const = 0;
    virtual string choPhepDungDichVu() const = 0;
    virtual string tenGoi() const = 0;

    const string& getIdUser() const { return idUser; }
    const string& getMaGioiThieu() const { return maGioiThieu; }
    bool getLaSinhVien() const { return laSinhVien; }

    void xuat() const {
        cout << "[" << tenGoi() << "] ID: " << idUser
             << " | Ten: " << tenNguoiDangKi
             << " | Ma gioi thieu: " << (maGioiThieu.empty() ? "(khong)" : maGioiThieu)
             << " | Ngay DK: ";
        ngayDangKi.xuat();
        cout << "\n   Gia goi   : " << giaGoi() << " VND"
             << "\n   Quyen loi : " << quyenLoi()
             << "\n   Dich vu   : " << choPhepDungDichVu() << "\n";
    }
};

// ---------- Nhánh 1: GoiTap -> GoiThang -> GoiNam -> GoiNamVIP ----------
class GoiThang : public GoiTap {
public:
    using GoiTap::GoiTap;
    int giaGoi() const override { return 500000; }
    string quyenLoi() const override { return "Tap gym khong gioi han trong 1 thang"; }
    string choPhepDungDichVu() const override { return "Phong tap, may cardio, ta"; }
    string tenGoi() const override { return "Goi Thang"; }
};

class GoiNam : public GoiThang {
public:
    using GoiThang::GoiThang;
    int giaGoi() const override { return 5000000; }
    string quyenLoi() const override { return "Tap gym khong gioi han trong 12 thang, giam gia so voi mua le"; }
    string choPhepDungDichVu() const override { return "Phong tap, may cardio, ta, phong xong hoi"; }
    string tenGoi() const override { return "Goi Nam"; }
};

class GoiNamVIP : public GoiNam {
public:
    using GoiNam::GoiNam;
    int giaGoi() const override { return 9000000; }
    string quyenLoi() const override {
        return GoiNam::quyenLoi() + ", HLV rieng va tu do rieng";
    }
    string choPhepDungDichVu() const override {
        return GoiNam::choPhepDungDichVu() + ", HLV rieng, tu do rieng";
    }
    string tenGoi() const override { return "Goi Nam VIP"; }
};

// ---------- Nhánh 2: GoiTap -> GoiTheoBuoi ----------
class GoiTheoBuoi : public GoiTap {
private:
    int soBuoi;
public:
    static constexpr int GIA_MOI_BUOI = 60000;
    static constexpr int SO_BUOI_TOI_DA = 1000;  // tránh tràn số int

    GoiTheoBuoi(string id, string ten, string maGT, Ngay ngay, int soBuoi, bool sv = false)
        : GoiTap(move(id), move(ten), move(maGT), ngay, sv), soBuoi(soBuoi) {
        if (soBuoi <= 0 || soBuoi > SO_BUOI_TOI_DA)
            throw invalid_argument("So buoi phai trong khoang 1.." + to_string(SO_BUOI_TOI_DA));
    }
    int giaGoi() const override { return GIA_MOI_BUOI * soBuoi; }
    string quyenLoi() const override { return "Tap theo tung buoi (" + to_string(soBuoi) + " buoi)"; }
    string choPhepDungDichVu() const override { return "Phong tap, may cardio"; }
    string tenGoi() const override { return "Goi Theo Buoi"; }
};

// ======================= Issue 2: QuyTacGiamGia =======================
class QuyTacGiamGia {
private:
    int tongUuDai;  // tổng ưu đãi tích lũy (VND), mặc định 0
public:
    static constexpr int UU_DAI_GIOI_THIEU = 50000;   // mỗi người dùng mã giới thiệu
    static constexpr int UU_DAI_SINH_VIEN  = 100000;  // ưu đãi sinh viên

    QuyTacGiamGia() : tongUuDai(0) {}
    int getTongUuDai() const { return tongUuDai; }
    void resetUuDai() { tongUuDai = 0; }

    // TĂNG (cộng dồn) ưu đãi cho `chuGoi`. Gọi nhiều lần sẽ cộng thêm nhiều lần,
    // muốn tính lại từ đầu thì gọi resetUuDai() trước.
    void thayDoiUuDai(const GoiTap& chuGoi, const vector<const GoiTap*>& tatCa,
                      int uuDaiGioiHan = 0) {
        for (const GoiTap* p : tatCa) {
            if (!p) continue;
            if (p->getIdUser() != chuGoi.getIdUser() &&
                p->getMaGioiThieu() == chuGoi.getIdUser()) {
                tongUuDai += UU_DAI_GIOI_THIEU;
            }
        }
        if (chuGoi.getLaSinhVien()) tongUuDai += UU_DAI_SINH_VIEN;
        if (uuDaiGioiHan > 0) tongUuDai += uuDaiGioiHan;
    }

    // Trừ ưu đãi vào giá khi đăng kí / gia hạn; phần đã dùng bị trừ khỏi tổng.
    int apDung(int giaGoc) {
        if (giaGoc <= 0) return 0;
        int giam = (tongUuDai < giaGoc) ? tongUuDai : giaGoc;
        tongUuDai -= giam;
        return giaGoc - giam;
    }
};

// ---------- Chương trình con tính tổng doanh thu ----------
// Mỗi lần gọi tạo quy tắc giảm giá mới cho từng người dùng nên kết quả luôn nhất quán.
long long tinhTongDoanhThu(const vector<const GoiTap*>& dsGoi, int uuDaiGioiHan = 0) {
    set<string> daCo;
    for (const GoiTap* g : dsGoi) {
        if (!g) continue;
        if (!daCo.insert(g->getIdUser()).second)
            throw invalid_argument("Trung idUser: " + g->getIdUser());
    }

    long long tong = 0;
    for (const GoiTap* g : dsGoi) {
        if (!g) continue;
        QuyTacGiamGia quyTac;
        quyTac.thayDoiUuDai(*g, dsGoi, uuDaiGioiHan);
        tong += quyTac.apDung(g->giaGoi());
    }
    return tong;
}

// ======================= main =======================
int main() {
    try {
        vector<unique_ptr<GoiTap>> ds;
        ds.push_back(make_unique<GoiThang>("U001", "Nguyen Van A", "", Ngay(1, 12, 2026), true));
        ds.push_back(make_unique<GoiNam>("U002", "Tran Thi B", "U001", Ngay(5, 12, 2026)));
        ds.push_back(make_unique<GoiNamVIP>("U003", "Le Van C", "U001", Ngay(10, 12, 2026)));
        ds.push_back(make_unique<GoiTheoBuoi>("U004", "Pham Thi D", "U002", Ngay(15, 12, 2026), 10, true));

        cout << "=== DANH SACH GOI TAP ===\n";
        vector<const GoiTap*> dsView;
        dsView.reserve(ds.size());
        for (const auto& g : ds) {
            g->xuat();
            cout << "\n";
            dsView.push_back(g.get());
        }

        long long doanhThu = tinhTongDoanhThu(dsView, 20000);
        cout << "=== TONG DOANH THU (sau giam gia): " << doanhThu << " VND ===\n";

        // Kiểm tra ngày không hợp lệ
        try { Ngay x(31, 2, 2026); } catch (const exception& e) { cout << "Test ngay sai: " << e.what() << "\n"; }
    } catch (const exception& e) {
        cerr << "Loi: " << e.what() << "\n";
        return 1;
    }
    return 0;
}

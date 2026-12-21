#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

// ======================= Lớp Ngay =======================
class Ngay {
private:
    int ngay, thang, nam;
public:
    Ngay(int d = 1, int m = 1, int y = 2026) : ngay(d), thang(m), nam(y) {}
    void xuat() const {
        cout << setfill('0') << setw(2) << ngay << "/" << setw(2) << thang
             << "/" << nam << setfill(' ');
    }
};

// ======================= Issue 1: GoiTap =======================
// Lớp cơ sở trừu tượng: giaGoi, quyenLoi, choPhepDungDichVu là hàm ảo thuần túy
class GoiTap {
protected:
    string idUser;
    string tenNguoiDangKi;
    string maGioiThieu;   // id của người dùng khác (rỗng nếu không có)
    Ngay ngayDangKi;
    bool laSinhVien;      // phục vụ ưu đãi sinh viên ở issue 2
public:
    GoiTap(string id, string ten, string maGT, Ngay ngay, bool sv = false)
        : idUser(id), tenNguoiDangKi(ten), maGioiThieu(maGT),
          ngayDangKi(ngay), laSinhVien(sv) {}
    virtual ~GoiTap() {}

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
    GoiTheoBuoi(string id, string ten, string maGT, Ngay ngay, int soBuoi, bool sv = false)
        : GoiTap(id, ten, maGT, ngay, sv), soBuoi(soBuoi) {}
    int giaGoi() const override { return 60000 * soBuoi; }
    string quyenLoi() const override { return "Tap theo tung buoi (" + to_string(soBuoi) + " buoi)"; }
    string choPhepDungDichVu() const override { return "Phong tap, may cardio"; }
    string tenGoi() const override { return "Goi Theo Buoi"; }
};

// ======================= Issue 2: QuyTacGiamGia =======================
class QuyTacGiamGia {
private:
    int tongUuDai;  // tổng ưu đãi tích lũy (VND), mặc định 0
public:
    static const int UU_DAI_GIOI_THIEU = 50000;   // mỗi người dùng mã giới thiệu
    static const int UU_DAI_SINH_VIEN  = 100000;  // ưu đãi sinh viên

    QuyTacGiamGia() : tongUuDai(0) {}
    int getTongUuDai() const { return tongUuDai; }

    // Tăng ưu đãi cho `chuGoi` dựa trên danh sách tất cả người dùng:
    //  - mỗi người khác đăng kí bằng mã giới thiệu của chuGoi: +50.000
    //  - chuGoi là sinh viên: +100.000
    //  - ưu đãi giới hạn (khuyến mãi theo đợt): +uuDaiGioiHan (nếu có)
    void thayDoiUuDai(const GoiTap& chuGoi, const vector<GoiTap*>& tatCa,
                      int uuDaiGioiHan = 0) {
        for (const GoiTap* p : tatCa)
            if (p->getIdUser() != chuGoi.getIdUser() &&
                p->getMaGioiThieu() == chuGoi.getIdUser())
                tongUuDai += UU_DAI_GIOI_THIEU;
        if (chuGoi.getLaSinhVien()) tongUuDai += UU_DAI_SINH_VIEN;
        if (uuDaiGioiHan > 0) tongUuDai += uuDaiGioiHan;
    }

    // Trừ ưu đãi vào giá khi đăng kí / gia hạn. Phần ưu đãi đã dùng bị trừ khỏi tổng.
    int apDung(int giaGoc) {
        int giam = (tongUuDai < giaGoc) ? tongUuDai : giaGoc;  // không giảm quá giá gốc
        tongUuDai -= giam;
        return giaGoc - giam;
    }
};

// ---------- Chương trình con tính tổng doanh thu ----------
// dsGoi[i] đi cùng quyTac[i] (quy tắc giảm giá của người dùng thứ i)
long long tinhTongDoanhThu(const vector<GoiTap*>& dsGoi, vector<QuyTacGiamGia>& quyTac,
                           int uuDaiGioiHan = 0) {
    long long tong = 0;
    for (size_t i = 0; i < dsGoi.size(); ++i) {
        quyTac[i].thayDoiUuDai(*dsGoi[i], dsGoi, uuDaiGioiHan);
        tong += quyTac[i].apDung(dsGoi[i]->giaGoi());
    }
    return tong;
}

// ======================= main =======================
int main() {
    vector<GoiTap*> ds;
    ds.push_back(new GoiThang("U001", "Nguyen Van A", "", Ngay(1, 12, 2026), true));
    ds.push_back(new GoiNam("U002", "Tran Thi B", "U001", Ngay(5, 12, 2026)));
    ds.push_back(new GoiNamVIP("U003", "Le Van C", "U001", Ngay(10, 12, 2026)));
    ds.push_back(new GoiTheoBuoi("U004", "Pham Thi D", "U002", Ngay(15, 12, 2026), 10, true));

    cout << "=== DANH SACH GOI TAP ===\n";
    for (const GoiTap* g : ds) { g->xuat(); cout << "\n"; }

    vector<QuyTacGiamGia> quyTac(ds.size());
    long long doanhThu = tinhTongDoanhThu(ds, quyTac, 20000);

    cout << "=== TONG DOANH THU (sau giam gia): " << doanhThu << " VND ===\n";

    for (GoiTap* g : ds) delete g;
    return 0;
}

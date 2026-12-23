#include "PhongGym.h"
#include "nhap.h"
#include <ctime>
#include <iomanip>
#include <iostream>
#include <utility>           //  docChuoi
using namespace std;

// ---------- LOP HUAN LUYEN VIEN ----------
HuanLuyenVien::HuanLuyenVien(const string& idHLV, const string& ten, int tuoi,
                             const string& trinhDo, double tiLeThanhCong)
    : idHLV_(idHLV), ten_(ten), tuoi_(tuoi),
      trinhDo_(trinhDo), tiLeThanhCong_(tiLeThanhCong) {}

string HuanLuyenVien::getIDHLV() const { return idHLV_; }
string HuanLuyenVien::getTen() const { return ten_; }
int HuanLuyenVien::getTuoi() const { return tuoi_; }
string HuanLuyenVien::getTrinhDo() const { return trinhDo_; }
double HuanLuyenVien::getTiLeThanhCong() const { return tiLeThanhCong_; }

void HuanLuyenVien::hienThi() const {
    cout << idHLV_ << " - " << ten_ << ", " << tuoi_ << " tuoi, trinh do: ";
    if (trinhDo_.empty()) cout << "khong co";
    else cout << trinhDo_;
    cout << ", ti le thanh cong: " << tiLeThanhCong_ << "%\n";
}

// ---------- LOP LICH TAP ----------
LichTap::LichTap(const string& idHLV, const string& idUser, const Ngay& ngayTap)
    : idHLV_(idHLV), idUser_(idUser), ngayTap_(ngayTap) {}

string LichTap::getIDHLV() const { return idHLV_; }
string LichTap::getIDUser() const { return idUser_; }
Ngay LichTap::getNgayTap() const { return ngayTap_; }

void LichTap::hienThi() const {
    cout << ngayTap_.toString() << ": hoi vien " << idUser_
         << " tap voi HLV " << idHLV_ << "\n";
}

// ---------- LOP TRO GIUP: QUAN LY HLV ----------
bool QuanLyHLV::them(const HuanLuyenVien& hlv) {
    if (tim(hlv.getIDHLV()) != nullptr) return false;
    ds_.push_back(hlv);
    return true;
}

const HuanLuyenVien* QuanLyHLV::tim(const string& idHLV) const {
    for (int i = 0; i < (int)ds_.size(); i++) {
        if (ds_[i].getIDHLV() == idHLV) return &ds_[i];
    }
    return nullptr;
}

int QuanLyHLV::soLuong() const { return (int)ds_.size(); }

void QuanLyHLV::hienThiTatCa() const {
    for (int i = 0; i < (int)ds_.size(); i++) ds_[i].hienThi();
}

// ---------- LOP TRO GIUP: QUAN LY LICH TAP ----------
void QuanLyLichTap::them(const LichTap& lich) { ds_.push_back(lich); }

int QuanLyLichTap::soLuong() const { return (int)ds_.size(); }

bool QuanLyLichTap::hlvCoLich(const string& idHLV, const Ngay& ngay) const {
    for (int i = 0; i < (int)ds_.size(); i++) {
        if (ds_[i].getIDHLV() == idHLV && ds_[i].getNgayTap() == ngay) return true;
    }
    return false;
}

bool QuanLyLichTap::userCoLich(const string& idUser, const Ngay& ngay) const {
    for (int i = 0; i < (int)ds_.size(); i++) {
        if (ds_[i].getIDUser() == idUser && ds_[i].getNgayTap() == ngay) return true;
    }
    return false;
}

int QuanLyLichTap::demLichCuaHLV(const string& idHLV) const {
    int dem = 0;
    for (int i = 0; i < (int)ds_.size(); i++)
        if (ds_[i].getIDHLV() == idHLV) dem++;
    return dem;
}

int QuanLyLichTap::demLichCuaUser(const string& idUser) const {
    int dem = 0;
    for (int i = 0; i < (int)ds_.size(); i++)
        if (ds_[i].getIDUser() == idUser) dem++;
    return dem;
}

// ---------- CAC HAM KIEM TRA NGOAI ----------
string kiemTraThongTinHLV(const string& idHLV, const string& ten, int tuoi, double tiLeThanhCong) {
    if (idHLV.empty()) return "IDHLV khong duoc de trong";
    if (ten.empty()) return "Ten HLV khong duoc de trong";
    if (tuoi < 18 || tuoi > 70) return "Tuoi HLV phai tu 18 den 70";
    if (tiLeThanhCong < 0 || tiLeThanhCong > 100) return "Ti le thanh cong phai tu 0 den 100";
    return "";
}

string kiemTraHLVTonTai(const QuanLyHLV& ql, const string& idHLV) {
    if (ql.tim(idHLV) == nullptr) return "Khong tim thay HLV " + idHLV;
    return "";
}

string kiemTraGoiConHan(const HoiVien& hv, const Ngay& ngayTap) {
    if (hv.getNgayHetHan() < ngayTap)
        return "Goi tap da het han ngay " + hv.getNgayHetHan().toString();
    return "";
}

string kiemTraGoiCoHLV(const GoiTap* goi, const string& tenGoi) {
    if (goi == nullptr) return "Khong tim thay thong tin goi '" + tenGoi + "'";
    // Moi loai goi tu tra loi (ham ao), khong can if kiem tra loai goi
    if (goi->choPhepDungDichVu().find("HLV") == std::string::npos)
        return "Goi '" + tenGoi + "' khong co huan luyen vien ca nhan";
    return "";
}

string kiemTraTrungLich(const QuanLyLichTap& ql, const LichTap& lichMoi) {
    if (ql.hlvCoLich(lichMoi.getIDHLV(), lichMoi.getNgayTap()))
        return "HLV " + lichMoi.getIDHLV() + " da co lich ngay " + lichMoi.getNgayTap().toString();
    if (ql.userCoLich(lichMoi.getIDUser(), lichMoi.getNgayTap()))
        return "Hoi vien " + lichMoi.getIDUser() + " da co lich ngay " + lichMoi.getNgayTap().toString();
    return "";
}

int soNgayConLai(const Ngay& homNay, const Ngay& ngayHetHan) {
    if (ngayHetHan < homNay) return -1;
    int dem = 0;
    Ngay ngay = homNay;
    while (ngay < ngayHetHan) {
        ngay = ngay.congNgay(1);   // Ngay tu xu ly qua thang, nam, nam nhuan
        dem++;
    }
    return dem;
}

vector<const HoiVien*> lapDanhSachSapHetHan(
    const vector<unique_ptr<HoiVien>>& dsHoiVien, const Ngay& homNay, int soNgay) {
    vector<const HoiVien*> kq;
    if (soNgay < 0) return kq;

    Ngay gioiHan = homNay.congNgay(soNgay);   // ngay cuoi cua khung canh bao
    for (int i = 0; i < (int)dsHoiVien.size(); i++) {
        Ngay het = dsHoiVien[i]->getNgayHetHan();
        if (homNay <= het && het <= gioiHan) kq.push_back(dsHoiVien[i].get());
    }

    // Sap xep tang dan theo ngay het han (sap xep noi bot)
    for (int i = 0; i < (int)kq.size() - 1; i++) {
        for (int j = 0; j < (int)kq.size() - 1 - i; j++) {
            if (kq[j + 1]->getNgayHetHan() < kq[j]->getNgayHetHan()) swap(kq[j], kq[j + 1]);
        }
    }
    return kq;
}

// ---------- LOP PHONG GYM (QUAN LY CHINH) ----------
bool PhongGym::themHoiVien(unique_ptr<HoiVien> hv) {
    if (hv == nullptr) return false;
    if (timHoiVien(hv->getMaHoiVien()) != nullptr) return false;
    dsHoiVien_.push_back(move(hv));       // chuyen quyen so huu vao danh sach
    return true;
}

bool PhongGym::themGoi(const string& tenGoi, unique_ptr<GoiTap> goi) {
    if (goi == nullptr || tenGoi.empty()) return false;
    if (timGoi(tenGoi) != nullptr) return false;
    GoiDangKy g;
    g.tenGoi = tenGoi;
    g.goi = move(goi);
    dsGoi_.push_back(move(g));
    return true;
}

bool PhongGym::themHLV(const HuanLuyenVien& hlv) { return qlHLV_.them(hlv); }

const HoiVien* PhongGym::timHoiVien(const string& idUser) const {
    for (int i = 0; i < (int)dsHoiVien_.size(); i++) {
        if (dsHoiVien_[i]->getMaHoiVien() == idUser) return dsHoiVien_[i].get();
    }
    return nullptr;
}

const GoiTap* PhongGym::timGoi(const string& tenGoi) const {
    for (int i = 0; i < (int)dsGoi_.size(); i++) {
        if (dsGoi_[i].tenGoi == tenGoi) return dsGoi_[i].goi.get();
    }
    return nullptr;
}

const vector<unique_ptr<HoiVien>>& PhongGym::dsHoiVien() const { return dsHoiVien_; }
const QuanLyHLV& PhongGym::hlv() const { return qlHLV_; }
const QuanLyLichTap& PhongGym::lich() const { return qlLich_; }

string PhongGym::datLichHLV(const string& idUser, const string& idHLV, const Ngay& ngayTap) {
    // Buoc 1: hoi vien co ton tai khong
    const HoiVien* hv = timHoiVien(idUser);
    if (hv == nullptr) return "Khong tim thay hoi vien " + idUser;

    // Buoc 2: HLV co ton tai khong
    string loi = kiemTraHLVTonTai(qlHLV_, idHLV);
    if (!loi.empty()) return loi;

    // Buoc 3: goi tap con han vao ngay tap khong
    loi = kiemTraGoiConHan(*hv, ngayTap);
    if (!loi.empty()) return loi;

    // Buoc 4: goi co cho phep dung HLV khong
    loi = kiemTraGoiCoHLV(timGoi(hv->getTenGoi()), hv->getTenGoi());
    if (!loi.empty()) return loi;

    // Buoc 5: co trung lich khong
    LichTap lichMoi(idHLV, idUser, ngayTap);
    loi = kiemTraTrungLich(qlLich_, lichMoi);
    if (!loi.empty()) return loi;

    // Tat ca deu qua -> moi luu lich
    qlLich_.them(lichMoi);
    return "";
}

vector<const HoiVien*> PhongGym::danhSachSapHetHan(const Ngay& homNay) const {
    return lapDanhSachSapHetHan(dsHoiVien_, homNay, SO_NGAY_CANH_BAO);
}

// ---------- CHUC NANG: DAT LICH HLV VA HOI VIEN SAP HET HAN ----------
Ngay ngayHeThong() {
    time_t t = time(nullptr);
    tm* p = localtime(&t);
    return Ngay(p->tm_mday, p->tm_mon + 1, p->tm_year + 1900);
}

// Menu 4: Dat lich huan luyen vien
void chucNangDatLichHLV(PhongGym& gym) {
    cout << "Danh sach HLV:\n";
    gym.hlv().hienThiTatCa();

    string idUser = nhap::docChuoi(12,"Ma hoi vien (IDUSER): ");
    string idHLV = nhap::docChuoi(12,"Ma HLV (IDHLV): ");

    Ngay ngay;
    // nhapNgay tu bao loi neu sai dinh dang hoac ngay khong ton tai (vd 30/02)
    if (!nhapNgay(cin, cout, "Ngay tap (dd/mm/yyyy): ", ngay)) {
        cout << "Loi: ngay tap khong hop le, khong dat lich.\n";
        return;
    }

    string loi = gym.datLichHLV(idUser, idHLV, ngay);
    if (loi.empty()) cout << "Dat lich thanh cong.\n";
    else cout << "Loi: " << loi << "\n";
}

// Menu 6: Hoi vien sap het han (3 ngay)
void chucNangHoiVienSapHetHan(const PhongGym& gym, const Ngay& homNay) {
    vector<const HoiVien*> ds = gym.danhSachSapHetHan(homNay);
    if (ds.empty()) {
        cout << "Khong co hoi vien nao het han trong " << SO_NGAY_CANH_BAO << " ngay toi.\n";
        return;
    }
    cout << "Hoi vien het han trong " << SO_NGAY_CANH_BAO << " ngay toi:\n";
    cout << left << setw(10) << "Ma" << setw(24) << "Ho ten"
         << setw(14) << "Het han" << "Con lai\n";
    for (int i = 0; i < (int)ds.size(); i++) {
        cout << left << setw(10) << ds[i]->getMaHoiVien()
             << setw(24) << ds[i]->getHoTen()
             << setw(14) << ds[i]->getNgayHetHan().toString()
             << soNgayConLai(homNay, ds[i]->getNgayHetHan()) << " ngay\n";
    }
}

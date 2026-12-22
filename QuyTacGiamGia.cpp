#include "QuyTacGiamGia.h"
#include <cctype>
#include <sstream>
using namespace std;

namespace {
// Bỏ khoảng trắng thừa và không phân biệt hoa/thường khi so sánh tên.
string chuanHoa(const string& s) {
    istringstream iss(s);
    string tu, kq;
    while (iss >> tu) {
        for (char& c : tu)
            c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
        if (!kq.empty()) kq += ' ';
        kq += tu;
    }
    return kq;
}
}

QuyTacGiamGia::QuyTacGiamGia() : TongUuDai(0) {}

void QuyTacGiamGia::uuDaiSinhVien(const GoiTap& thanhVien) {
    if (thanhVien.getLaSinhVien()) TongUuDai += UU_DAI_SINH_VIEN;
}

const GoiTap* QuyTacGiamGia::gioiThieu(const vector<const GoiTap*>& dsThanhVien,
                                       istream& in, ostream& out) {
    string ten;
    out << "Nhap ten thanh vien: ";
    if (!getline(in >> ws, ten)) return nullptr;

    // Tìm tất cả thành viên trùng tên
    vector<const GoiTap*> trung;
    for (const GoiTap* p : dsThanhVien) {
        if (p && chuanHoa(p->getTenNguoiDangKi()) == chuanHoa(ten))
            trung.push_back(p);
    }

    if (trung.empty()) {
        out << "Khong tim thay thanh vien \"" << ten << "\".\n";
        return nullptr;
    }

    const GoiTap* chon = trung.front();

    if (trung.size() > 1) {
        out << "Co " << trung.size() << " thanh vien trung ten:\n";
        for (size_t i = 0; i < trung.size(); ++i) {
            out << i + 1 << ". ";
            trung[i]->xuat();
        }

        size_t stt = 0;
        while (true) {
            out << "Chon so thu tu (0 de huy): ";
            string dong;
            if (!getline(in, dong)) return nullptr;

            istringstream iss(dong);
            int so;
            char du;
            if (iss >> so && !(iss >> du) && so >= 0 &&
                static_cast<size_t>(so) <= trung.size()) {
                stt = static_cast<size_t>(so);
                break;
            }
            out << "Lua chon khong hop le, nhap lai.\n";
        }
        if (stt == 0) return nullptr;
        chon = trung[stt - 1];
    }

    string temp = chon->getIdUser();
    int soNguoi = congUuDaiGioiThieu(temp, dsThanhVien);
    out << "ID " << temp << " da gioi thieu " << soNguoi << " hoi vien, +"
        << soNguoi * UU_DAI_GIOI_THIEU << " VND.\n";
    return chon;
}

int QuyTacGiamGia::congUuDaiGioiThieu(const string& idUser,
                                      const vector<const GoiTap*>& dsThanhVien) {
    int dem = 0;
    for (const GoiTap* p : dsThanhVien) {
        // Không tính trường hợp tự giới thiệu chính mình
        if (p && p->getIdUser() != idUser && p->getMaGioiThieu() == idUser)
            ++dem;
    }
    TongUuDai += dem * UU_DAI_GIOI_THIEU;
    return dem;
}

void QuyTacGiamGia::uuDaiGioiHan(int soTien) {
    if (soTien > 0) TongUuDai += soTien;
}

int QuyTacGiamGia::apDung(int giaGoc) {
    if (giaGoc <= 0) return 0;
    int giam = (TongUuDai < giaGoc) ? TongUuDai : giaGoc;
    TongUuDai -= giam;
    return giaGoc - giam;
}

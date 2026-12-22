#include "GoiFactory.h"
#include <stdexcept>
using namespace std;

unique_ptr<GoiTap> GoiFactory::tao(int loai, const string& id, const string& ten,
                                   const string& maGT, const Ngay& ngay,
                                   bool sinhVien, int soBuoi) {
    switch (loai) {
        case THANG:     return unique_ptr<GoiTap>(new GoiThang(id, ten, maGT, ngay, sinhVien));
        case NAM:       return unique_ptr<GoiTap>(new GoiNam(id, ten, maGT, ngay, sinhVien));
        case NAM_VIP:   return unique_ptr<GoiTap>(new GoiNamVIP(id, ten, maGT, ngay, sinhVien));
        case THEO_BUOI: return unique_ptr<GoiTap>(new GoiTheoBuoi(id, ten, maGT, ngay, soBuoi, sinhVien));
        default:        throw invalid_argument("Loai goi khong hop le");
    }
}

int GoiFactory::soThang(int loai) {
    if (loai == THANG) return 1;
    if (loai == THEO_BUOI) return 3;
    return 12;
}

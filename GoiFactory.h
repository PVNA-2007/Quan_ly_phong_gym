#ifndef GOI_FACTORY_H
#define GOI_FACTORY_H

#include <memory>
#include <string>
#include "qltv_dkgt.h"

// Factory: noi duy nhat tao cac doi tuong GoiTap.
class GoiFactory {
public:
    enum Loai { THANG = 1, NAM = 2, NAM_VIP = 3, THEO_BUOI = 4 };

    static std::unique_ptr<GoiTap> tao(int loai, const std::string& id, const std::string& ten,
                                       const std::string& maGT, const Ngay& ngay,
                                       bool sinhVien = false, int soBuoi = 1);
    static int soThang(int loai);   // thoi han cua goi
};

#endif

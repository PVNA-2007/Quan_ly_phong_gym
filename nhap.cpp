#include "nhap.h"
#include <iostream>
#include <stdexcept>

namespace nhap {

    std::string docChuoi(int n, const std::string& thongBao) {
        if (n < 0) {
            throw std::invalid_argument("Do dai toi da n phai >= 0!");
        }

        std::string chuoi;
        while (true) {
            if (!thongBao.empty()) {
                std::cout << thongBao;
            }

            if (!std::getline(std::cin, chuoi)) {
                throw std::runtime_error("Loi doc luong du lieu tu ban phim!");
            }

            if (static_cast<int>(chuoi.length()) <= n) {
                return chuoi;
            }

            std::cout << "Chuoi vuot qua do dai toi da (" << n << " ky tu). Vui long nhap lai!\n";
        }
    }

} // namespace nhap
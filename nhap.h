#pragma once

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace nhap {

    // Phiên bản 1: Đọc số không giới hạn khoảng
    template <typename T>
    T docSo(const std::string& thongBao = "") {
        static_assert(std::is_arithmetic<T>::value && !std::is_same<T, bool>::value
                      && !std::is_same<T, char>::value,
                      "docSo<T> chi ho tro cac kieu so nguyen hoac so thuc!");

        std::string dong;
        T giaTri{};

        while (true) {
            if (!thongBao.empty()) {
                std::cout << thongBao;
            }

            if (!std::getline(std::cin, dong)) {
                throw std::runtime_error("Loi doc luong du lieu tu ban phim!");
            }

            std::stringstream ss(dong);
            if (ss >> giaTri) {
                char kyTuDu;
                if (!(ss >> kyTuDu)) {
                    return giaTri;
                }
            }

            std::cout << "Gia tri khong phai so hop le. Vui long nhap lai!\n";
        }
    }

    // Phiên bản 2: Đọc số nằm trong đoạn [min, max]
    template <typename T>
    T docSo(T minVal, T maxVal, const std::string& thongBao = "") {
        if (minVal > maxVal) {
            throw std::invalid_argument("Loi: gia tri min khong duoc lon hon max!");
        }

        while (true) {
            // Tái sử dụng phiên bản 1 để kiểm tra định dạng số
            T giaTri = docSo<T>(thongBao);
            if (giaTri >= minVal && giaTri <= maxVal) {
                return giaTri;
            }

            std::cout << "Gia tri phai nam trong khoang [" << minVal << ", " << maxVal
                      << "]. Vui long nhap lai!\n";
        }
    }

    // Đọc chuỗi và đảm bảo độ dài <= n
    std::string docChuoi(int n, const std::string& thongBao = "");

} // namespace nhap

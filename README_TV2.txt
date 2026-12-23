PHAN TV2 - NGUYEN NHU QUYNH
===========================

Tep:
- Ngay_HoiVien.h: khai bao lop Ngay, HoiVien, HoiVienThuong, HoiVienThanThiet
        va cac ham dung chung.
- Ngay_HoiVien.cpp: cai dat day du cac ham.

Yeu cau bien dich:
- C++14 tro len (khuyen nghi C++17).
- Them Ngay_HoiVien.cpp vao danh sach tep bien dich cua project.
- Tep main.cpp can #include "Ngay_HoiVien.h".

API de TV1/nhom ghep code:
1) Ngay:
   Ngay ngayHienTai(19, 12, 2026);
   Ngay hetHan = ngayHienTai.congThang(12);
   bool hopLe = Ngay::hopLe(29, 2, 2024);
   bool namNhuan = Ngay::laNamNhuan(2024);

2) Danh sach hoi vien:
   std::vector<std::unique_ptr<HoiVien>> danhSachHoiVien;

3) Goi ham dang ky:
   dangKyHoiVien(danhSachHoiVien, std::cin, std::cout,
                 ngayHienTai, tenGoi, soThangGoi);

   tenGoi va soThangGoi lay tu GoiFactory/TV3.
   ngayHienTai do main.cpp cung cap.

Luu y quan trong:
- Ngay bat dau tham gia la ngay hoi vien bat dau la thanh vien cua phong gym.
- He thong tinh so thang tron tu ngay bat dau den ngay dang ky.
- Du 12 thang tro len -> HoiVienThanThiet; duoi 12 thang -> HoiVienThuong.
- Ngay het han = ngay dang ky + so thang cua goi. Khi cong thang,
  neu ngay khong ton tai trong thang moi thi lay ngay cuoi cung cua thang.
  Vi du: 31/01/2026 + 1 thang = 28/02/2026.
- TV2 khong tu tao lop GoiTap hay GoiFactory vi do la nhiem vu TV3/TV4.

Lenh bien dich thu:
g++ -std=c++17 *.cpp -o chuongtrinh

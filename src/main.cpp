#include <iostream>
#include <vector>
#include <memory>                 // Để dùng smart pointers (unique_ptr)
#include <iomanip>
#include <string>
#include <limits>
#include "../include/DienThoai.h" 
#include "../include/MayTinh.h"   
#include "../include/TV.h"        
using namespace std;


//  MÀU SẮC CONSOLE
//  Windows: dùng SetConsoleTextAttribute (WinAPI)
//  Linux/Mac: dùng ANSI escape codes

#ifdef _WIN32
    #include <windows.h>     // Dùng windows API để đổi màu chữ trên Windows
    void setColor(int fg, int bg = 0) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (bg << 4) | fg);
    }
    void resetColor() { setColor(7); }
    // Màu Windows: 0=đen,1=xanh đậm,2=xanh lá,3=cyan,4=đỏ,
    //              9=xanh sáng,10=xanh lá sáng,11=cyan sáng,
    //              12=đỏ sáng,13=tím sáng,14=vàng,15=trắng
#else
    // Bảng ánh xạ: index → mã ANSI
    int ansiTable[] = {30,34,32,36,31,35,33,37,90,94,92,96,91,95,93,97};
    void setColor(int fg, int bg = 0) {
        cout << "\033[" << ansiTable[fg] << "m";
        if (bg) cout << "\033[" << (ansiTable[bg] + 10) << "m";
    }
    void resetColor() { cout << "\033[0m"; }
#endif

//  Kiểu smart pointer để quản lý đa hình 
using TB_ptr = unique_ptr<ThietBi>;      // Thay vì vector<ThietBi*>, dùng vector<TB_ptr> để tự động quản lý bộ nhớ

//  In đường kẻ ngang 
void inNgang(char c = '-', int n = 72) {
    setColor(3); cout << string(n, c) << "\n"; resetColor();
}

//  Xóa màn hình
void xoaManHinh() {
#ifdef _WIN32
    system("cls");      
#else
    system("clear");
#endif
}

//  In tiêu đề chương trình 
void inTieuDe() {
    inNgang('=');
    setColor(14);
    cout << setw(44) << "                QUAN LY HANG HOA - THIET BI DIEN TU     \n";
    resetColor();
    inNgang('=');
}

//  In menu chọn chức năng 
void inMenu() {
    inTieuDe();
    setColor(11); cout << "  CHUC NANG:\n"; resetColor();
    cout << "  [1] Them Dien Thoai\n"
         << "  [2] Them May Tinh\n"
         << "  [3] Them TV\n";
    inNgang('-');
    cout << "  [4] Hien thi danh sach tat ca\n"
         << "  [5] Hien thi thong so ky thuat\n"
         << "  [6] Tinh tong doanh thu\n";
    inNgang('-');
    setColor(12);
    cout << "  [0] Thoat\n";
    resetColor();
    inNgang('=');
    setColor(14); cout << "  Lua chon: "; resetColor();
}

//  In tiêu đề bảng danh sách 
void inTieuDeBang() {
    setColor(11);
    cout << left
         << setw(6)  << "STT"
         << setw(8)  << "MA"
         << setw(22) << "TEN HANG HOA"
         << setw(12) << "NGUON HANG"
         << setw(20) << "THONG SO"
         << right << setw(16) << "GIA BAN (VND)"
         << "\n";
    resetColor();
}

//  In toàn bộ danh sách dạng bảng 
void inDanhSach(const vector<TB_ptr>& ds) {        // Nếu danh sách rỗng, thông báo và thoát
    if (ds.empty()) {
        setColor(12); cout << "  (Chua co san pham nao trong danh sach!)\n"; resetColor();
        return;
    }
    inNgang('=');
    inTieuDeBang();
    inNgang('-');
    for (size_t i = 0; i < ds.size(); ++i) {
        // Xen kẽ màu dòng cho dễ đọc
        if (i % 2 == 0) setColor(15); else setColor(7);
        cout << left << setw(6) << (i + 1);
        ds[i]->xuat(cout);
        cout << right << setw(16) << fixed << setprecision(3) << ds[i]->TinhTien() << "\n";
        resetColor();
    }
    inNgang('=');
}

// Hiển thị thông số kỹ thuật từng thiết bị 
void inThongSoKyThuat(const vector<TB_ptr>& ds) {
    if (ds.empty()) {
        setColor(12); cout << "  (Chua co san pham nao!)\n"; resetColor();
        return;
    }
    for (size_t i = 0; i < ds.size(); ++i) {
        inNgang('-');
        setColor(14); cout << "  San pham #" << (i + 1) << "\n"; resetColor();
        ds[i]->HienThiThongSoKyThuat();
    }
    inNgang('=');
}

//  Tính tổng doanh thu 
void tinhTongDoanhThu(const vector<TB_ptr>& ds) {           // Nếu danh sách rỗng, thông báo và thoát
    if (ds.empty()) {                               
        setColor(12); cout << "  (Chua co san pham nao!)\n"; resetColor();
        return;
    }
    double tong = 0.0;
    for (const auto& tb : ds) tong += tb->TinhTien();       // Tính tổng doanh thu bằng cách gọi hàm TinhTien() đa hình của từng thiết bị
    inNgang('-');
    setColor(10);
    cout << "  Tong so san pham : " << ds.size()        << " san pham\n"
         << "  Tong doanh thu   : "
         << fixed << setprecision(3) << tong << " VND\n";
    resetColor();
    inNgang('=');
}

//  Thêm thiết bị vào danh sách 
template<typename T>                    // T phải là lớp con của ThietBi và có constructor phù hợp
void themThietBi(vector<TB_ptr>& ds, const string& tieuDe) {    // Tên loại thiết bị (Dien Thoai, May Tinh, TV) để hiển thị trong tiêu đề nhập liệu            
    inNgang('-');
    setColor(14); cout << "  --- NHAP THONG TIN " << tieuDe << " ---\n"; resetColor();
    auto obj = make_unique<T>();        // Tạo đối tượng mới kiểu T (DienThoai, MayTinh, hoặc TV)
    cin >> *obj;                        // Gọi operator>> → nhap() đa hình
    ds.push_back(move(obj));            // Chuyển quyền sở hữu vào vector
    setColor(10); cout << "  [OK] Da them san pham thanh cong!\n"; resetColor();
}

//  Xử lý input an toàn 
int docLuaChon() {
    int c;
    while (!(cin >> c)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        setColor(12); cout << "  Vui long nhap so! Lua chon: "; resetColor();
    }
    return c;
}


int main() {
    vector<TB_ptr> danhSach;
    int choice;

    do {
        xoaManHinh();
        inMenu();
        choice = docLuaChon();

        switch (choice) {
        case 1:
            themThietBi<DienThoai>(danhSach, "DIEN THOAI");
            break;
        case 2:
            themThietBi<MayTinh>(danhSach, "MAY TINH");
            break;
        case 3:
            themThietBi<TV>(danhSach, "TV");
            break;
        case 4:
            xoaManHinh();
            inTieuDe();
            inDanhSach(danhSach);
            break;
        case 5:
            xoaManHinh();
            inTieuDe();
            inThongSoKyThuat(danhSach);
            break;
        case 6:
            xoaManHinh();
            inTieuDe();
            tinhTongDoanhThu(danhSach);
            break;
        case 0:
            setColor(11); cout << "\n  Cam on ban da su dung chuong trinh. Tam biet!\n"; resetColor();
            break;
        default:
            setColor(12); cout << "  Lua chon khong hop le! Vui long thu lai.\n"; resetColor();
        }

        if (choice != 0) {
            cout << "\n"; setColor(8); cout << "  Nhan Enter de tiep tuc..."; resetColor();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    } while (choice != 0);

    return 0;
}

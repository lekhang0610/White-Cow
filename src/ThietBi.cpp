#include "../include/ThietBi.h"
#include <iomanip>
#include <limits>
#include <string>
#include <cctype>

//  Default constructor 
ThietBi::ThietBi()                                      // Khởi tạo mặc định với giá trị rỗng hoặc 0
    : maMay(""), tenMay(""), noiDia(true) {}            // Mặc định là nội địa (true), có thể thay đổi sau khi nhập thông tin

//  Parameterized constructor 
ThietBi::ThietBi(string ma, string ten, bool nd)        // Khởi tạo với tham số cụ thể
    : maMay(ma), tenMay(ten), noiDia(nd) {}             // Khởi tạo maMay, tenMay, noiDia dựa trên tham số truyền vào

//  Copy constructor 
ThietBi::ThietBi(const ThietBi& other)                                     // Khởi tạo từ một đối tượng khác
    : maMay(other.maMay), tenMay(other.tenMay), noiDia(other.noiDia) {}    // Sao chép maMay, tenMay, noiDia từ đối tượng khác (copy constructor)

//  Virtual destructor 
ThietBi::~ThietBi() {}                                  // Virtual destructor để đảm bảo giải phóng đúng khi dùng đa hình (polymorphism)

//  Nhập dữ liệu chung 
void ThietBi::nhap(istream& is) {
    cout << "  Ma thiet bi  : "; getline(is >> ws, maMay);          
    cout << "  Ten thiet bi : "; getline(is, tenMay);

    string input;

    while (true) {
        cout << "  Noi dia(1) / Nhap khau(0): ";
        getline(is >> ws, input);

        if (input == "0" || input == "1") {
            noiDia = (input == "1");
            break;
        }

        cout << "  Loi: chi duoc nhap 0 hoac 1!\n";
    }
}
//  Xuất dữ liệu chung (dạng bảng, dùng setw) 
void ThietBi::xuat(ostream& os) const {          // Xuất thông tin chung của thiết bị (maMay, tenMay, noiDia) theo định dạng bảng
    os << left                                   // Căn trái cho maMay, tenMay, noiDia
       << setw(8)  << maMay                      // Mã máy, căn trái trong 8 ký tự
       << setw(20) << tenMay
       << setw(12) << (noiDia ? "Noi dia" : "Nhap khau");  // Xuất "Noi dia" nếu noiDia là 1 hay noiDia = (Orgin == 1);, ngược lại xuất "Nhap khau"
}

//  operator>> gọi qua hàm virtual nhap() 
istream& operator>>(istream& is, ThietBi& tb) {     // Gọi hàm nhập của đối tượng ThietBi (hoặc lớp con) để nhập thông tin từ bàn phím
    tb.nhap(is);                                    
    return is;
}

//  operator<< gọi qua hàm virtual xuat() 
ostream& operator<<(ostream& os, const ThietBi& tb) {     // Gọi hàm xuất của đối tượng ThietBi (hoặc lớp con) để xuất thông tin ra màn hình
    tb.xuat(os);
    return os;
}

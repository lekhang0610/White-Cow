#include "../include/DienThoai.h"
#include <iomanip>
#include <limits>
#include <string>
#include <cctype>
#include <sstream>

// Default constructor 
DienThoai::DienThoai()                                              // Khởi tạo mặc định với giá trị rỗng hoặc 0
    : ThietBi(), heDieuHanh(""), dungLuongPin(0) {}                 // Gọi constructor mặc định của lớp cha để khởi tạo maMay, tenMay, noiDia

// Parameterized constructor 
DienThoai::DienThoai(string ma, string ten, bool nd, string hdh, double pin)    // Khởi tạo với tham số cụ thể
    : ThietBi(ma, ten, nd), heDieuHanh(hdh), dungLuongPin(pin) {}               // Gọi constructor có tham số của lớp cha để khởi tạo maMay, tenMay, noiDia, sau đó khởi tạo heDieuHanh và dungLuongPin

// Copy constructor
DienThoai::DienThoai(const DienThoai& other)                                             // Tạo một đối tượng DienThoai mới bằng cách sao chép từ một đối tượng khác
    : ThietBi(other), heDieuHanh(other.heDieuHanh), dungLuongPin(other.dungLuongPin) {}  // Gọi copy constructor của lớp cha để sao chép maMay, tenMay, noiDia, sau đó sao chép heDieu

// Virtual destructor
DienThoai::~DienThoai() {}  

//  Hiển thị thông số kỹ thuật 
void DienThoai::HienThiThongSoKyThuat() const {                     // Hiển thị thông tin chi tiết của điện thoại
    cout << "  [DIEN THOAI] " << tenMay              << "\n"
         << "  He dieu hanh  : " << heDieuHanh       << "\n"
         << "  Dung luong pin: " << fixed << setprecision(3) << dungLuongPin      << " mAh\n"
         << "  Gia ban       : " << TinhTien()        << " VND\n";
}

//  Nhập: gọi lớp cha rồi nhập thêm thuộc tính riêng 
void DienThoai::nhap(istream& is) {
    // 1. Nhập thông tin chung từ lớp cha (mã máy, tên máy, nội địa)
    ThietBi::nhap(is); 
    
    // 2. Nhập Hệ điều hành (Sử dụng is >> ws để dọn dẹp ký tự thừa từ hàm cha)
    cout << "  He dieu hanh       : "; 
    getline(is >> ws, heDieuHanh);
    
    // 3. Nhập Dung lượng pin với "vỏ bọc" an toàn tuyệt đối
    cout << "  Dung luong pin(mAh): "; 
    while (true) {
        if (is >> dungLuongPin) {
            // Kiểm tra phần dư trên dòng để chặn ký tự rác (VD: "4000mAh")
            string leftover;
            getline(is, leftover); 
            
            bool hasGarbage = false;
            for (char c : leftover) {
                if (!isspace(c)) { 
                    hasGarbage = true;
                    break;
                }
            }

            if (hasGarbage) {
                cout << "  Loi! Phat hien chu cai/ky tu la. Vui long chi nhap SO: ";
            } else if (dungLuongPin <= 0) { 
                // Pin không thể âm hoặc bằng 0
                cout << "  Loi! Dung luong pin phai la so duong (> 0). Vui long nhap lai: ";
            } else {
                break; // Dữ liệu hoàn toàn sạch
            }
        } else {
            // Xử lý khi luồng bị lỗi do nhập chữ ngay từ đầu
            is.clear(); 
            is.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "  Loi! Dinh dang sai. Vui long chi nhap SO (> 0): ";
        }
    }
}

//  Xuất: gọi lớp cha rồi xuất thêm thông số riêng 
void DienThoai::xuat(ostream& os) const {                   // Xuất thông tin chung của thiết bị trước
    ThietBi::xuat(os);                                      // Gọi hàm xuất của lớp cha để xuất maMay, tenMay, noiDia (ostream)                 
    ostringstream ss;
    ss << fixed << setprecision(3) << dungLuongPin;
    string thongSo = heDieuHanh + "/" + ss.str() + "mAh";                    // Tạo chuỗi thông số kỹ thuật riêng của điện thoại (hệ điều hành/dung lượng pin)
    os << setw(18) << left << thongSo;                                       // Xuất thông số kỹ thuật riêng của điện thoại, căn trái trong 18 ký tự
}

//  Overload operators 
istream& operator>>(istream& is, DienThoai& dt) { dt.nhap(is); return is; }
ostream& operator<<(ostream& os, const DienThoai& dt) { dt.xuat(os); return os; }

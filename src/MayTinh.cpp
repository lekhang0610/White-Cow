#include "../include/MayTinh.h"
#include <iomanip>
#include <limits>
#include <string>
#include <cctype>
#include <sstream>
//  Default constructor 
MayTinh::MayTinh()                                                  // Khởi tạo mặc định với giá trị rỗng hoặc 0
    : ThietBi(), cpu(""), ram(0) {}                                 // Gọi constructor mặc định của lớp cha để khởi tạo maMay, tenMay, noiDia

//  Parameterized constructor 
MayTinh::MayTinh(string ma, string ten, bool nd, string c, double r) // Khởi tạo với tham số cụ thể
    : ThietBi(ma, ten, nd), cpu(c), ram(r) {}                        // Gọi parameterize constructor của lớp cha để khởi tạo maMay, tenMay, noiDia, sau đó khởi tạo cpu và ram

// Copy constructor
MayTinh::MayTinh(const MayTinh& other)                      // Tạo một đối tượng MayTinh mới bằng cách sao chép từ một đối tượng khác
    : ThietBi(other), cpu(other.cpu), ram(other.ram) {}     // Gọi copy constructor của lớp cha để sao chép maMay, tenMay, noiDia, sau đó sao chép cpu và ram

// Virtual destructor 
MayTinh::~MayTinh() {} 

//  Hiển thị thông số kỹ thuật 
void MayTinh::HienThiThongSoKyThuat() const {                       // Hiển thị thông tin chi tiết của máy tính
    cout << "  [MAY TINH] " << tenMay          << "\n"
         << "  CPU    : " << cpu               << "\n"
         << "  RAM    : " << fixed << setprecision(3) << ram << " GB\n"
         << "  Gia ban: " << TinhTien()        << " VND\n";
}

//  Nhập: gọi lớp cha rồi nhập thêm thuộc tính riêng 
void MayTinh::nhap(istream& is) {
    // 1. Nhập thông tin chung từ lớp cha
    ThietBi::nhap(is); 
    
    // 2. Nhập CPU (Đã xử lý trôi lệnh rất tốt bằng is >> ws)
    cout << "  CPU    : "; 
    getline(is >> ws, cpu);
    
    // 3. Nhập RAM với cơ chế chặn lỗi triệt để
    cout << "  RAM (GB): "; 
    while (true) {
        if (is >> ram) {
            // Quét phần dư thừa trên cùng một dòng (VD người dùng nhập "16GB")
            string leftover;
            getline(is, leftover); 
            
            bool hasGarbage = false;
            for (char c : leftover) {
                if (!isspace(c)) { 
                    hasGarbage = true;
                    break;
                }
            }

            // Xử lý logic theo mức độ ưu tiên
            if (hasGarbage) {
                cout << "  Loi! Phat hien chu cai/ky tu la lan voi so. Vui long nhap lai: ";
            } else if (ram <= 0) { 
                // RAM bắt buộc phải lớn hơn 0 (không thể bằng 0)
                cout << "  Loi! RAM phai la so duong (> 0). Vui long nhap lai: ";
            } else {
                break; // Dữ liệu hoàn toàn sạch và hợp lệ
            }
        } else {
            // Xử lý luồng bị lỗi do trích xuất thất bại (VD người dùng nhập "MuoiSau")
            is.clear(); 
            is.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "  Loi! Dinh dang sai. Vui long chi nhap SO (> 0): ";
        }
    }
}

//  Xuất: gọi lớp cha rồi xuất thêm thông số riêng 
void MayTinh::xuat(ostream& os) const {                             // Xuất thông tin chung của thiết bị trước
    ThietBi::xuat(os);                                              // Gọi hàm xuất của lớp cha để xuất maMay, tenMay, noiDia (ostream)
    string thongSo = cpu + "/" + to_string(ram) + "GB";             // Tạo chuỗi thông số kỹ thuật riêng của máy tính (CPU/RAM)
    os << setw(18) << left << thongSo;                              // Xuất thông số kỹ thuật riêng của máy tính
}

// Overload operators 
istream& operator>>(istream& is, MayTinh& mt) { mt.nhap(is); return is; }
ostream& operator<<(ostream& os, const MayTinh& mt) { mt.xuat(os); return os; }

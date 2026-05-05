#include "../include/TV.h"
#include <iomanip>
#include <limits>
#include <string>
#include <cctype>
#include <sstream>
//  Default constructor 
TV::TV()
    : ThietBi(), kichThuocManHinh(0) {}

//  Parameterized constructor 
TV::TV(string ma, string ten, bool nd, double kt)
    : ThietBi(ma, ten, nd), kichThuocManHinh(kt) {}

// Copy constructor
TV::TV(const TV& other)
    : ThietBi(other), kichThuocManHinh(other.kichThuocManHinh) {}

// Virtual destructor
TV::~TV() {}

//  Hiển thị thông số kỹ thuật 
void TV::HienThiThongSoKyThuat() const {
    cout << "  [TV] " << tenMay                               << "\n"
         << "  Kich thuoc man hinh: " << fixed << setprecision(3) << kichThuocManHinh << " inch\n"
         << "  Gia ban            : " << TinhTien()           << " VND\n";
}

//  Nhập: gọi lớp cha rồi nhập thêm thuộc tính riêng 
void TV::nhap(istream& is) {
    ThietBi::nhap(is); 
    cout << "  Kich thuoc man hinh (inch): "; 
    
    while (true) {
        // Bước 1: Đọc thử một con số
        if (is >> kichThuocManHinh) {
            
            // Bước 2: Đọc vét toàn bộ phần còn lại của dòng (sau con số)
            string leftover;
            getline(is, leftover); 
            
            // Bước 3: Kiểm tra xem "phần dư" có chứa ký tự lạ không
            bool hasGarbage = false;
            for (char c : leftover) {
                if (!isspace(c)) { // Nếu có ký tự KHÔNG phải khoảng trắng
                    hasGarbage = true;
                    break;
                }
            }

            // Bước 4: Xử lý các trường hợp
            if (hasGarbage) {
                cout << "  Loi! Phat hien chu cai/ky tu la lan voi so. Vui long nhap lai: ";
            } else if (kichThuocManHinh <= 0) {
                cout << "  Loi! Kich thuoc phai la so duong (> 0). Vui long nhap lai: ";
            } else {
                break; // Hoàn toàn hợp lệ, thoát vòng lặp
            }
        } else {
            // Xử lý khi bắt đầu đã là chữ (ví dụ: "abc")
            is.clear(); // Xóa trạng thái lỗi
            is.ignore(numeric_limits<streamsize>::max(), '\n'); // Vứt bỏ toàn bộ dòng lỗi
            cout << "  Loi! Dinh dang sai. Vui long chi nhap SO (> 0): ";
        }
    }
}

//  Xuất: gọi lớp cha rồi xuất thêm thông số riêng 
void TV::xuat(ostream& os) const {
    ThietBi::xuat(os);
    string thongSo = to_string(kichThuocManHinh) + " inch";
    os << setw(18) << left << thongSo;
}

//  Overload operators 
istream& operator>>(istream& is, TV& tv) { tv.nhap(is); return is; }                // Gọi hàm nhập của đối tượng TV để nhập thông tin từ bàn phím
ostream& operator<<(ostream& os, const TV& tv) { tv.xuat(os); return os; }          // Gọi hàm xuất của đối tượng TV để xuất

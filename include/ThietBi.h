#pragma once
#include <iostream>
#include <string>
using namespace std;


// Lớp cơ sở trừu tượng: ThietBi  
// Chứa các thuộc tính và hành vi CHUNG cho mọi thiết bị

class ThietBi {
protected:           // các lớp con kế thừa sẽ cần truy cập trực tiếp vào các thuộc tính này để cài đặt hành vi riêng nhưng vẫn muốn bảo vệ chúng khỏi truy cập trực tiếp từ bên ngoài lớp
    string maMay;    // Mã định danh thiết bị
    string tenMay;   // Tên thiết bị
    bool   noiDia;   // true = nội địa, false = nhập khẩu

public:             // Dùng public vì các phương thức này cần được gọi từ bên ngoài lớp (ví dụ: trong main.cpp) để thao tác với đối tượng ThietBi và các lớp con của nó
    //  Constructors 
    ThietBi();                                      // Default constructor (cho phép tạo đối tượng rỗng)
    ThietBi(string ma, string ten, bool nd);        // Parameterized constructor
    ThietBi(const ThietBi& other);                  // Copy constructor
    virtual ~ThietBi();                             // Virtual destructor (bắt buộc khi dùng đa hình)

    //  Getters 
    string getMaMay()  const { return maMay; }
    string getTenMay() const { return tenMay; }
    bool   isNoiDia()  const { return noiDia; }

    //  Setters 
    void setMaMay (const string& ma)  { maMay  = ma; }
    void setTenMay(const string& ten) { tenMay = ten; }
    void setNoiDia(bool nd)           { noiDia = nd; }

    //  Hàm ảo thuần (pure virtual) - bắt buộc lớp con cài đặt  (ràng buộc đa hình)
    virtual double TinhTien()                 const = 0;        // Bắt buộc lớp con phải cài đặt quy tắc tính tiền riêng của mình dựa trên các thuộc tính riêng (ví dụ: dung lượng pin cho điện thoại, RAM/CPU cho máy tính, kích thước/độ phân giải cho TV)
    virtual void   HienThiThongSoKyThuat()    const = 0;        // Bắt buộc lớp con phải cài đặt hiển thị thông số kỹ thuật riêng của mình

    //  Hàm virtual cho nhập/xuất (lớp con override mở rộng)  (ràng buộc đa hình)  
    virtual void nhap(istream& is);         // Nhập thông tin từ bàn phím (có thể mở rộng thêm thuộc tính riêng của từng thiết bị)
    virtual void xuat(ostream& os) const;   // Xuất thông tin ra màn hình

    // Overload operator nhập/xuất    
    friend istream& operator>>(istream& is, ThietBi& tb);           // Gọi hàm nhập của đối tượng ThietBi (hoặc lớp con) để nhập thông tin từ bàn phím
    friend ostream& operator<<(ostream& os, const ThietBi& tb);     // Gọi hàm xuất của đối tượng ThietBi (hoặc lớp con) để xuất
};

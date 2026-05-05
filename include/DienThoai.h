#pragma once
#include "ThietBi.h"

class DienThoai : public ThietBi {
private:        // Dùng private vì các thuộc tính này chỉ cần được truy cập thông qua các phương thức của lớp DienThoai
    string heDieuHanh;    // Ví dụ: Android, iOS
    double dungLuongPin;  // Đơn vị: mAh

public:          // Tạo public vì các phương thức này cần được gọi từ bên ngoài lớp (ví dụ: trong main.cpp) để thao tác với đối tượng DienThoai
    //  Constructors 
    DienThoai();                                                        // Default constructor (cho phép tạo đối tượng rỗng)
    DienThoai(string ma, string ten, bool nd, string hdh, double pin);     // Parameterized constructor
    DienThoai(const DienThoai& other);                                  // Copy constructor
    ~DienThoai() override;                                              // Destructor

    //  Getters 
    string getHeDieuHanh()   const { return heDieuHanh; }
    double getDungLuongPin()  const { return dungLuongPin; }

    //  Setters 
    void setHeDieuHanh (const string& h) { heDieuHanh   = h; }
    void setDungLuongPin(double p)       { dungLuongPin = p; }

    //  Quy tắc tính tiền 
    // Giá gốc: 300 × dungLuongPin
    // Nội địa: × 0.5  |  Nhập khẩu: × 1.0
    double TinhTien() const override {              // Tính giá gốc dựa trên dung lượng pin
        double giaGoc = 300.0 * dungLuongPin;       // Ví dụ: pin 5000 mAh → giá gốc = 1,500,000 VND
        return noiDia ? giaGoc * 0.5 : giaGoc;      // Nội địa giảm 50%, nhập khẩu giữ nguyên giá gốc
    }

    void HienThiThongSoKyThuat() const override;    // Hiển thị chi tiết thông số kỹ thuật của điện thoại
    void nhap(istream& is) override;                // Nhập thông tin từ bàn phím
    void xuat(ostream& os) const override;          // Xuất thông tin ra màn hình

    //  Overload operator nhập/xuất   (giúp thao tác với stream dễ dàng với phép toán >> và <<)
    friend istream& operator>>(istream& is, DienThoai& dt);
    friend ostream& operator<<(ostream& os, const DienThoai& dt);
};

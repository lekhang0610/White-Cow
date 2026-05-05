#pragma once
#include "ThietBi.h"

class TV : public ThietBi {     // Lớp TV kế thừa từ ThietBi
private:                        // Lí do để private: vì thuộc tính này chỉ liên quan đến TV, không cần thiết phải cho phép truy cập trực tiếp từ bên ngoài lớp
    double kichThuocManHinh;  

public:
    //  Constructors 
    TV();                                           // Default constructor
    TV(string ma, string ten, bool nd, double kt);  // Parameterized constructor
    TV(const TV& other);                            // Copy constructor
    ~TV() override;                                 // Destructor


    //  Getter / Setter 
    double getKichThuocManHinh() const { return kichThuocManHinh; }        // Lấy kích thước màn hình - Getter
    void setKichThuocManHinh(double k) { kichThuocManHinh = k; }           // Đặt kích thước màn hình - Setter

    // Quy tắc tính tiền 
    // Giá gốc: 200,000 × kichThuocManHinh
    // Nội địa: × 0.5  |  Nhập khẩu: × 1.0
    double TinhTien() const override {                  // Tính giá gốc dựa trên kích thước màn hình
        double giaGoc = 200000.0 * kichThuocManHinh;    // Ví dụ: TV 55 inch → giá gốc = 11,000,000 VND
        return noiDia ? giaGoc * 0.5 : giaGoc;          // Nội địa giảm 50%, nhập khẩu giữ nguyên giá gốc
    }

    void HienThiThongSoKyThuat() const override;        // Hiển thị chi tiết thông số kỹ thuật của TV
    void nhap(istream& is) override;                    // Nhập thông tin
    void xuat(ostream& os) const override;              // Xuất thông tin ra màn hình

    //  Overload operator nhập/xuất   (giúp thao tác với stream dễ dàng với phép toán >> và <<)
    friend istream& operator>>(istream& is, TV& tv);
    friend ostream& operator<<(ostream& os, const TV& tv);
};

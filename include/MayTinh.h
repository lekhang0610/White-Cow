#pragma once
#include "ThietBi.h"

class MayTinh : public ThietBi {
private:
    string cpu;  
    double ram;  

public:     
    //  Constructors 
    MayTinh();                                                  // Default constructor (cho phép tạo đối tượng rỗng)
    MayTinh(string ma, string ten, bool nd, string c, double r); // Parameterized constructor
    MayTinh(const MayTinh& other);                              // Copy constructor
    ~MayTinh() override;                                        // Destructor

    //  Getters 
    string getCPU() const { return cpu; }
    double getRAM() const { return ram; }

    //  Setters 
    void setCPU(const string& c) { cpu = c; }
    void setRAM(double r)        { ram = r; }

    // Quy tắc tính tiền 
    // Giá gốc: 500,000 × ram
    // Nội địa: × 0.5  |  Nhập khẩu: × 1.0
    double TinhTien() const override {                  // Tính giá gốc dựa trên RAM
        double giaGoc = 500000.0 * ram;                 // Ví dụ: RAM 16 GB → giá gốc = 800,000 VND
        return noiDia ? giaGoc * 0.5 : giaGoc;          // Nội địa giảm 50%, nhập khẩu giữ nguyên giá gốc
    }

    void HienThiThongSoKyThuat() const override;        // Hiển thị chi tiết thông số kỹ thuật của máy tính
    void nhap(istream& is) override;                    // Nhập thông tin
    void xuat(ostream& os) const override;              // Xuất thông tin ra màn hình

    //  Overload operator nhập/xuất   (giúp thao tác với stream dễ dàng với phép toán >> và <<) 
    friend istream& operator>>(istream& is, MayTinh& mt);
    friend ostream& operator<<(ostream& os, const MayTinh& mt);
};

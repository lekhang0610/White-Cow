# Quản Lý Hàng Hóa - C++ OOP

Chương trình console C++ quản lý thiết bị điện tử theo hướng lập trình hướng đối tượng.

## Cấu trúc thư mục

```
QuanLyHangHoa/
├── include/          # Header files (.h)
│   ├── ThietBi.h     # Lớp cơ sở (abstract)
│   ├── DienThoai.h   # Lớp kế thừa: Điện Thoại
│   ├── MayTinh.h     # Lớp kế thừa: Máy Tính
│   └── TV.h          # Lớp kế thừa: TV
├── src/              # Source files (.cpp)
│   ├── ThietBi.cpp
│   ├── DienThoai.cpp
│   ├── MayTinh.cpp
│   ├── TV.cpp
│   └── main.cpp
├── build/            # Output (tạo tự động khi build)
├── Makefile
└── README.md
```

## Biên dịch & Chạy

### Linux / macOS
```bash
make        # Biên dịch
make run    # Biên dịch và chạy
make clean  # Xóa file biên dịch
```

### Windows (g++ thủ công)
Mở terminal VS Code cho chạy:  
Sau đó mới cho biên dịch F6 để không xảy ra lỗi

## Quy tắc tính giá

| Loại        | Giá gốc                  | Nội địa (-50%)         | Nhập khẩu   |
|-------------|--------------------------|------------------------|-------------|
| DienThoai   | 300 × DungLuongPin (mAh) | × 0.5                  | × 1.0       |
| MayTinh     | 500,000 × RAM (GB)       | × 0.5                  | × 1.0       |
| TV          | 200,000 × KichThuoc (in) | × 0.5                  | × 1.0       |

## Yêu cầu

- Trình biên dịch g++ hỗ trợ C++17 (GCC 7+ hoặc Clang 5+)
- Hệ điều hành: Windows / Linux / macOS


## 1 số giải thích
- dòng "#pragma once" cần thiết để có thể cho trình biên dịch đọc lại nhiều lần trên 1 file - ghi nhớ là có 1 file "ABC" sẽ sử dụng nhiều lần thay vì phải định nghĩa lại mỗi khi include.
Ví dụ: DienThoai.h include ThietBi.h. Main.cpp lại include cả DienThoai.h và ThietBi.h.  
- Makefile là một tệp script đặc biệt dùng để tự động hóa quá trình biên dịch (build) mã nguồn thành tệp thực thi, giúp quản lý các dự án phần mềm bằng cách tự động nhận biết tệp nào đã thay đổi và cần biên dịch lại. Như việc dự án trên đã "phình to" nên buộc phải chia ra các file .h và .cpp, nếu chỉ thực thi từng file code sẽ cực kì mất thời gian, nên việc sử dụg++ -Wall -Wextra -g3 c:\Code\QuanLyHangHoa\src\*.cpp -o c:\Code\QuanLyHangHoa\src\output\main.exeng makefile dễ dàng kiểm soát và biên dịch nhiều file. Ngoài ra giúp đảm bảo thực thi trên c++17 và g++ chuẩn (cho thực thi ).

g++ -Wall -Wextra -g3 c:\Code\QuanLyHangHoa\src\*.cpp -o c:\Code\QuanLyHangHoa\src\output\main.exe
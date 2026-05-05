# ============================================================
# Makefile - QuanLyHangHoa
# Biên dịch: make
# Chạy     : make run
# Dọn dẹp  : make clean
# ============================================================

CXX      = g++											# Trình biên dịch C++
CXXFLAGS = -std=c++17 -Wall -Wextra -I include			# C++17, bật tất cả cảnh báo, thêm thư mục include để tìm header files
TARGET   = build/QuanLyHangHoa							# Tên file thực thi sau khi biên dịch

SRCS = src/ThietBi.cpp \								# Các file nguồn của dự án
       src/DienThoai.cpp \
       src/MayTinh.cpp \
       src/TV.cpp \
       src/main.cpp

all: $(TARGET)											# Mục tiêu mặc định: biên dịch và tạo file thực thi

$(TARGET): $(SRCS)										# Biên dịch các file nguồn và tạo file thực thi
	@mkdir -p build													
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)				
	@echo "==> Bien dich thanh cong: $(TARGET)"			


run: $(TARGET)											# Chạy file thực thi sau khi biên dịch
	./$(TARGET)												

clean:													# Xóa thư mục build và tất cả file thực thi bên trong
	rm -rf build/													
	@echo "==> Da xoa thu muc build/"					


.PHONY: all run clean									# Đánh dấu các mục tiêu này là "phony" (không phải file thực thi) để tránh nhầm lẫn khi có file cùng tên trong thư mục		

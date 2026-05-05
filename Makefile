# ============================================================
# Makefile - QuanLyHangHoa
# Biên dịch: make
# Chạy     : make run
# Dọn dẹp  : make clean
# ============================================================

CXX      = g++

CXXFLAGS = -std=c++17 -Wall -Wextra -I include

TARGET   = build/QuanLyHangHoa

SRCS = src/ThietBi.cpp \
       src/DienThoai.cpp \
       src/MayTinh.cpp \
       src/TV.cpp \
       src/main.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)
	@echo "==> Bien dich thanh cong: $(TARGET)"

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build/
	@echo "==> Da xoa thu muc build/"

.PHONY: all run clean

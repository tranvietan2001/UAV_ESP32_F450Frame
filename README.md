# UAV ESP32 F450 Frame

Khung project nhúng cho drone sử dụng ESP32 và khung F450.
Project được tạo theo kiến trúc PlatformIO + Arduino, với các lớp:

- `src/main.cpp`: khởi tạo hệ thống.
- `include/app/` và `src/application/`: cấu hình và logic ứng dụng.
- `include/hal/` và `src/hal/`: truy cập phần cứng (I2C).
- `include/drivers/` và `src/drivers/`: driver cho BME280, BMI323 và GY271/QMC5883L.
- `include/tasks/` và `src/tasks/`: FreeRTOS task cảm biến.
- `examples/`: chương trình test riêng cho từng sensor.
- `test/`: smoke test toàn bộ sensor trên board.

## Phần cứng

- ESP32-WROOM-32 (ESP32 Dev Module).
- BME280: áp suất, nhiệt độ, độ ẩm.
- BMI323: accelerometer và gyroscope.
- GY271: module từ kế thông thường dùng chip QMC5883L.
- Bus I2C: SDA GPIO21, SCL GPIO22, tốc độ 400 kHz.

Các địa chỉ I2C mặc định:

| Cảm biến | Địa chỉ |
|---|---|
| BME280 | `0x76` (đổi sang `0x77` nếu module dùng địa chỉ đó) |
| BMI323 | `0x68` (hoặc `0x69`) |
| GY271/QMC5883L | `0x0D` |

Nối các chân 3.3V/5V, GND, SDA và SCL theo tài liệu module. Không để VIN 5V cấp trực tiếp vào chân logic của ESP32.

## Build và upload

```powershell
pio run
pio run --target upload
pio device monitor
```

Chạy test trên board:

```powershell
pio test -e esp32dev
```

Để test từng sensor, thay file `src/main.cpp` bằng nội dung tương ứng trong `examples/`, hoặc mở dự án trong PlatformIO rồi chọn example.
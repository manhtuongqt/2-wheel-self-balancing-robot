# Robot Cân Bằng Hai Bánh (Self-Balancing Robot)

Dự án triển khai robot tự cân bằng sử dụng giải thuật điều khiển PID kết hợp với bộ lọc Kalman để xử lý tín hiệu từ cảm biến MPU6050. Code được tổ chức theo cấu trúc modular, tối ưu cho việc bảo trì và mở rộng sau này.

## Đặc điểm kỹ thuật
- **Vi điều khiển**: Arduino (Uno/Nano)
- **Cảm biến**: MPU6050 (6-axis Accelerometer & Gyroscope)
- **Động cơ**: 2x DC Motor with L298N H-Bridge driver
- **Giải thuật lọc**: **Kalman Filter 1D** (Kết hợp bù trôi qua gyro và độ chính xác tĩnh của accel)
- **Giải thuật điều khiển**: **PID (Proportional-Integral-Derivative)**
- **Thời gian lấy mẫu (Sampling Time)**: 4ms (250Hz) - Tối ưu cho phản hồi thời gian thực.

---

## Kiến trúc phần mềm
Hệ thống được tổ chức thành các module riêng biệt:

1. **`Config.h`**: Định nghĩa tập trung tất cả Pinouts, hằng số PID và cấu hình hệ thống.
2. **`KalmanFilter`**: Lớp xử lý lọc nhiễu, ước lượng góc nghiêng chính xác từ IMU.
3. **`PIDController`**: Lớp điều khiển hồi tiếp, tính toán Throttle dựa trên sai số góc.
4. **`IMU` & `Motors`**: Các module trừu tượng hóa phần cứng, giúp tách biệt logic điều khiển với giao tiếp ngoại vi.

---

## Cơ sở lý thuyết

### 1. Bộ lọc Kalman (Kalman Filter)
Trong robotics, tín hiệu gia tốc kế (Accelerometer) thường bị nhiễu rung động cao, còn con quay hồi chuyển (Gyroscope) bị trôi (Drift) theo thời gian. Dự án sử dụng bộ lọc Kalman để dự đoán và hiệu chỉnh góc nghiêng $\theta$ dựa trên mô hình:
- **Predict**: $\theta_{k} = \theta_{k-1} + \Delta t \cdot \dot{\theta}_{k}$
- **Update**: $\theta_{k} = \theta_{k} + K(z_{k} - \theta_{k})$

### 2. Điều khiển PID
Giải thuật PID được cấu hình để duy trì góc nghiêng $\theta = 0^{\circ}$:
- **P**: Phản ứng nhanh với sai số hiện tại.
- **I**: Triệt tiêu sai số xác lập (Steady-state error).
- **D**: Giảm chấn, ngăn chặn hiện tượng dao động quá mức.
*Lưu ý: Đã áp dụng bộ lọc thông thấp cho thành phần Vi phân (Derivative) để tránh nhiễu tín hiệu.*

---

## Cài đặt và sử dụng
1. Tải project về máy (hoặc `git clone`).
2. Mở file `SelfBalancingRobot/SelfBalancingRobot.ino` bằng Arduino IDE.
3. Kết nối board và nạp code.
4. Giữ robot thẳng đứng trong quá trình hiệu chuẩn ban đầu (2-3 giây đầu tiên).

---

## Kết quả và hướng phát triển
- [x] Cân bằng ổn định tại chỗ.
- [ ] Tích hợp Bluetooth/Wifi điều khiển qua Smartphone.
- [ ] Nâng cấp lên điều khiển tối ưu LQR (Linear Quadratic Regulator).

---
**Tác giả**: [Mạnh Tường]

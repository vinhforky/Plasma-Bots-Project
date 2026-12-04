# 🤖 Plasma Bots – FANROC

> **Tiếng Việt** | [English](#-english)

---

## 🇻🇳 Tiếng Việt

### Giới thiệu đội

Xin chào! Chúng tôi là **Plasma Bots**, một đội robot học sinh tham gia cuộc thi **FANROC**.
Đội được thành lập với mong muốn được học hỏi, sáng tạo và thử thách bản thân qua việc tự tay thiết kế, lắp ráp và lập trình một robot thi đấu hoàn chỉnh.

Kho mã nguồn này lưu toàn bộ chương trình điều khiển robot của đội, cùng các thư viện cần thiết để bất kỳ ai cũng có thể nạp lại code và vận hành robot.

### 👥 Thành viên

| Họ và tên | Vai trò |
|-----------|---------|
| Chu Lê Huy | Đội trưởng |
| Lê Nhật Long | Lập trình, thiết kế |
| Cấn Văn Đức Vinh | Vibe Code, lên ý tưởng |
| Nguyễn Duy Nghĩa | Cơ khí, lắp ráp |
| Nguyễn Thị Hồng Hạnh | Giáo viên hướng dẫn |

**Trường / Đơn vị:** Trường THCS Thạch Thất 1 – Phân hiệu chính

### 🎯 Mục tiêu của đội

- Chế tạo một robot di chuyển linh hoạt, ổn định và dễ điều khiển.
- Rèn luyện kỹ năng làm việc nhóm, tư duy kỹ thuật và giải quyết vấn đề.
- Lan tỏa niềm đam mê STEM và robotics đến các bạn học sinh khác.
- Thi đấu hết mình, công bằng và học hỏi từ các đội bạn.

### 🛠️ Phần cứng

| Thành phần | Mô tả |
|------------|-------|
| Vi điều khiển | Bo mạch tương thích Arduino |
| Mạch điều khiển PWM | PCA9685 (giao tiếp I²C) – điều khiển động cơ và servo |
| Động cơ | 4 động cơ DC |
| Servo | 5 kênh servo (SERVO_1 → SERVO_5) |
| Tay cầm | Tay cầm không dây PS2 |
| Khác | Còi (buzzer), đèn LED, công tắc |

**Sơ đồ kênh PWM trên PCA9685:**

| Thiết bị | Kênh |
|----------|------|
| Động cơ 1 (A / B) | 2 / 3 |
| Động cơ 2 (A / B) | 4 / 5 |
| Động cơ 3 (A / B) | 7 / 6 |
| Động cơ 4 (A / B) | 1 / 0 |
| Servo 1 → 5 | 12, 11, 10, 9, 8 |

**Chân kết nối tay cầm PS2:**

| Tín hiệu | Chân |
|----------|------|
| DAT (DIN) | 7 |
| CMD (DOUT) | 2 |
| SEL (CS) | 10 |
| CLK | 6 |

### 🎮 Cách điều khiển

| Thao tác trên tay cầm PS2 | Hành động của robot |
|---------------------------|---------------------|
| Cần trái – đẩy lên / xuống | Tiến / lùi |
| Cần trái – đẩy trái / phải | Rẽ trái / rẽ phải |
| Thả cần trái | Dừng |
| Giữ nút **L2** | Servo 1 quay đến 90° |
| Nhả nút **L2** | Servo 1 trở về 0° |

### 📁 Cấu trúc thư mục

```
Plasma-Bots-Project/
├── Plasma_Bots/
│   ├── Plasma_Bots.ino      # Chương trình điều khiển chính
│   └── lib/                 # Thư viện cần cài đặt
│       ├── Adafruit_BusIO.zip
│       ├── Adafruit_PWMServoDriver.zip
│       └── PS2X_lib.zip
├── LICENSE
└── README.md
```

### 🚀 Hướng dẫn nạp code

1. Cài đặt [Arduino IDE](https://www.arduino.cc/en/software).
2. Mở Arduino IDE → **Sketch → Include Library → Add .ZIP Library...** và lần lượt thêm 3 file trong thư mục `Plasma_Bots/lib/`.
3. Mở file `Plasma_Bots/Plasma_Bots.ino`.
4. Chọn đúng loại bo mạch và cổng COM trong menu **Tools**.
5. Nhấn **Upload** để nạp chương trình.
6. Bật tay cầm PS2 – robot sẽ tự động kết nối và sẵn sàng thi đấu.

### 📜 Giấy phép

Dự án được phát hành theo giấy phép **GNU GPL v3.0** – xem chi tiết trong file [LICENSE](LICENSE).

---

## 🇬🇧 English

### About the team

Hello! We are **Plasma Bots**, a student robotics team competing in **FANROC**.
We came together to learn, create and challenge ourselves by designing, building and programming a complete competition robot with our own hands.

This repository holds our robot's full control program, along with the libraries needed so anyone can upload the code and run the robot.

### 👥 Team members

| Name | Role |
|------|------|
| Chu Lê Huy | Team captain |
| Lê Nhật Long | Programming, design |
| Cấn Văn Đức Vinh | Vibe coding, ideas |
| Nguyễn Duy Nghĩa | Mechanics, assembly |
| Nguyễn Thị Hồng Hạnh | Mentor teacher |

**School / Organization:** Thach That 1 Secondary School – Main Campus

### 🎯 Our goals

- Build a robot that moves smoothly, reliably and is easy to drive.
- Grow our teamwork, engineering mindset and problem-solving skills.
- Share our passion for STEM and robotics with other students.
- Compete with full effort and fair play, and learn from every other team.

### 🛠️ Hardware

| Component | Description |
|-----------|-------------|
| Microcontroller | Arduino-compatible board |
| PWM driver | PCA9685 (I²C) – drives the motors and servos |
| Motors | 4 DC motors |
| Servos | 5 servo channels (SERVO_1 → SERVO_5) |
| Controller | Wireless PS2 gamepad |
| Other | Buzzer, LEDs, switch |

**PCA9685 PWM channel map:**

| Device | Channel |
|--------|---------|
| Motor 1 (A / B) | 2 / 3 |
| Motor 2 (A / B) | 4 / 5 |
| Motor 3 (A / B) | 7 / 6 |
| Motor 4 (A / B) | 1 / 0 |
| Servo 1 → 5 | 12, 11, 10, 9, 8 |

**PS2 controller pins:**

| Signal | Pin |
|--------|-----|
| DAT (DIN) | 7 |
| CMD (DOUT) | 2 |
| SEL (CS) | 10 |
| CLK | 6 |

### 🎮 Controls

| PS2 controller input | Robot action |
|----------------------|--------------|
| Left stick – up / down | Drive forward / backward |
| Left stick – left / right | Turn left / right |
| Release left stick | Stop |
| Hold **L2** | Servo 1 moves to 90° |
| Release **L2** | Servo 1 returns to 0° |

### 📁 Project structure

```
Plasma-Bots-Project/
├── Plasma_Bots/
│   ├── Plasma_Bots.ino      # Main control program
│   └── lib/                 # Required libraries
│       ├── Adafruit_BusIO.zip
│       ├── Adafruit_PWMServoDriver.zip
│       └── PS2X_lib.zip
├── LICENSE
└── README.md
```

### 🚀 Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In Arduino IDE, go to **Sketch → Include Library → Add .ZIP Library...** and add each of the 3 files in `Plasma_Bots/lib/`.
3. Open `Plasma_Bots/Plasma_Bots.ino`.
4. Select the correct board and COM port under **Tools**.
5. Click **Upload**.
6. Turn on the PS2 controller – the robot pairs automatically and is ready to compete.

### 📜 License

This project is released under the **GNU GPL v3.0** – see [LICENSE](LICENSE) for details.

---

<p align="center"><b>Plasma Bots</b> – Build. Code. Compete. 🔥</p>

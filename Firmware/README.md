# FIRMWARE KIỂM TRA UNIT TEST PHẦN CỨNG

## MỤC LỤC

- [FIRMWARE KIỂM TRA UNIT TEST PHẦN CỨNG](#firmware-kiểm-tra-unit-test-phần-cứng)
  - [MỤC LỤC](#mục-lục)
  - [1. GIỚI THIỆU](#1-giới-thiệu)
  - [2. PHẠM VI FIRMWARE KIỂM TRA UNIT TEST](#2-phạm-vi-firmware-kiểm-tra-unit-test)
    - [2.1 Định nghĩa phạm vi](#21-định-nghĩa-phạm-vi)
    - [2.2 Phạm vi kiểm tra phần cứng](#22-phạm-vi-kiểm-tra-phần-cứng)
  - [3. ĐỐI TƯỢNG SỬ DỤNG](#3-đối-tượng-sử-dụng)
  - [4. TỔNG QUAN CHIẾN LƯỢC KIỂM TRA](#4-tổng-quan-chiến-lược-kiểm-tra)
    - [4.1 Nguyên tắc kiểm tra](#41-nguyên-tắc-kiểm-tra)
    - [4.2 Môi trường kiểm tra](#42-môi-trường-kiểm-tra)
    - [4.3 Quy trình kiểm tra chung](#43-quy-trình-kiểm-tra-chung)
    - [4.4 Cơ chế lựa chọn test case](#44-cơ-chế-lựa-chọn-test-case)
  - [5. QUY TRÌNH THỰC THI KIỂM TRA](#5-quy-trình-thực-thi-kiểm-tra)
    - [5.1 Quy trình tổng quát](#51-quy-trình-tổng-quát)
      - [Bước 1: Chuẩn bị môi trường](#bước-1-chuẩn-bị-môi-trường)
      - [Bước 2: Build và flash firmware](#bước-2-build-và-flash-firmware)
      - [Bước 3: Thực hiện kiểm tra](#bước-3-thực-hiện-kiểm-tra)
      - [Bước 4: Đánh giá kết quả](#bước-4-đánh-giá-kết-quả)
    - [5.2 Kết thúc kiểm tra](#52-kết-thúc-kiểm-tra)
  - [6. ĐÁNH GIÁ KẾT QUẢ KIỂM TRA](#6-đánh-giá-kết-quả-kiểm-tra)
    - [6.1 Tiêu chí đánh giá](#61-tiêu-chí-đánh-giá)
    - [6.2 Phân loại kết quả](#62-phân-loại-kết-quả)
    - [6.3 Ghi lại kết quả](#63-ghi-lại-kết-quả)
  - [7. CÁC TEST CASE ĐƯỢC HỖ TRỢ BỞI FIRMWARE](#7-các-test-case-được-hỗ-trợ-bởi-firmware)
    - [7.1 UT-003: Kiểm tra hoạt động cơ bản của MCU](#71-ut-003-kiểm-tra-hoạt-động-cơ-bản-của-mcu)
      - [7.1.1 Test case và tiêu chí chấp thuận](#711-test-case-và-tiêu-chí-chấp-thuận)
      - [7.1.2 Mục đích kiểm tra](#712-mục-đích-kiểm-tra)
      - [7.1.3 Biến cần thay đổi để thay đổi test case](#713-biến-cần-thay-đổi-để-thay-đổi-test-case)
      - [7.1.4 Phương pháp kiểm thử](#714-phương-pháp-kiểm-thử)
    - [7.2 UT-004: Kiểm tra IC CAN](#72-ut-004-kiểm-tra-ic-can)
      - [7.2.1 Test case và tiêu chí chấp thuận](#721-test-case-và-tiêu-chí-chấp-thuận)
      - [7.2.2 Mục đích kiểm tra](#722-mục-đích-kiểm-tra)
      - [7.2.3 Biến cần thay đổi để thay đổi test case](#723-biến-cần-thay-đổi-để-thay-đổi-test-case)
      - [7.2.4 Phương pháp kiểm thử](#724-phương-pháp-kiểm-thử)
    - [7.3 UT-005: Kiểm tra IC CAN cách ly](#73-ut-005-kiểm-tra-ic-can-cách-ly)
      - [7.3.1 Test case và tiêu chí chấp thuận](#731-test-case-và-tiêu-chí-chấp-thuận)
      - [7.3.2 Mục đích kiểm tra](#732-mục-đích-kiểm-tra)
      - [7.3.3 Biến cần thay đổi để thay đổi test case](#733-biến-cần-thay-đổi-để-thay-đổi-test-case)
      - [7.3.4 Phương pháp kiểm thử](#734-phương-pháp-kiểm-thử)
    - [7.4 UT-010: Kiểm tra điều khiển Relay bật/tắt](#74-ut-010-kiểm-tra-điều-khiển-relay-bậttắt)
      - [7.4.1 Test case và tiêu chí chấp thuận](#741-test-case-và-tiêu-chí-chấp-thuận)
      - [7.4.2 Mục đích kiểm tra](#742-mục-đích-kiểm-tra)
      - [7.4.3 Biến cần thay đổi để thay đổi test case](#743-biến-cần-thay-đổi-để-thay-đổi-test-case)
      - [7.4.4 Phương pháp kiểm thử](#744-phương-pháp-kiểm-thử)
    - [7.5 UT-011: Kiểm tra đèn LED cửa tủ](#75-ut-011-kiểm-tra-đèn-led-cửa-tủ)
      - [7.5.1 Test case và tiêu chí chấp thuận](#751-test-case-và-tiêu-chí-chấp-thuận)
      - [7.5.2 Mục đích kiểm tra](#752-mục-đích-kiểm-tra)
      - [7.5.3 Biến cần thay đổi để thay đổi test case](#753-biến-cần-thay-đổi-để-thay-đổi-test-case)
      - [7.5.4 Phương pháp kiểm thử](#754-phương-pháp-kiểm-thử)
    - [7.6 UT-012: Kiểm tra cơ chế đóng/mở cửa tủ](#76-ut-012-kiểm-tra-cơ-chế-đóngmở-cửa-tủ)
      - [7.6.1 Test case và tiêu chí chấp thuận](#761-test-case-và-tiêu-chí-chấp-thuận)
      - [7.6.2 Mục đích kiểm tra](#762-mục-đích-kiểm-tra)
      - [7.6.3 Biến cần thay đổi để thay đổi test case](#763-biến-cần-thay-đổi-để-thay-đổi-test-case)
      - [7.6.4 Phương pháp kiểm thử](#764-phương-pháp-kiểm-thử)
  - [8. LƯU Ý CHO NGƯỜI KIỂM TRA](#8-lưu-ý-cho-người-kiểm-tra)
    - [8.1 An toàn điện](#81-an-toàn-điện)
    - [8.2 Báo cáo lỗi](#82-báo-cáo-lỗi)
    - [8.3 Tham chiếu tài liệu](#83-tham-chiếu-tài-liệu)

---

## 1. GIỚI THIỆU

Tài liệu này mô tả firmware chuyên dụng được sử dụng để thực hiện kiểm tra đơn vị (unit test) cho các module phần cứng của board Phoenix Zone. Firmware này không phải là firmware hoạt động thông thường của sản phẩm, mà là công cụ kiểm tra kỹ thuật được thiết kế để xác minh chức năng của từng thành phần phần cứng một cách độc lập.

Firmware hỗ trợ sáu (6) trường hợp kiểm tra phần cứng đã được định nghĩa trước. Việc lựa chọn test case được thực hiện bằng cách chỉnh sửa mã nguồn và nạp lại firmware qua debugger.

Quá trình kiểm tra là thủ công và kết quả đánh giá dựa trên tiêu chí chấp nhận được định nghĩa trong tài liệu test riêng biệt.

---

## 2. PHẠM VI FIRMWARE KIỂM TRA UNIT TEST

### 2.1 Định nghĩa phạm vi

Firmware kiểm tra unit test này được thiết kế để:

- Kiểm tra chức năng của các module phần cứng riêng lẻ
- Cung cấp tín hiệu kích thích (stimulus) cho module đang được kiểm tra
- Tạo điều kiện cho người kiểm tra quan sát hành vi phần cứng
- Hỗ trợ giai đoạn phát triển và xác minh thiết kế phần cứng (EVT/DVT)

Firmware này **không** được thiết kế để:

- Thay thế firmware hoạt động chính của sản phẩm
- Thực hiện kiểm tra tích hợp hệ thống (system integration test)
- Tự động ghi lại hoặc báo cáo kết quả kiểm tra
- Chạy nhiều test case đồng thời
- Thay đổi test case trong runtime mà không cần rebuild

### 2.2 Phạm vi kiểm tra phần cứng

Bảng dưới đây liệt kê các test case được hỗ trợ bởi firmware:

| **Test ID** | **Tên Test Case**                      | **Module phần cứng được kiểm tra**     | **Trạng thái** |
|-------------|----------------------------------------|----------------------------------------|----------------|
| UT-003      | Kiểm tra hoạt động cơ bản của MCU      | MSPM0G3519 (GPIO, Timer)               | Hỗ trợ         |
| UT-004      | Kiểm tra IC CAN                        | TCAN844 (CAN transceiver)              | Hỗ trợ         |
| UT-005      | Kiểm tra IC CAN cách ly                | ISO1044BDR(Isolated CAN transceiver)   | Hỗ trợ         |
| UT-010      | Kiểm tra điều khiển Relay bật/tắt      | 4x Relay drivers                       | Hỗ trợ         |
| UT-011      | Kiểm tra đèn LED cửa tủ                | Door indicator LEDs                    | Hỗ trợ         |
| UT-012      | Kiểm tra cơ chế đóng/mở cửa tủ         | 4x Relay drivers                       | Hỗ trợ         |

---

## 3. ĐỐI TƯỢNG SỬ DỤNG

Tài liệu và firmware này dành cho các đối tượng sau:

- **Firmware Engineer**: Phát triển và maintain firmware kiểm tra, hiểu cơ chế hoạt động của test case
- **Hardware Engineer**: Sử dụng firmware để xác minh thiết kế phần cứng, debug lỗi board
- **QA/Test Engineer**: Thực hiện kiểm tra chất lượng phần cứng theo quy trình được định nghĩa

Người sử dụng được yêu cầu có kiến thức cơ bản về:

- Sử dụng debugger và IDE (Code Composer Studio)
- Đọc và hiểu mã nguồn C/Embedded C

---

## 4. TỔNG QUAN CHIẾN LƯỢC KIỂM TRA

### 4.1 Nguyên tắc kiểm tra

Firmware kiểm tra unit test tuân theo các nguyên tắc sau:

1. **Độc lập (Isolation)**: Mỗi test case kiểm tra một module phần cứng riêng biệt, tối thiểu hóa phụ thuộc vào các module khác

2. **Có thể lặp lại (Repeatability)**: Test case được thiết kế để có thể thực hiện nhiều lần với kết quả nhất quán

3. **Quan sát được (Observability)**: Hành vi của module phần cứng có thể được quan sát trực tiếp (visual, multimeter, oscilloscope) hoặc qua UART log

4. **Kiểm soát được (Controllability)**: Test case cung cấp khả năng kích thích module phần cứng theo cách có kiểm soát

### 4.2 Môi trường kiểm tra

Kiểm tra được thực hiện trong môi trường lab với các điều kiện sau:

- Board được cấp nguồn ổn định từ power supply có current limit
- Kết nối debugger (XDS110/XDS200) để nạp firmware
- Các thiết bị đo cần thiết: multimeter, oscilloscope, CAN analyzer (tùy test case)

### 4.3 Quy trình kiểm tra chung

Quy trình kiểm tra tuân theo các bước sau:

1. Lựa chọn test case cần thực hiện
2. Build firmware với test case đã chọn
3. Flash firmware vào MCU qua debugger
4. Chuẩn bị thiết bị đo và setup phần cứng
5. Power-on board và quan sát hành vi
6. Đánh giá kết quả dựa trên acceptance criteria
7. Ghi lại kết quả vào test report

---

### 4.4 Cơ chế lựa chọn test case

Test case được lựa chọn tại compile-time bằng cách chỉnh sửa giá trị biến test case tương ứng trong file mã nguồn `app_system.c`.

**Vị trí file**: `PHN_ZONE_FW_MSP3519/FW_Src/Src/app_system.c`


## 5. QUY TRÌNH THỰC THI KIỂM TRA

### 5.1 Quy trình tổng quát

Quy trình thực thi kiểm tra tuân theo các bước sau:

#### Bước 1: Chuẩn bị môi trường

- 1.1. Kiểm tra board không có hư hỏng vật lý (nứt, vỡ, component rơi)

- 1.2. Kết nối debugger (XDS110 hoặc XDS200) vào board

- 1.3. Kết nối power supply (12V, current limit 2A)

#### Bước 2: Build và flash firmware

- 2.1. Mở project `PHN_ZONE_FW_MSP3519` trong Code Composer Studio

- 2.2. Chỉnh sửa biến chứa test case tương ứng trong file `app_system.c`

- 2.3. Build project (Ctrl+B), đảm bảo không có lỗi biên dịch

- 2.4. Launch debug configuration (Run → Debug)

- 2.5. Firmware tự động được flash vào MCU

- 2.6. Resume execution (Run → Resume hoặc F8)

#### Bước 3: Thực hiện kiểm tra

- 3.1. Xác nhận test case đang chạy khớp với kỳ vọng

- 3.2. Thực hiện các thao tác kiểm tra cụ thể theo test case

- 3.3. Quan sát và ghi lại hành vi phần cứng

- 3.4. Sử dụng thiết bị đo (nếu cần) để xác minh tín hiệu điện

#### Bước 4: Đánh giá kết quả

- 4.1. So sánh hành vi quan sát được với acceptance criteria trong Test Checklist

- 4.2. Xác định kết quả: PASS hoặc FAIL

- 4.3. Ghi lại kết quả vào test report

- 4.4. Nếu FAIL, ghi lại hiện tượng lỗi chi tiết (log, ảnh, video)

### 5.2 Kết thúc kiểm tra

Sau khi hoàn thành kiểm tra:

1. Tắt nguồn board
2. Ngắt kết nối các thiết bị đo
3. Cập nhật test report với kết quả

---

## 6. ĐÁNH GIÁ KẾT QUẢ KIỂM TRA

### 6.1 Tiêu chí đánh giá

Kết quả kiểm tra được đánh giá dựa trên **Acceptance Criteria** được định nghĩa trong tài liệu **Test Checklist** riêng biệt cho từng test case.

Firmware **không** tự động xác định PASS/FAIL. Người kiểm tra chịu trách nhiệm đánh giá kết quả dựa trên:

- Quan sát trực tiếp (visual inspection)
- Đo lường bằng thiết bị (multimeter, oscilloscope, CAN analyzer)
- So sánh với expected behavior được mô tả trong Test Checklist

### 6.2 Phân loại kết quả

Kết quả kiểm tra được phân loại như sau:

| **Kết quả** | **Định nghĩa**                                                      |
|-------------|---------------------------------------------------------------------|
| **PASS**    | Module phần cứng hoạt động đúng theo acceptance criteria            |
| **FAIL**    | Module phần cứng không đáp ứng một hoặc nhiều acceptance criteria   |
| **N/A**     | Không thể thực hiện kiểm tra (thiếu thiết bị, board lỗi nặng, ...) |

### 6.3 Ghi lại kết quả

Kết quả kiểm tra phải được ghi lại trong test report với các thông tin sau:

- Test ID (UT-XXX)
- Board serial number / revision
- Firmware version
- Ngày và giờ thực hiện
- Người thực hiện
- Kết quả (PASS/FAIL/N/A)
- Ghi chú (nếu có lỗi hoặc quan sát bất thường)
- Ảnh/video (nếu cần thiết)

---

## 7. CÁC TEST CASE ĐƯỢC HỖ TRỢ BỞI FIRMWARE

### 7.1 UT-003: Kiểm tra hoạt động cơ bản của MCU

#### 7.1.1 Test case và tiêu chí chấp thuận

- **Test case**: UT-003
- **Tiêu chí chấp thuận**:
  - LED toggle với chu kỳ 1 giây (±5%)
  - Tần số đo bằng oscilloscope: 1 Hz ±5%

#### 7.1.2 Mục đích kiểm tra

Kiểm tra MCU MSPM0G3519 hoạt động cơ bản:
- GPIO có thể toggle bình thường
- Timer tạo ngắt chính xác

**Module phần cứng**: MSPM0G3519 MCU core, GPIO, Timer

#### 7.1.3 Biến cần thay đổi để thay đổi test case

Không cần thay đổi


#### 7.1.4 Phương pháp kiểm thử

**Kiểm tra bằng quan sát mắt thường**:
- Quan sát LED nhấp nháy với chu kỳ 1 giây ON → 1 giây OFF

**Kiểm tra chu kỳ bằng Oscilloscope**:
- Probe: GPIO pin điều khiển LED
- Đo tần số: 1 Hz ±5%
- Đo duty cycle: 50% ±5%

---

### 7.2 UT-004: Kiểm tra IC CAN

#### 7.2.1 Test case và tiêu chí chấp thuận

- **Test case**: UT-004
- **Tiêu chí chấp thuận**:
  - Openloop test: Bản tin truyền từ MCU tới CAN BUS giống với bản tin cấu hình trong Firmware
  - Differential voltage (dominant): 2.0V ±0.4V

#### 7.2.2 Mục đích kiểm tra

Kiểm tra IC CAN transceiver TCAN844:
- Khả năng transmit CAN frames

**Module phần cứng**: TCAN844 (CAN transceiver)

#### 7.2.3 Biến cần thay đổi để thay đổi test case

**File**: `PHN_ZONE_FW_MSP3519/FW_Src/Src/app_system.c`

**Biến test case**: `ut_can_tx_buffer`

```c
uint8_t ut_can_tx_buffer = 3;  // CAN transmit data for Gateway Module communication
```

**Cách thay đổi test case**:
Thay đổi test case bằng cách **thay đổi nội dung dữ liệu** của biến `ut_can_tx_buffer`. Giá trị này sẽ được sử dụng làm data payload trong CAN frame.

**Ví dụ thay đổi test case**:

| Giá trị ut_can_tx_buffer | Mô tả                         |
|--------------------------|-------------------------------|
| `0x03`                   | Test với data = 03            |
| `0x05`                   | Test với data = 05            |
| `0x07`                   | Test với data = 07            |

**Lưu ý**: Đây là biến duy nhất cần thay đổi cho test case này. Các tham số khác (CAN ID, DLC, bitrate) được cấu hình cố định trong code.

#### 7.2.4 Phương pháp kiểm thử

**Quan sát bằng CAN Analyzer**:
- Kết nối USB-CAN adapter vào CAN_H, CAN_L của board
- Mở phần mềm CAN analyzer
- Cấu hình: 500 kbps, Normal mode
- Quan sát CAN frame: ID=0x100, DLC=1, Data=[giá trị ut_can_tx_buffer]
- Kiểm tra: Data byte phải khớp với giá trị `ut_can_tx_buffer` trong code

**Oscilloscope**:
- **Probe**: Differential probe nối vào CAN_H và CAN_L
- **Cài đặt**:
  - Time/div: 10µs
  - Voltage/div: 1V
- **Đo lường**:
  - Differential voltage (dominant): 2.0V ±0.4V
  - Differential voltage (recessive): ~0V
- **Chế độ phân tích**: Sử dụng chế độ giải mã bản tin
- **Acceptance**: Signal levels đạt chuẩn CAN, bản tin giải mã phải khớp với giá trị `ut_can_tx_buffer` trong code
---

### 7.3 UT-005: Kiểm tra IC CAN cách ly

#### 7.3.1 Test case và tiêu chí chấp thuận

- **Test case**: UT-005
- **Tiêu chí chấp thuận**:
  - Openloop test: Bản tin truyền từ MCU tới CAN BUS giống với bản tin cấu hình trong Firmware
  - Differential voltage (dominant): 2.0V ±0.4V

#### 7.3.2 Mục đích kiểm tra

Kiểm tra IC CAN transceiver cách ly ISO1044BDR:
- Khả năng transmit CAN frames

**Module phần cứng**: ISO1044BDR (Isolated CAN transceiver)

#### 7.3.3 Biến cần thay đổi để thay đổi test case

**File**: `PHN_ZONE_FW_MSP3519/FW_Src/Src/app_system.c`

**Biến test case**: `ut_can_iso_tx_buffer`

```c
uint8_t ut_can_iso_tx_buffer = 3;  // CAN transmit data for Charger & Battery Module communication
```

**Cách thay đổi test case**:
Thay đổi test case bằng cách **thay đổi nội dung dữ liệu** của biến `ut_can_iso_tx_buffer`. Giá trị này sẽ được sử dụng làm data payload trong CAN frame.

**Ví dụ thay đổi test case**:

| Giá trị ut_can_iso_tx_buffer | Mô tả                         |
|------------------------------|-------------------------------|
| `0x03`                       | Test với data = 03            |
| `0x05`                       | Test với data = 05            |
| `0x07`                       | Test với data = 07            |

**Lưu ý**: Đây là biến duy nhất cần thay đổi cho test case này. Các tham số khác (CAN ID, DLC, bitrate) được cấu hình cố định trong code.

#### 7.3.4 Phương pháp kiểm thử

**Quan sát bằng CAN Analyzer**:
- Kết nối USB-CAN adapter vào CAN_H, CAN_L của board
- Mở phần mềm CAN analyzer
- Cấu hình: 500 kbps, Normal mode
- Quan sát CAN frame: ID=0x200, DLC=1, Data=[giá trị ut_can_iso_tx_buffer]
- Kiểm tra: Data byte phải khớp với giá trị `ut_can_iso_tx_buffer` trong code

**Oscilloscope**:
- **Probe**: Differential probe nối vào CAN_H và CAN_L
- **Cài đặt**:
  - Time/div: 10µs
  - Voltage/div: 1V
- **Đo lường**:
  - Differential voltage (dominant): 2.0V ±0.4V
  - Differential voltage (recessive): ~0V
- **Chế độ phân tích**: Sử dụng chế độ giải mã bản tin
- **Acceptance**: Signal levels đạt chuẩn CAN, bản tin giải mã phải khớp với giá trị `ut_can_iso_tx_buffer` trong code

---

### 7.4 UT-010: Kiểm tra điều khiển Relay bật/tắt

#### 7.4.1 Test case và tiêu chí chấp thuận

- **Test case**: UT-010
- **Tiêu chí chấp thuận**:
  - Nghe "click" cơ học mỗi khi relay đóng/mở (4 relay)
  - Chu kì bật/ tắt: 1s
  - Không có relay nào bị stuck (không toggle được)

#### 7.4.2 Mục đích kiểm tra

Kiểm tra 4 relay drivers:
- Khả năng bật/tắt relay coil
- Khả năng đóng/mở relay contacts

**Module phần cứng**: 4x Relay (RL1-RL4), Relay drivers, GPIO control pins (PA10-PA13)

#### 7.4.3 Biến cần thay đổi để thay đổi test case

**File**: `PHN_ZONE_FW_MSP3519/FW_Src/Src/app_system.c`

**Biến test case**: `ut_relay_id`

```c
gpio_id_e ut_relay_id = GPIO_MCU_RL1;  // Relay GPIO ID for hardware unit testing
```

**Cách thay đổi test case**:
Thay đổi test case bằng cách **thay đổi giá trị enum** của biến `ut_relay_id` để chọn relay cần test.

**Bảng giá trị test case (từ enum `gpio_id_e` trong `drv_config.h`)**:

| Giá trị enum      | Giá trị số | GPIO Pin | Mô tả            | Relay tương ứng |
|-------------------|------------|----------|------------------|------------------|
| `GPIO_MCU_RL1`    | 0          | -        | Control relay L1 | Relay 1          |
| `GPIO_MCU_RL2`    | 1          | -        | Control relay L2 | Relay 2          |
| `GPIO_MCU_RL3`    | 2          | -        | Control relay L3 | Relay 3          |
| `GPIO_MCU_RL4`    | 3          | -        | Control relay L4 | Relay 4          |

**Ví dụ sử dụng**:
```c
// Test Relay 1
gpio_id_e ut_relay_id = GPIO_MCU_RL1;

// Test Relay 2
gpio_id_e ut_relay_id = GPIO_MCU_RL2;

// Test Relay 3
gpio_id_e ut_relay_id = GPIO_MCU_RL3;

// Test Relay 4
gpio_id_e ut_relay_id = GPIO_MCU_RL4;
```

**Lưu ý**: 
- Đây là biến duy nhất cần thay đổi để chọn relay cần test
- Mỗi lần chỉ test 1 relay
- Để test tất cả 4 relay, cần thay đổi giá trị và rebuild/reflash firmware 4 lần

#### 7.4.4 Phương pháp kiểm thử

**Kiểm tra bằng quan sát và nghe**:
- Nghe tiếng "click" cơ học khi relay đóng/mở
- Chu kì bật/ tắt relay: 1s

**Kiểm tra bằng Oscilloscope**:
- Probe: GPIO control pin (PA10-PA13)
- Chu kì bật/ tắt relay: 1s

---

### 7.5 UT-011: Kiểm tra đèn LED cửa tủ

#### 7.5.1 Test case và tiêu chí chấp thuận

- **Test case**: UT-011
- **Tiêu chí chấp thuận**:
  - Đèn LED cửa tủ nhấp nháy xanh-đỏ luân phiên
  - Chu kì nháy LED 1s 

#### 7.5.2 Mục đích kiểm tra

Kiểm tra LED indicator cửa tủ:
- Khả năng bật/tắt LED
- Độ sáng đủ để nhìn thấy rõ ràng

**Module phần cứng**: LED RBG

#### 7.5.3 Biến cần thay đổi để thay đổi test case

**File**: `PHN_ZONE_FW_MSP3519/FW_Src/Src/app_system.c`

**Biến test case**: `ut_doorlight_id`

```c
door_light_id_e ut_doorlight_id = DOOR_LIGHT_1;  // Door light ID for hardware unit testing
```

**Cách thay đổi test case**:
Thay đổi test case bằng cách **thay đổi giá trị enum** của biến `ut_doorlight_id` để chọn LED cửa tủ cần test.

**Bảng giá trị test case (từ enum `door_light_id_e` trong `mid_config.h`)**:

| Giá trị enum   | Giá trị số | Mô tả        | LED tương ứng | GPIO Red    | GPIO Green  |
|----------------|------------|--------------|---------------|-------------|-------------|
| `DOOR_LIGHT_1` | 0          | Door light 1 | LED cửa 1     | GPIO_DL_1_R | GPIO_DL_1_G |
| `DOOR_LIGHT_2` | 1          | Door light 2 | LED cửa 2     | GPIO_DL_2_R | GPIO_DL_2_G |
| `DOOR_LIGHT_3` | 2          | Door light 3 | LED cửa 3     | GPIO_DL_3_R | GPIO_DL_3_G |
| `DOOR_LIGHT_4` | 3          | Door light 4 | LED cửa 4     | GPIO_DL_4_R | GPIO_DL_4_G |

**Ví dụ sử dụng**:
```c
// Test Door Light 1
door_light_id_e ut_doorlight_id = DOOR_LIGHT_1;

// Test Door Light 2
door_light_id_e ut_doorlight_id = DOOR_LIGHT_2;

// Test Door Light 3
door_light_id_e ut_doorlight_id = DOOR_LIGHT_3;

// Test Door Light 4
door_light_id_e ut_doorlight_id = DOOR_LIGHT_4;
```

**Lưu ý**: 
- Đây là biến duy nhất cần thay đổi để chọn LED cửa tủ cần test
- Mỗi door light có 2 LED: Red và Green
- Mỗi lần chỉ test 1 door light
- Để test tất cả 4 door lights, cần thay đổi giá trị và rebuild/reflash firmware 4 lần

#### 7.5.4 Phương pháp kiểm thử

**Kiểm tra bằng quan sát trực tiếp**:
- Quan sát LED sáng rõ ràng khi ON, tắt hoàn toàn khi OFF
- Kiểm tra LED nhấp nháy xanh đỏ luân phiên

**Kiểm tra bằng Oscilloscope**:
- Probe: Nối vào GPIO pins (PB0, PB1)
- Đo tần số blink: 1Hz ±10%

---

### 7.6 UT-012: Kiểm tra cơ chế đóng/mở cửa tủ

#### 7.6.1 Test case và tiêu chí chấp thuận

- **Test case**: UT-012
- **Tiêu chí chấp thuận**:
  - Nghe "click" cơ học mỗi khi relay đóng/mở (4 relay)
  - Chu kì bật/ tắt: 1s
  - Không có relay nào bị stuck (không toggle được)
  - Khoá cửa mở khi relay đóng (cấp nguồn cho khoá)

#### 7.6.2 Mục đích kiểm tra

Kiểm tra 4 relay cấp nguồn cho khoá cửa:
- Khả năng bật/tắt relay coil
- Khả năng đóng/mở relay contacts để cấp nguồn cho khoá
- Khoá cửa hoạt động khi được cấp nguồn

**Module phần cứng**: 4x Relay (RL1-RL4), Relay drivers, GPIO control pins, Door locks

#### 7.6.3 Biến cần thay đổi để thay đổi test case

**File**: `PHN_ZONE_FW_MSP3519/FW_Src/Src/app_system.c`

**Biến test case**: `ut_door_relay_id`

```c
gpio_id_e ut_door_relay_id = GPIO_CTRL_RL_L1;  // Door relay GPIO ID for hardware unit testing
```

**Cách thay đổi test case**:
Thay đổi test case bằng cách **thay đổi giá trị enum** của biến `ut_door_relay_id` để chọn relay điều khiển khoá cửa cần test.

**Bảng giá trị test case (từ enum `gpio_id_e` trong `drv_config.h`)**:

| Giá trị enum      | Giá trị số | GPIO Pin | Mô tả                      | Relay tương ứng | Khoá cửa    |
|-------------------|------------|----------|----------------------------|-----------------|-------------|
| `GPIO_CTRL_RL_L1` | 0          | -        | Control relay door lock 1  | Relay 1         | Khoá cửa 1  |
| `GPIO_CTRL_RL_L2` | 1          | -        | Control relay door lock 2  | Relay 2         | Khoá cửa 2  |
| `GPIO_CTRL_RL_L3` | 2          | -        | Control relay door lock 3  | Relay 3         | Khoá cửa 3  |
| `GPIO_CTRL_RL_L4` | 3          | -        | Control relay door lock 4  | Relay 4         | Khoá cửa 4  |

**Ví dụ sử dụng**:
```c
// Test Door Lock 1
gpio_id_e ut_door_relay_id = GPIO_CTRL_RL_L1;

// Test Door Lock 2
gpio_id_e ut_door_relay_id = GPIO_CTRL_RL_L2;

// Test Door Lock 3
gpio_id_e ut_door_relay_id = GPIO_CTRL_RL_L3;

// Test Door Lock 4
gpio_id_e ut_door_relay_id = GPIO_CTRL_RL_L4;
```

**Lưu ý**: 
- Đây là biến duy nhất cần thay đổi để chọn relay cần test
- Mỗi lần chỉ test 1 relay
- Để test tất cả 4 relay, cần thay đổi giá trị và rebuild/reflash firmware 4 lần

#### 7.6.4 Phương pháp kiểm thử

**Kiểm tra bằng quan sát và nghe**:
- Nghe tiếng "click" cơ học khi relay đóng/mở
- Chu kì bật/ tắt relay: 1s

**Kiểm tra bằng Oscilloscope**:
- Probe: GPIO control pin (PA10-PA13)
- Chu kì bật/ tắt relay: 1s

---

## 8. LƯU Ý CHO NGƯỜI KIỂM TRA

### 8.1 An toàn điện

- Luôn tắt nguồn trước khi kết nối hoặc ngắt kết nối thiết bị đo
- Kiểm tra polarity của power supply trước khi cấp nguồn
- Sử dụng power supply có current limit (2A) khi test prototype board
- Không chạm vào relay contacts khi đang có điện áp

### 8.2 Báo cáo lỗi

Khi phát hiện lỗi phần cứng hoặc firmware, báo cáo bao gồm:

- Test ID (UT-XXX)
- Board serial number và revision
- Firmware version
- Mô tả chi tiết hiện tượng lỗi
- UART log đầy đủ (text file)
- Ảnh hoặc video (nếu có)
- Oscilloscope waveform capture (nếu có)
- Điều kiện để tái hiện lỗi

Gửi báo cáo đến: Firmware Lead hoặc Hardware Lead

### 8.3 Tham chiếu tài liệu


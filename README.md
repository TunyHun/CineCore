# CineCore — Cinema Management System

> Ứng dụng quản lý rạp chiếu phim trên giao diện dòng lệnh (Console), được phát triển bằng C++17 theo mô hình lập trình hướng đối tượng (OOP).

CineCore hỗ trợ quản lý khách hàng, nhân viên, phim, phòng chiếu, lịch chiếu, đặt/hủy vé và thống kê doanh thu. Chương trình sử dụng các cấu trúc dữ liệu tự xây dựng và lưu dữ liệu dưới dạng tệp văn bản, không yêu cầu cơ sở dữ liệu hoặc thư viện bên ngoài.

**Ngôn ngữ giao diện:** Tiếng Anh · **Đơn vị tiền tệ:** USD

## Mục lục

- [1. Yêu cầu hệ thống](#1-yêu-cầu-hệ-thống)
- [2. Các chức năng](#2-các-chức-năng)
- [3. Hướng dẫn sử dụng](#3-hướng-dẫn-sử-dụng)
- [4. Lưu và nạp dữ liệu](#4-lưu-và-nạp-dữ-liệu)
- [5. Kiểm thử nhanh](#5-kiểm-thử-nhanh)
- [6. Xử lý lỗi thường gặp](#6-xử-lý-lỗi-thường-gặp)
- [7. Cấu trúc mã nguồn](#7-cấu-trúc-mã-nguồn)

## 1. Yêu cầu hệ thống

- Windows và Visual Studio có cài đặt bộ công cụ phát triển C++ (Desktop development with C++), hỗ trợ chuẩn **C++17** và thư viện `std::filesystem`.
- Quyền đọc và ghi tệp trong thư mục làm việc của chương trình.
- Không cần cài đặt thư viện bổ sung, kết nối Internet hay thiết lập database.

**Khởi chạy:** Giải nén toàn bộ tệp ZIP, mở tệp Solution (`.sln`) có sẵn bằng Visual Studio và nhấn **Ctrl + F5** để chạy chương trình. Không cần tạo lại project hoặc thêm thủ công các tệp mã nguồn.

## 2. Các chức năng

### Main Menu

```text
====================================
             CINECORE
     CINEMA MANAGEMENT SYSTEM
====================================
1. Customer Management
2. Staff Management
3. Movie Management
4. Room Management
5. Showtime Management
6. Ticket Management
7. Revenue & Statistics
8. Save Data
9. Load Data
0. Exit
====================================
```

Nhập số tương ứng với chức năng, rồi nhấn **Enter**. Trong các menu con, chọn `0` để quay về Main Menu. Khi xuất hiện thông báo `Press Enter To Continue...`, nhấn Enter để tiếp tục.

| Mục | Chức năng | Các thao tác |
|---|---|---|
| 1 | Customer Management | Thêm, cập nhật, xóa, tìm theo ID, xem danh sách, sắp xếp theo điểm tích lũy. |
| 2 | Staff Management | Thêm, cập nhật, xóa, đổi ca làm việc, tìm theo ID, xem danh sách. |
| 3 | Movie Management | Quản lý phim 2D/3D; thêm, cập nhật, xóa, tìm theo ID, tìm theo tên, xem và sắp xếp danh sách. |
| 4 | Room Management | Thêm, xóa, tìm phòng, xem danh sách và sơ đồ ghế, đổi loại ghế Standard/VIP. |
| 5 | Showtime Management | Thêm, cập nhật, xóa, tìm suất chiếu, xem danh sách, sơ đồ ghế và sắp xếp theo thời gian. |
| 6 | Ticket Management | Đặt vé, hủy vé, tìm vé theo ID và xem toàn bộ vé. |
| 7 | Revenue & Statistics | Báo cáo tổng doanh thu, doanh thu theo phim và theo suất chiếu. |
| 8 | Save Data | Lưu toàn bộ dữ liệu hiện tại xuống tệp. |
| 9 | Load Data | Nạp lại dữ liệu đã lưu. |
| 0 | Exit | Thoát chương trình; yêu cầu quyết định lưu nếu có thay đổi chưa lưu. |

## 3. Hướng dẫn sử dụng

### 3.1. Chuẩn bị dữ liệu ban đầu

Nếu chạy với một hệ thống trống, nên thực hiện theo thứ tự sau:

1. **Customer Management → Add Customer:** tạo khách hàng với ID, họ tên và số điện thoại.
2. **Staff Management → Add Staff:** tạo nhân viên và chọn ca Morning, Afternoon hoặc Evening (không bắt buộc để đặt vé).
3. **Movie Management → Add Movie:** chọn phim 2D hoặc 3D, nhập ID, tên, thể loại và thời lượng. Với phim 3D, nhập thêm phụ phí kính và định dạng âm thanh.
4. **Room Management → Add Room:** tạo phòng chiếu, nhập số hàng và số cột.
5. **Room Management → Set VIP Seat:** cấu hình ghế VIP nếu cần, trước khi tạo suất chiếu.
6. **Showtime Management → Add Showtime:** chọn phim và phòng đã tạo, nhập ngày chiếu, giờ bắt đầu, thời lượng lịch chiếu và giá vé cơ bản.
7. **Ticket Management → Book Ticket:** bắt đầu đặt vé.

### 3.2. Quy ước nhập dữ liệu

| Dữ liệu | Quy ước | Ví dụ |
|---|---|---|
| ID | Dùng chữ cái tiếng Anh và chữ số, không có khoảng trắng; không trùng trong cùng nhóm đối tượng. | `M001`, `R001`, `T001` |
| Số điện thoại | Chỉ chứa chữ số. | `0901234567` |
| Ngày | `YYYY-MM-DD` | `2027-01-15` |
| Giờ | `HH:MM`, định dạng 24 giờ | `18:30` |
| Thời lượng | Số nguyên dương, tính bằng phút; thời lượng lịch chiếu không nhỏ hơn thời lượng phim. | `120` |
| Giá và phụ phí | Số không âm, dùng dấu chấm cho phần thập phân, không nhập ký hiệu tiền tệ. | `10.50` |
| Phòng chiếu | 1–26 hàng và 1–99 cột. | 3 hàng, 5 cột |
| Vị trí ghế | Nhập chữ cái in hoa của hàng và số cột ở hai lời nhắc riêng. | `B`, sau đó `3` |
| Xác nhận | `Y` (Yes) hoặc `N` (No). | `Y` |

Không sử dụng ký tự phân cách `|` trong các trường văn bản.

### 3.3. Sơ đồ ghế

```text
===== SCREEN =====

    1  2  3  4  5
A  [O][O][O][O][O]
B  [O][V][V][O][O]
C  [O][O][X][O][O]
```

| Ký hiệu | Ý nghĩa |
|---|---|
| `[O]` | Ghế Standard còn trống |
| `[V]` | Ghế VIP còn trống |
| `[X]` | Ghế đã được đặt |

Sơ đồ phòng chiếu xác định loại ghế; sơ đồ của từng suất chiếu phản ánh tình trạng đặt ghế riêng của suất đó. Việc thay đổi loại ghế trong phòng **không cập nhật các suất chiếu đã tạo trước đó**.

### 3.4. Đặt vé (Book Ticket)

Tại Main Menu, chọn `6` → `1`, sau đó:

1. Nhập Ticket ID mới và Customer ID đã đăng ký.
2. Chọn phim từ danh sách.
3. Chọn suất chiếu còn chỗ thuộc phim vừa chọn.
4. Xem sơ đồ và chọn vị trí ghế còn trống.
5. Chọn loại vé hoặc nhập phụ phí VIP theo loại ghế. Với vé Student, xác nhận đã kiểm tra thẻ sinh viên.
6. Kiểm tra thông tin tại màn hình **PAYMENT**.
7. Nhập `Y` tại `Confirm Payment?` để hoàn tất, hoặc `N` để hủy thao tác.

Nếu thành công, chương trình hiển thị **BOOKING SUCCESSFUL** kèm thông tin vé (khách hàng, tên phim, ngày giờ, phòng, ghế, loại vé, giá tiền và trạng thái). Ghế được đánh dấu đã đặt và khách hàng được cộng **10 điểm tích lũy**.

### 3.5. Giá vé

Gọi giá cơ bản của suất chiếu là **B**, phụ phí kính 3D là **G** (bằng 0 đối với phim 2D) và phụ phí VIP là **V**.

| Loại vé | Điều kiện | Giá vé |
|---|---|---|
| Standard | Ghế Standard | B + G |
| Student | Ghế Standard, đã xác minh thẻ sinh viên | 0.8 × B + G |
| VIP | Ghế VIP | B + G + V |

Vé Student giảm **20% giá cơ bản**, không giảm phụ phí kính. Giá vé và doanh thu được hiển thị bằng USD với hai chữ số thập phân.

### 3.6. Hủy vé (Cancel Ticket)

1. Chọn `6` → `2` từ Main Menu.
2. Nhập Ticket ID của vé đang hoạt động.
3. Kiểm tra thông tin vé và số tiền hoàn trả.
4. Nhập `Y` để xác nhận hủy.

Vé chuyển sang trạng thái `Cancelled`, ghế được giải phóng, khách hàng bị trừ 10 điểm và toàn bộ giá vé được loại khỏi doanh thu thực thu. Vé đã hủy vẫn được giữ trong lịch sử; không thể hủy lần thứ hai hoặc tái sử dụng ID của vé đó.

### 3.7. Thống kê doanh thu

Chọn `7` tại Main Menu:

- `1. Print Revenue Report`: tổng số vé, số vé đang hoạt động, số vé đã hủy, tổng doanh thu, giá trị vé đã hủy và doanh thu thực thu.
- `2. Revenue By Movie`: doanh thu thực thu theo Movie ID.
- `3. Revenue By Showtime`: doanh thu thực thu theo Showtime ID.

**Net Revenue = Gross Revenue − Cancelled Revenue.**

Doanh thu thực thu chỉ tính các vé chưa bị hủy. Chức năng thanh toán/hoàn tiền là mô phỏng nghiệp vụ trong chương trình, không thực hiện giao dịch tài chính bên ngoài.

## 4. Lưu và nạp dữ liệu

### 4.1. Cơ chế khởi động

CineCore kiểm tra thư mục làm việc ngay khi khởi động:

| Trạng thái | Hành vi |
|---|---|
| Có thư mục `data/` hợp lệ, đủ tệp | Tự động nạp dữ liệu đã lưu, hiển thị `Data Loaded Successfully.` |
| Không có `data/`, cũng không có thư mục giao dịch còn sót | Khởi tạo hệ thống trống, hiển thị `No Saved Data Found.` |
| Có dữ liệu không hợp lệ, thiếu tệp hoặc còn `data_tmp/`, `data_backup/` | Thông báo lỗi khởi tạo và dừng, tránh tiếp tục với dữ liệu không nhất quán. |

**Không cần tự tạo thư mục `data/` khi chạy lần đầu.** Thư mục này được tạo trong lần lưu thành công đầu tiên.

### 4.2. Cấu trúc dữ liệu

Sau khi lưu, chương trình tạo sáu tệp văn bản:

```text
data/
├── customers.txt    # Khách hàng và điểm tích lũy
├── staffs.txt       # Nhân viên và ca làm việc
├── movies.txt       # Thông tin phim 2D/3D
├── rooms.txt        # Phòng chiếu và loại ghế
├── showtimes.txt    # Suất chiếu, giá cơ bản và trạng thái ghế
└── tickets.txt      # Vé và lịch sử hủy vé
```

Mỗi dòng là một bản ghi, các trường được phân cách bằng ký tự `|`. Các tệp có mối liên hệ với nhau, vì vậy cần sao lưu hoặc khôi phục **toàn bộ thư mục** thay vì từng tệp riêng lẻ.

### 4.3. Lưu dữ liệu (Save Data)

- Chọn `8. Save Data` từ Main Menu để lưu toàn bộ dữ liệu.
- Thông báo `Data Saved Successfully.` xác nhận thao tác lưu.
- Trạng thái `Data Status: Unsaved Changes` cho biết có thay đổi chưa lưu. Sau khi lưu thành công, trạng thái trở về `Saved`.

Chương trình kiểm tra tính nhất quán trước khi lưu, ghi bộ dữ liệu mới vào `data_tmp/`, đổi tên bộ cũ (nếu có) thành `data_backup/`, sau đó chuyển bộ mới thành `data/`. Thư mục dự phòng tạm được xóa khi quá trình hoàn tất bình thường. Nếu phát sinh lỗi khi ghi/đổi tên, chương trình cố gắng khôi phục bộ dữ liệu trước đó.

> CineCore **không tự động lưu sau mỗi thao tác**. Nên lưu thường xuyên và thoát bằng menu thay vì đóng cửa sổ Console đột ngột.

### 4.4. Nạp lại dữ liệu (Load Data)

Chọn `9. Load Data` để đọc lại bộ dữ liệu đã lưu. Nếu có thay đổi chưa lưu, chương trình hỏi có muốn bỏ các thay đổi đó hay không. Chỉ khi nạp và kiểm tra thành công, dữ liệu mới thay thế dữ liệu đang làm việc trong bộ nhớ.

### 4.5. Thoát chương trình

Khi chọn `0. Exit` và có thay đổi chưa lưu:

| Lựa chọn | Hành vi |
|---|---|
| 1. Save And Exit | Lưu dữ liệu rồi thoát nếu lưu thành công. |
| 2. Exit Without Saving | Thoát và bỏ các thay đổi chưa lưu. |
| 0. Back To Main Menu | Quay lại chương trình. |

### 4.6. Chạy lại từ đầu (Reset Data)

Để kiểm thử CineCore với hệ thống hoàn toàn mới:

1. Thoát chương trình.
2. Mở đúng Working Directory đang chứa `data/`.
3. Nếu cần giữ dữ liệu cũ, sao chép toàn bộ `data/` sang một vị trí an toàn.
4. Xóa **cả thư mục `data/`** (hoặc đổi tên thành `data_saved/` để giữ lại).
5. Nếu có `data_tmp/` hoặc `data_backup/` còn sót lại, sao lưu và kiểm tra trước khi di chuyển chúng khỏi Working Directory.
6. Chạy lại chương trình. CineCore sẽ khởi tạo hệ thống trống; thư mục `data/` mới được tạo khi chọn lưu.

> **Cảnh báo:** Xóa thư mục dữ liệu sẽ làm mất bộ dữ liệu đã lưu nếu không có bản sao. Không chỉ xóa các tệp bên trong rồi để lại thư mục `data/` rỗng, bởi chương trình sẽ cố nạp đủ sáu tệp và có thể báo lỗi. Không xóa bất kỳ tệp mã nguồn nào.

Để sử dụng lại bộ dữ liệu cũ, thoát chương trình, sao lưu bộ hiện tại nếu cần, rồi đưa toàn bộ thư mục dữ liệu cũ trở lại đúng vị trí với tên `data/`.

## 5. Kiểm thử nhanh

Kịch bản dưới đây dùng dữ liệu minh họa để kiểm tra vòng đời đặt/hủy vé và lưu/nạp. Thực hiện trên một Working Directory trống hoặc bộ dữ liệu riêng.

| Bước | Thao tác | Dữ liệu mẫu |
|---|---|---|
| 1 | `1 → 1`: Add Customer | ID `C001`, tên `Demo Customer`, SĐT `0901234567` |
| 2 | `2 → 1`: Add Staff | ID `E001`, tên `Demo Staff`, SĐT `0907654321`, Morning (`1`) |
| 3 | `3 → 1`: Add Movie | 2D (`1`), ID `M001`, tên `Demo Movie`, thể loại `Adventure`, 120 phút |
| 4 | `4 → 1`: Add Room | ID `R001`, 3 hàng, 5 cột |
| 5 | `4 → 3`: Set VIP Seat | Phòng `R001`, ghế B2, chọn VIP (`2`) |
| 6 | `5 → 1`: Add Showtime | `S001`, phim `M001`, phòng `R001`, ngày `2027-01-15`, giờ `18:30`, 120 phút, giá `10` USD |
| 7 | `6 → 1`: Book Ticket | `T001`, khách `C001`, phim `M001`, suất `S001`, ghế A1, Standard (`1`), xác nhận `Y` |
| 8 | `6 → 1`: Book Ticket | `T002`, cùng khách/phim/suất, ghế A2, Student (`2`), xác minh `Y`, xác nhận `Y` |
| 9 | `6 → 1`: Book Ticket | `T003`, cùng khách/phim/suất, ghế B2, phụ phí VIP `3` USD, xác nhận `Y` |
| 10 | `7 → 1`: Revenue Report | 3 vé hoạt động, doanh thu thực thu 31.00 USD |
| 11 | `6 → 2`: Cancel Ticket | `T002`, xác nhận `Y` |
| 12 | `7 → 1`: Revenue Report | 2 vé hoạt động, 1 vé hủy, doanh thu thực thu 23.00 USD |
| 13 | `8`: Save Data, sau đó `0`: Exit | Sáu tệp xuất hiện trong `data/` |
| 14 | Chạy lại chương trình | Dữ liệu tự động được nạp; doanh thu và trạng thái vé được giữ nguyên |

**Kết quả mong đợi sau bước 11:**

| Chỉ tiêu | Kết quả |
|---|---:|
| Tổng số vé trong lịch sử | 3 |
| Vé đang hoạt động | 2 |
| Vé đã hủy | 1 |
| Gross Revenue | 31.00 USD |
| Cancelled Revenue | 8.00 USD |
| Net Revenue | 23.00 USD |
| Điểm tích lũy của C001 | 20 |

Ghế A1 và B2 hiển thị `[X]`, ghế A2 trở về `[O]`. Có thể kiểm tra thêm bằng cách thử đặt ghế A1 lần nữa với ID mới (chương trình từ chối) hoặc tìm vé `T002` (trạng thái `Cancelled`).

## 6. Xử lý lỗi thường gặp

| Hiện tượng / thông báo | Cách xử lý |
|---|---|
| Không biên dịch được `std::filesystem` | Kiểm tra trình biên dịch và bật C++17 trở lên. |
| Lỗi linker / undefined reference | Kiểm tra đã giải nén đầy đủ các tệp của solution và project chưa. |
| `No Saved Data Found.` dù đã lưu trước đó | Kiểm tra Working Directory và vị trí thực tế của thư mục `data/`. |
| `Cannot Open Input File` | Kiểm tra đủ sáu tệp trong `data/` và quyền đọc. Nếu muốn bắt đầu mới, làm theo mục 4.6. |
| `Unresolved File Transaction` | Có thư mục `data_tmp/` hoặc `data_backup/` còn sót. Thoát chương trình, sao lưu tất cả các bộ dữ liệu, xác định bộ dữ liệu đầy đủ cần giữ và khôi phục nó thành `data/`; chuyển các thư mục giao dịch còn lại ra ngoài thư mục làm việc. Không xóa mù quáng bản dự phòng. |
| `Save Failed` | Kiểm tra quyền ghi, dung lượng đĩa và các thư mục giao dịch còn sót. Chỉ thoát sau khi xác nhận đã lưu hoặc chấp nhận bỏ thay đổi. |
| ID đã tồn tại hoặc không tìm thấy | Kiểm tra ID đã nhập và tạo đối tượng cần tham chiếu trước. |
| `Showtime Conflict` | Chọn phòng hoặc thời gian khác để tránh lịch chiếu trùng nhau. |
| `Seat Is Already Booked` | Chọn ghế còn trống trong suất chiếu. |
| Không thể xóa một khách hàng/phim/phòng/suất chiếu | Đối tượng đang được tham chiếu bởi dữ liệu khác. Kiểm tra các liên kết; lịch sử vé đã hủy vẫn có thể ngăn việc xóa. |

## 7. Cấu trúc mã nguồn

| Thành phần | Vai trò |
|---|---|
| `main.cpp` | Điểm bắt đầu chương trình. |
| `CCinemaApp` | Giao diện Console, menu, nhập liệu và điều phối thao tác người dùng. |
| `CCinemaManager` | Quản lý đối tượng, xử lý nghiệp vụ, kiểm tra tính nhất quán, thống kê và lưu/nạp dữ liệu. |
| `CMyString`, `CMyArray<T>`, `CMyMatrix<T>` | Các cấu trúc dữ liệu tự xây dựng phục vụ lưu trữ và xử lý. |
| `CPerson`, `CCustomer`, `CStaff` | Nhóm đối tượng con người. |
| `CMovie`, `C2DMovie`, `C3DMovie` | Nhóm đối tượng phim. |
| `CRoom`, `CSeat`, `CShowtime` | Phòng, ghế và lịch chiếu. |
| `CTicket`, `CStandardTicket`, `CVIPTicket`, `CStudentTicket` | Các loại vé và phương thức tính giá đa hình. |
| `IPrintable`, `ISerializable` | Interface cho việc hiển thị thông tin và chuyển đổi dữ liệu lưu trữ. |
| `MovieFactory`, `TicketFactory` | Khôi phục đúng loại đối tượng phim/vé từ dữ liệu văn bản. |
| `InputUtils`, `DateTimeUtils`, `FileUtils`, `SeatMapUtils`, `MoneyUtils` | Các tiện ích nhập liệu, ngày giờ, tệp, sơ đồ ghế và định dạng tiền tệ. |
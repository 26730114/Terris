# Bảng ca kiểm thử — Terris [E7-S1, E8-S3]

Tài liệu ca kiểm thử cho các chức năng của dự án `Terris` (`Tetris.cpp` trên nhánh `main`, cập nhật `07/12/2026` sau khi gộp PR `#1`–`#5`), đối chiếu trực tiếp với các thẻ Story trên bảng Trello nhóm.

## 1. Cách chạy bộ kiểm thử tự động

```bash
g++ -Wall -Wextra -std=c++17 tests/test_tetris.cpp -o /tmp/test_tetris && /tmp/test_tetris
```

Kết quả mong đợi: `ALL_TETRIS_TESTS_PASSED (10/10)` và không sinh tệp `highscore.txt` dư trong thư mục làm việc.

## 2. Danh sách ca kiểm thử và kết quả

| Mã ca | Thẻ Trello | Chức năng | Điều kiện / Thao tác | Kết quả mong đợi | Kết quả thực tế | Kết quả |
|---|---|---|---|---|---|---|
| TC-01 | E3-S1, E3-S2 | Va chạm & biên bảng 10×20 (`fits`) | Đặt khối O ở biên trái (`x=-1`), biên phải (`x=W-1`), đáy (`y=H-1`) và đè lên ô đã khóa | Trả về `false` khi vượt biên hoặc đè ô; `true` khi hợp lệ | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-02 | E3-S2 | Xoay khối 90° (`rotate`) | Xoay khối T ở vùng trống; xoay khối I khi cột bên cạnh đã bị chặn | Xoay 90° khi đủ chỗ; giữ nguyên hình cũ khi bị chặn | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-03 | E3-S3 | Khóa khối & xóa hàng đơn / không liên tiếp (`lockPiece`) | Lấp đầy 1 hàng đáy, sau đó thử lấp đầy 2 hàng không liên tiếp (`H-1` và `H-3`) | Xóa đúng các hàng đầy, bảo toàn và dồn đúng hàng lẻ phía trên, cộng `100` và `300` điểm | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-04 | E3-S3 | Xóa 4 hàng liên tiếp — Tetris (`lockPiece`) | Lấp đầy 4 hàng đáy liên tiếp rồi khóa khối | Xóa cả 4 hàng, `totalLines=4`, `score=800` ở `level=1` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-05 | E5-S1 | Bảng điểm xóa hàng theo level (`calcLineScore`) | Kiểm tra `0..5` hàng và giá trị âm ở `level=2` | Trả về `0, 200, 600, 1000, 1600`; chặn biên an toàn với số âm và `>4` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-06 | E5-S1 | Điểm rơi chậm & thả nhanh (`addDropScore`) | Rơi chậm `3` ô (`+1/ô`), thả nhanh `5` ô (`+2/ô`), thử giá trị `<= 0` | Cộng đúng `3` và `10` điểm (`score=13`); bỏ qua khi `cells <= 0` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-07 | E5-S2 | Cấp độ & tốc độ rơi (`calcLevel`, `getDropTicks`) | Kiểm tra mốc `0, 9, 10, 25` hàng; tốc độ ở `level 1, 5, 9, 15` | Tăng `1` level mỗi `10` hàng; `getDropTicks` giảm từ `10` xuống sàn tối thiểu `2` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-08 | E5-S3 | Phát hiện thua — Top out (`spawn`) | Lấp đầy 2 hàng trên cùng của bảng rồi gọi `spawn()` | `spawn()` trả về `false` kích hoạt trạng thái `gameOver` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-09 | E5-S3 | Chơi lại & đặt lại trạng thái (`resetGame`) | Đặt `score=999, level=4, totalLines=35, gameOver=true`, gọi `resetGame()` | Xóa sạch bảng, `score=0, level=1, totalLines=0, gameOver=false`, sinh khối mới hợp lệ | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-10 | E4-S3 | Ô Tiếp theo (`Next`) và ô Giữ (`Hold`) | Quan sát khối sắp ra; bấm phím Hold 2 lần liên tiếp trong cùng 1 lượt rơi | `Next` khớp khối kế tiếp; `Hold` chỉ đổi tối đa 1 lần mỗi lượt | Chưa có trên `main`; thẻ `[E4-S3]` đang ở cột `Cần làm` trên Trello | Không đạt (chờ tích hợp E4-S3) |
| TC-11 | E5-S4 | Lưu/đọc điểm cao (`highscore.txt`) | Lưu điểm cao mới, thử điểm thấp hơn; đọc tệp thiếu, rỗng, chữ lạ, số âm, tràn số | Giữ điểm cao nhất; tệp thiếu/hỏng/âm trả `0`; số vượt ngưỡng kẹp ở `INT_MAX` | Khớp mong đợi sau khi gộp PR `#4` (`test_tetris.cpp`) | Đạt |
| TC-12 | E3-S4 | Bộ sinh khối túi 7 (`7-bag`) | Sinh liên tiếp 14 khối và thống kê tần suất 7 loại khối | Mỗi chu kỳ 7 khối xuất hiện đủ 7 hình I, O, T, S, Z, J, L | Hiện `spawn()` dùng `rand() % 7`; thẻ `[E3-S4]` ở cột `Cần làm` trên Trello | Không đạt (chờ tích hợp E3-S4) |
| TC-13 | E4-S1, E4-S2, E4-S4 | Điều khiển không chặn, màu ANSI, Ghost & Hard drop | Bấm `a/d/w/s/r/q`, kiểm tra màu 7 khối, bóng khối và phím thả nhanh | Phím phản hồi ngay, khôi phục terminal khi thoát; hiển thị đủ màu, bóng và thả nhanh | Đã có đọc phím không chặn `a/d/w/s/r/q` & `stty sane`; màu ANSI, Ghost, phím Space chờ `[E4-S2]`, `[E4-S4]` (`Cần làm`) | Không đạt (mới đạt phần khung E4-S1) |
| TC-14 | E6-S1, E6-S2, E6-S3 | Màn hình bắt đầu, tạm dừng & kết thúc | Mở menu bắt đầu/hướng dẫn, bấm tạm dừng và kiểm tra màn hình khi thua | Chọn được menu, tạm dừng dừng rơi khối, màn hình kết thúc cho chơi lại/thoát | Đã có thông báo `Game Over` kèm `Score`/`High Score` và phím `R/Q`; menu & tạm dừng chờ `E6` (`Cần làm`) | Không đạt (mới đạt dòng kết thúc E5-S3/S4) |

## 3. Tổng hợp lỗi đã sửa và hạng mục theo dõi

- **Đã sửa và xác nhận Đạt (10/14 ca — toàn bộ các PR `#1`–`#5` đã gộp vào `main`):**
  1. Xung đột luồng kết thúc ván (`[E5-S3]`) và lưu điểm cao khi thoát (`[E5-S4]`) trong `Tetris.cpp` — đã giải quyết tại commit `eb6101e` trước khi gộp PR `#4`.
  2. Chống lỗi đọc tệp `highscore.txt` thiếu, rỗng, sai định dạng, âm hoặc tràn số `int` trong `loadHighScore()` (`2704628`, xác nhận bởi `TC-11`).
  3. Cô lập đường dẫn `HIGHSCORE_FILE` sang tệp tạm `/tmp/terris_test_highscore.txt` khi chạy `tests/test_tetris.cpp` để không tạo tệp rác trong thư mục nguồn và bổ sung kiểm thử hàng không liên tiếp (`TC-03`) cùng điểm cao (`TC-11`).
- **Đang chờ tích hợp bản `v1.0-rc` (`[E2-S4]`) theo đúng trạng thái `Cần làm` trên Trello (4/14 ca):** `TC-10` (`[E4-S3]`), `TC-12` (`[E3-S4]`), `TC-13` (`[E4-S2]`, `[E4-S4]`), `TC-14` (`[E6-S1]`–`[E6-S3]`).

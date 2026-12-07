# Bảng ca kiểm thử — Terris [E7-S1]

Tài liệu ca kiểm thử cho các chức năng trong `Tetris.cpp` (nhánh `main` tại thời điểm kiểm thử `07/12/2026`).

## 1. Cách chạy bộ kiểm thử tự động

```bash
g++ -Wall -Wextra -std=c++17 tests/test_tetris.cpp -o /tmp/test_tetris && /tmp/test_tetris
```

## 2. Danh sách ca kiểm thử

| Mã ca | Chức năng | Điều kiện / Thao tác | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
|---|---|---|---|---|---|
| TC-01 | Va chạm & biên (`fits`) | Đặt khối ở biên trái (`x=-1`), biên phải (`x=W-1`), đáy (`y=H-1`) và ô đã có gạch | Trả về `false` khi vượt biên hoặc đè ô; `true` khi hợp lệ | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-02 | Xoay khối (`rotate`) | Xoay khối T ở vùng trống; xoay khối I khi bị vật cản chặn ở mọi vị trí dịch tường | Xoay 90° khi đủ chỗ; giữ nguyên hình cũ khi bị chặn | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-03 | Xóa 1 hàng (`lockPiece`) | Lấp đầy hàng đáy (`H-1`), có 1 ô ở hàng `H-2`, khóa khối | Xóa hàng đáy, dồn hàng trên xuống, `totalLines=1`, `score=100` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-04 | Xóa 4 hàng (`lockPiece`) | Lấp đầy 4 hàng liên tiếp ở đáy, khóa khối | Xóa cả 4 hàng, `totalLines=4`, `score=800` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-05 | Tính điểm xóa hàng (`calcLineScore`) | Kiểm tra `0..5` hàng và số âm ở `level=2` | `0, 200, 600, 1000, 1600`, giới hạn tối đa 4 hàng | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-06 | Tính điểm rơi (`addDropScore`) | Rơi mềm (`+1/ô`), thả nhanh (`+2/ô`), giá trị `<= 0` | Cộng đúng điểm; bỏ qua khi `cells <= 0` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-07 | Cấp độ & tốc độ (`calcLevel`, `getDropTicks`) | Kiểm tra ở `0, 9, 10, 25` hàng; `level 1, 5, 9, 15` | Tăng 1 level mỗi 10 hàng; `getDropTicks` giảm dần, tối thiểu `2` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-08 | Điều kiện thua (`spawn`) | Lấp đầy 2 hàng trên cùng rồi gọi `spawn()` | `spawn()` trả về `false` báo Game Over | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-09 | Chơi lại (`resetGame`) | Đặt `score=999, level=4, totalLines=35, gameOver=true`, gọi `resetGame()` | Bảng trống, `score=0, level=1, totalLines=0, gameOver=false`, sinh khối mới hợp lệ | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-10 | Giữ khối (`Hold`) | Bấm phím Hold để hoán đổi khối hiện tại với ô Hold | Lưu/hoán đổi khối đúng 1 lần mỗi lượt rơi | Chưa cài đặt trên `main` (thuộc Epic E6) | Chưa kiểm thử (chờ E6) |
| TC-11 | Lưu điểm cao (`highscore.txt`) | Chơi đạt điểm > 0, thoát và mở lại; thử file thiếu/hỏng | Lưu và giữ điểm cao qua các lần chạy; file lỗi mặc định `0` | Đã cài đặt ở PR #4 (`feat/e5-s4-high-score`), chưa gộp vào `main` | Chờ duyệt PR #4 |
| TC-12 | Bảng và 7 khối (`initBoard`, `getCell`, `colors`) | Đặt 1 ô rồi đọc lại; đọc ô ngoài bảng; gọi `initBoard()`; đếm ô và so màu của 7 khối; khóa khối T | Đọc đúng giá trị ô, ngoài bảng trả `-1`, bảng trống sau `initBoard()`; mỗi khối 4 ô, 7 màu khác nhau; ô đã khóa lưu `curType + 1` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-13 | Dịch tường và khối O (`rotate`) | Xoay khối O; xoay khối I đứng sát tường phải và sát tường trái | Khối O giữ nguyên hình và vị trí; khối I dịch vào trong bảng rồi xoay, không lọt ra ngoài | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-14 | Khoảng thả (`dropDistance`) | Khối O ở đỉnh bảng trống; có vật cản ở hàng 10; khối đang nằm trên vật cản | Trả `H-2`, `8`, `0` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-15 | Số hàng xóa (`lockPiece`) | Lấp đầy hàng `H-1` và `H-3` (không liên tiếp), hàng `H-2` có 1 ô, khóa khối O ở đỉnh; khóa khối O ở đáy bảng trống | Trả `2`, hai hàng đầy bị xóa, các hàng trên dồn xuống đúng 2 hàng; trường hợp không có hàng đầy trả `0` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |

## 3. Lỗi & khoảng trống ghi nhận

1. **Chưa có chức năng Hold (`TC-10`):** Thuộc Epic E6 (Vân Anh phụ trách), cần bổ sung ca kiểm thử tự động và cập nhật `resetGame()` khi E6 được gộp vào `main`.
2. **Lưu điểm cao (`TC-11`):** Đã hoàn thành trên nhánh `feat/e5-s4-high-score` (PR #4), cần chạy lại kiểm thử tích hợp trên `main` sau khi PR #4 được duyệt và gộp.

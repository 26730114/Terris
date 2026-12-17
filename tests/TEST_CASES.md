# Bảng ca kiểm thử — Terris [E7-S1, E8-S3]

Tài liệu ca kiểm thử cho các chức năng của dự án `Terris` (mã nguồn trong `src/` trên nhánh `main`, cập nhật `07/12/2026` sau khi gộp PR `#1`–`#6`), đối chiếu trực tiếp với các thẻ Story trên bảng Trello nhóm.

## 1. Cách chạy bộ kiểm thử tự động

```bash
make test
```

Kết quả mong đợi: `ALL_TETRIS_TESTS_PASSED (26/26)` và không sinh tệp `highscore.txt` dư trong thư mục làm việc.

## 2. Danh sách ca kiểm thử và kết quả

| Mã ca | Thẻ Trello | Chức năng | Điều kiện / Thao tác | Kết quả mong đợi | Kết quả thực tế | Kết quả |
|---|---|---|---|---|---|---|
| TC-01 | E3-S1, E3-S2 | Va chạm & biên (`fits`) | Đặt khối ở biên trái (`x=-1`), biên phải (`x=W-1`), đáy (`y=H-1`) và ô đã có gạch | Trả về `false` khi vượt biên hoặc đè ô; `true` khi hợp lệ | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-02 | E3-S2 | Xoay khối (`rotate`) | Xoay khối T ở vùng trống; xoay khối I khi bị vật cản chặn ở mọi vị trí dịch tường | Xoay 90° khi đủ chỗ; giữ nguyên hình cũ khi bị chặn | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-03 | E3-S3 | Xóa 1 hàng (`lockPiece`) | Lấp đầy hàng đáy (`H-1`), có 1 ô ở hàng `H-2`, khóa khối | Xóa hàng đáy, dồn hàng trên xuống, `totalLines=1`, `score=100` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-04 | E3-S3 | Xóa 4 hàng (`lockPiece`) | Lấp đầy 4 hàng liên tiếp ở đáy, khóa khối | Xóa cả 4 hàng, `totalLines=4`, `score=800` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-05 | E5-S1 | Tính điểm xóa hàng (`calcLineScore`) | Kiểm tra `0..5` hàng và số âm ở `level=2` | `0, 200, 600, 1000, 1600`, giới hạn tối đa 4 hàng | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-06 | E5-S1 | Tính điểm rơi (`addDropScore`) | Rơi mềm (`+1/ô`), thả nhanh (`+2/ô`), giá trị `<= 0` | Cộng đúng điểm; bỏ qua khi `cells <= 0` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-07 | E5-S2 | Cấp độ & tốc độ (`calcLevel`, `getDropTicks`) | Kiểm tra ở `0, 1, 9, 25` hàng; `level 1, 5, 9, 15` | Tăng 1 level mỗi hàng xóa; `getDropTicks` giảm dần, tối thiểu `2` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-08 | E5-S3 | Điều kiện thua (`spawn`) | Lấp đầy 2 hàng trên cùng rồi gọi `spawn()` | `spawn()` trả về `false` báo Game Over | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-09 | E5-S3 | Chơi lại (`resetGame`) | Đặt `score=999, level=4, totalLines=35, gameOver=true`, gọi `resetGame()` | Bảng trống, `score=0, level=1, totalLines=0, gameOver=false`, sinh khối mới hợp lệ | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-10 | E4-S3 | Ô Tiếp theo (`Next`) và Giữ khối (`Hold`) | Xem khối sắp ra; bấm phím Hold 2 lần liên tiếp trong cùng 1 lượt rơi | `Next` đúng khối kế tiếp; `Hold` lưu/hoán đổi tối đa 1 lần mỗi lượt | Tự động trong `test_tetris.cpp`: `hold()` lần 1 cất khối và lấy khối `Next`, lần 2 trong cùng lượt bị bỏ qua, lượt sau đổi được; ô `NEXT`/`HOLD` hiển thị trên khung bên | Đạt |
| TC-11 | E5-S4 | Lưu điểm cao (`highscore.txt`) | Lưu điểm mới, thử điểm thấp hơn; đọc tệp thiếu, rỗng, chữ lạ, số âm, tràn số | Giữ điểm cao nhất; tệp thiếu/hỏng/âm trả `0`; số tràn kẹp ở `INT_MAX` | Khớp mong đợi sau khi gộp PR `#4` (`test_tetris.cpp`) | Đạt |
| TC-12 | E3-S1 | Bảng và 7 khối (`initBoard`, `getCell`, `colors`) | Đặt 1 ô rồi đọc lại; đọc ô ngoài bảng; gọi `initBoard()`; đếm ô và so màu của 7 khối; khóa khối T | Đọc đúng giá trị ô, ngoài bảng trả `-1`, bảng trống sau `initBoard()`; mỗi khối 4 ô, 7 màu khác nhau; ô đã khóa lưu `curType + 1` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-13 | E3-S2 | Dịch tường và khối O (`rotate`) | Xoay khối O; xoay khối I đứng sát tường phải và sát tường trái | Khối O giữ nguyên hình và vị trí; khối I dịch vào trong bảng rồi xoay, không lọt ra ngoài | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-14 | E3-S2 | Khoảng thả (`dropDistance`) | Khối O ở đỉnh bảng trống; có vật cản ở hàng 10; khối đang nằm trên vật cản | Trả `H-2`, `8`, `0` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-15 | E3-S3 | Số hàng xóa & hàng không liên tiếp (`lockPiece`) | Lấp đầy hàng `H-1` và `H-3` (không liên tiếp), hàng `H-2` có 1 ô, khóa khối O ở đỉnh; khóa khối O ở đáy bảng trống | Trả `2`, hai hàng đầy bị xóa, các hàng trên dồn xuống đúng 2 hàng; trường hợp không có hàng đầy trả `0` | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-16 | E3-S4 | Bộ sinh khối túi 7 (`7-bag`) | Sinh liên tiếp 21 khối và thống kê tần suất 7 loại khối; gọi `peekNext()` trước mỗi lần `spawn()`; gọi `resetGame()` giữa túi | Mỗi chu kỳ 7 khối xuất hiện đủ 7 hình I, O, T, S, Z, J, L; `peekNext()` trả đúng khối sẽ sinh kế tiếp; sau `resetGame()` túi bắt đầu lại | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-17 | E4-S1, E4-S2, E4-S4 | Điều khiển không chặn, màu ANSI, Ghost & Hard drop | Bấm `a/d/w/s/r/q`, kiểm tra màu 7 khối trên terminal, bóng khối và phím thả nhanh | Phím phản hồi ngay, khôi phục terminal khi thoát; vẽ màu ANSI, bóng khối và thả nhanh | Chơi thử qua pseudo-terminal: phím phản hồi ngay không cần Enter (termios), thoát bằng `q`/Ctrl-C khôi phục terminal; 7 màu 256-color, không nhấp nháy (vẽ đè từ góc trên, không `clear`); bóng khối đúng vị trí; `Space` thả và khóa ngay, cộng `+2/ô` (tự động trong `test_tetris.cpp`) | Đạt |
| TC-18 | E6-S1, E6-S2, E6-S3 | Màn hình bắt đầu, tạm dừng & kết thúc | Mở menu bắt đầu/hướng dẫn, bấm tạm dừng và kiểm tra màn hình khi thua | Chọn được menu, tạm dừng dừng rơi khối, màn hình kết thúc cho chơi lại/thoát | Chơi thử qua pseudo-terminal: menu Play/How to play/Quit chọn bằng phím mũi tên + Enter; `p`/`Esc` tạm dừng, khối không rơi khi dừng, Resume tiếp tục đúng trạng thái; màn hình Game Over có Play again/Quit dùng `resetGame()` | Đạt |
| TC-19 | E7-S5 | Xoay khối T (`Block::rotate`) | Tạo khối T bằng `makeBlock(2)`, xoay 4 lần | Lần 1 xoay đúng 90° theo chiều kim đồng hồ; sau 4 lần về đúng hình ban đầu | Khớp mong đợi sau khi gộp PR `#24` (`test_tetris.cpp`) | Đạt |
| TC-20 | E7-S5 | Xoay khối O (`OBlock::rotate`) | Tạo khối O bằng `makeBlock(1)`, xoay 1 lần | Hình không đổi | Khớp mong đợi sau khi gộp PR `#24` (`test_tetris.cpp`) | Đạt |
| TC-21 | E7-S5 | Xoay khối I (`IBlock`) | Tạo khối I bằng `makeBlock(0)`, xoay 4 lần | Xoay trong khung 4 x 4: thành cột 2, rồi hàng 2; sau 4 lần về hình ban đầu | Khớp mong đợi sau khi gộp PR `#24` (`test_tetris.cpp`) | Đạt |
| TC-22 | — | Trễ khóa khối (`lockReady`, `extendLockDelay`) | Khối L nằm dưới gạch nhô ra, trượt trái vào lỗ rồi chờ; lặp lại quá `MAX_LOCK_RESETS` lần | Chưa khóa trước 500 ms; trượt được vào lỗ và tính lại 500 ms; quá 15 lần thì không gia hạn nữa | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-23 | — | Xoay khối nằm trên đáy (`rotate`) | Thả lần lượt 7 loại khối xuống đáy bảng trống rồi xoay | Sáu loại xoay được và vẫn chạm đáy; khối O không đổi | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-24 | — | Trễ khóa sau khi rơi khỏi mép (`lockReady`) | Dùng hết `MAX_LOCK_RESETS` lần, trượt khối O khỏi gạch cho rơi xuống đáy | Có đủ 500 ms ở chỗ mới rồi mới khóa | Khớp mong đợi (`test_tetris.cpp`) | Đạt |
| TC-25 | — | Mũi tên kèm phím bổ trợ (`readKey`) | Gửi chuỗi Shift + 4 mũi tên, phím Delete, mũi tên thường và `a` | Nhận đúng 4 hướng; Delete bị bỏ qua; không sinh phím thừa | Khớp mong đợi (`test_tetris.cpp`) | Đạt |

## 3. Tổng hợp lỗi đã sửa và hạng mục theo dõi

- **Đã sửa và xác nhận Đạt (18/18 ca):**
  1. Xung đột luồng kết thúc ván (`[E5-S3]`) và lưu điểm cao khi thoát (`[E5-S4]`) trong `Tetris.cpp` — đã giải quyết tại commit `eb6101e` trước khi gộp PR `#4`.
  2. Chống lỗi đọc tệp `highscore.txt` thiếu, rỗng, sai định dạng, âm hoặc tràn số `int` trong `loadHighScore()` (`2704628`, xác nhận tự động qua `TC-11`).
  3. Hoàn thiện kiểm tra biên trên `y < 0` qua `getCell()`, xoay khối O không bị lệch tâm, dịch tường (`wall kick`) và trả về số hàng xóa từ `lockPiece()` trong PR `#6` (`[E3-S1]`, `[E3-S2]`, `[E3-S3]`), đồng thời giải quyết xung đột gộp nhánh bộ test giữa PR `#6` và PR `#7` (`[E8-S3]`).
  4. Cô lập đường dẫn `HIGHSCORE_FILE` sang tệp tạm `/tmp/terris_test_highscore.txt` khi chạy `tests/test_tetris.cpp` để không sinh tệp phụ trong thư mục nguồn.
- **Kết quả bổ sung:** `TC-01`–`TC-18` đạt trên bản `v1.0-rc`; `TC-19`–`TC-21` đạt trên `main` sau khi gộp class `Block` (`[E3-S5]`, PR `#24`).
